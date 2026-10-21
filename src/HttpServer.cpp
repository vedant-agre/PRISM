#include "HttpServer.h"
#include "TaskRunner.h"
#include "Utils.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <algorithm>

HttpServer::HttpServer(int port, ConfigLoader& loader, const std::string& webDir)
    : port(port), listenSocket(INVALID_SOCKET), running(false), 
      configLoader(loader), webDir(webDir) {
    WSADATA wsaData;
    int res = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (res != 0) {
        throw ServerException("WSAStartup failed with error: " + std::to_string(res));
    }
}

HttpServer::~HttpServer() {
    stop();
    WSACleanup();
}

void HttpServer::stop() {
    this->running = false;
    if (this->listenSocket != INVALID_SOCKET) {
        closesocket(this->listenSocket);
        this->listenSocket = INVALID_SOCKET;
    }
}

void HttpServer::start() {
    this->listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (this->listenSocket == INVALID_SOCKET) {
        throw ServerException("Failed to create socket: " + std::to_string(WSAGetLastError()));
    }

    // Enable SO_REUSEADDR
    BOOL optVal = TRUE;
    setsockopt(this->listenSocket, SOL_SOCKET, SO_REUSEADDR, (char*)&optVal, sizeof(optVal));

    sockaddr_in service;
    service.sin_family = AF_INET;
    service.sin_addr.s_addr = inet_addr("127.0.0.1");
    service.sin_port = htons(static_cast<u_short>(this->port));

    if (bind(this->listenSocket, (SOCKADDR*)&service, sizeof(service)) == SOCKET_ERROR) {
        closesocket(this->listenSocket);
        this->listenSocket = INVALID_SOCKET;
        throw ServerException("Socket bind failed on port " + std::to_string(this->port));
    }

    if (listen(this->listenSocket, SOMAXCONN) == SOCKET_ERROR) {
        closesocket(this->listenSocket);
        this->listenSocket = INVALID_SOCKET;
        throw ServerException("Socket listen failed.");
    }

    this->running = true;
    std::cout << "\n=======================================================\n";
    std::cout << " [PRISM Backend Online] Server running at: http://localhost:" << this->port << "\n";
    std::cout << "=======================================================\n\n";

    // Main event loop handling incoming HTTP requests
    while (this->running) {
        SOCKET clientSocket = accept(this->listenSocket, NULL, NULL);
        if (clientSocket == INVALID_SOCKET) {
            if (!this->running) break;
            continue;
        }

        handleClient(clientSocket);
        closesocket(clientSocket);
    }
}

void HttpServer::sendResponse(SOCKET clientSocket, int statusCode, 
                              const std::string& contentType, const std::string& body) {
    std::string statusMsg = "OK";
    if (statusCode == 404) statusMsg = "Not Found";
    else if (statusCode == 400) statusMsg = "Bad Request";
    else if (statusCode == 500) statusMsg = "Internal Server Error";

    std::ostringstream response;
    response << "HTTP/1.1 " << statusCode << " " << statusMsg << "\r\n";
    response << "Content-Type: " << contentType << "; charset=utf-8\r\n";
    response << "Content-Length: " << body.size() << "\r\n";
    response << "Access-Control-Allow-Origin: *\r\n";
    response << "Access-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS, HEAD\r\n";
    response << "Access-Control-Allow-Headers: Content-Type\r\n";
    response << "Connection: close\r\n";
    response << "\r\n";
    response << body;

    std::string respStr = response.str();
    send(clientSocket, respStr.c_str(), static_cast<int>(respStr.size()), 0);
}

void HttpServer::serveStaticFile(SOCKET clientSocket, const std::string& relativePath, 
                                 const std::string& contentType) {
    std::string fullPath = this->webDir + "/" + relativePath;
    std::ifstream file(fullPath.c_str(), std::ios::binary);
    if (!file.is_open()) {
        sendResponse(clientSocket, 404, "text/plain", "File not found: " + relativePath);
        return;
    }
    std::stringstream buf;
    buf << file.rdbuf();
    sendResponse(clientSocket, 200, contentType, buf.str());
}

void HttpServer::handleClient(SOCKET clientSocket) {
    std::string rawData;
    char buffer[4096];
    size_t headerEnd = std::string::npos;

    // Read until end of headers (\r\n\r\n)
    while (headerEnd == std::string::npos) {
        int n = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (n <= 0) break;
        rawData.append(buffer, n);
        headerEnd = rawData.find("\r\n\r\n");
    }

    if (rawData.empty()) return;

    std::string headers = rawData.substr(0, headerEnd);
    std::string body = "";
    if (headerEnd != std::string::npos && headerEnd + 4 <= rawData.size()) {
        body = rawData.substr(headerEnd + 4);
    }

    // Determine Content-Length if present
    size_t expectedBodyLen = 0;
    std::string lowerHeaders = headers;
    std::transform(lowerHeaders.begin(), lowerHeaders.end(), lowerHeaders.begin(), ::tolower);
    size_t clPos = lowerHeaders.find("content-length:");
    if (clPos != std::string::npos) {
        size_t lineEnd = lowerHeaders.find("\r\n", clPos);
        std::string clStr = headers.substr(clPos + 15, lineEnd - (clPos + 15));
        try {
            expectedBodyLen = std::stoul(Utils::trim(clStr));
        } catch (...) {
            expectedBodyLen = 0;
        }
    }

    // Keep reading body until full Content-Length is reached
    while (body.size() < expectedBodyLen) {
        int n = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (n <= 0) break;
        body.append(buffer, n);
    }

    std::istringstream reqStream(headers);
    std::string method, rawUri, protocol;
    reqStream >> method >> rawUri >> protocol;

    // Handle CORS Pre-flight Options request
    if (method == "OPTIONS") {
        sendResponse(clientSocket, 200, "text/plain", "");
        return;
    }

    // Extract path and query
    std::string path = rawUri;
    size_t qPos = path.find('?');
    if (qPos != std::string::npos) {
        path = path.substr(0, qPos);
    }

    // ========================================================================
    // Router: Decision Making (if / else if) based on HTTP method and path
    // ========================================================================
    try {
        if ((method == "GET" || method == "HEAD") && (path == "/" || path == "/index.html")) {
            serveStaticFile(clientSocket, "index.html", "text/html");
        } 
        else if ((method == "GET" || method == "HEAD") && path == "/style.css") {
            serveStaticFile(clientSocket, "style.css", "text/css");
        } 
        else if ((method == "GET" || method == "HEAD") && path == "/app.js") {
            serveStaticFile(clientSocket, "app.js", "application/javascript");
        } 
        else if ((method == "GET" || method == "HEAD") && path == "/manifest.json") {
            serveStaticFile(clientSocket, "manifest.json", "application/manifest+json");
        } 
        else if (method == "GET" && path == "/api/modes") {
            // Return all modes as JSON
            std::vector<Mode> modes = this->configLoader.getModes();
            JsonValue arr(std::vector<JsonValue>{});
            for (const auto& m : modes) {
                arr.push_back(m.toJson());
            }
            sendResponse(clientSocket, 200, "application/json", arr.dump(2));
        } 
        else if (method == "GET" && path == "/api/settings") {
            // Return settings + dynamic greeting based on time of day
            JsonValue settings = this->configLoader.getSettings();
            std::string user = settings["username"].asString("Vedant");
            settings["greeting"] = Utils::getGreeting(user);
            sendResponse(clientSocket, 200, "application/json", settings.dump(2));
        } 
        else if (method == "POST" && path.rfind("/api/launch/", 0) == 0) {
            // Launch mode: /api/launch/{mode_id}
            std::string modeId = path.substr(12);
            modeId = Utils::urlDecode(modeId);
            std::vector<Mode> modes = this->configLoader.getModes();
            bool found = false;
            for (const auto& m : modes) {
                if (m.getId() == modeId) {
                    TaskRunner::runMode(m);
                    found = true;
                    break;
                }
            }
            if (found) {
                sendResponse(clientSocket, 200, "application/json", "{\"success\":true,\"message\":\"Mode launched!\"}");
            } else {
                sendResponse(clientSocket, 404, "application/json", "{\"success\":false,\"error\":\"Mode not found\"}");
            }
        } 
        else if (method == "POST" && path == "/api/modes") {
            // Add new mode
            JsonValue j = JsonValue::parse(body);
            Mode newMode = Mode::fromJson(j);
            this->configLoader.addOrUpdateMode(newMode);
            sendResponse(clientSocket, 200, "application/json", "{\"success\":true,\"message\":\"Mode created!\"}");
        } 
        else if ((method == "PUT" || method == "POST") && path.rfind("/api/modes/", 0) == 0) {
            // Edit existing mode: /api/modes/{mode_id}
            JsonValue j = JsonValue::parse(body);
            Mode updatedMode = Mode::fromJson(j);
            this->configLoader.addOrUpdateMode(updatedMode);
            sendResponse(clientSocket, 200, "application/json", "{\"success\":true,\"message\":\"Mode updated!\"}");
        } 
        else if (method == "DELETE" && path.rfind("/api/modes/", 0) == 0) {
            // Delete mode: /api/modes/{mode_id}
            std::string modeId = path.substr(11);
            modeId = Utils::urlDecode(modeId);
            bool deleted = this->configLoader.deleteMode(modeId);
            if (deleted) {
                sendResponse(clientSocket, 200, "application/json", "{\"success\":true,\"message\":\"Mode deleted!\"}");
            } else {
                sendResponse(clientSocket, 404, "application/json", "{\"success\":false,\"error\":\"Mode not found\"}");
            }
        } 
        else if ((method == "PUT" || method == "POST") && path == "/api/settings") {
            // Update settings
            JsonValue newSettings = JsonValue::parse(body);
            this->configLoader.updateSettings(newSettings);
            
            // Check if startup setting changed
            bool startup = newSettings["startup"].asBool(false);
            char exePath[MAX_PATH];
            GetModuleFileNameA(NULL, exePath, MAX_PATH);
            Utils::setStartupRegistry(startup, exePath);

            sendResponse(clientSocket, 200, "application/json", "{\"success\":true,\"message\":\"Settings saved!\"}");
        } 
        else if (method == "POST" && path == "/api/shortcut") {
            // Create desktop shortcut
            char exePath[MAX_PATH];
            GetModuleFileNameA(NULL, exePath, MAX_PATH);
            bool ok = Utils::createDesktopShortcut(exePath, "PRISM");
            if (ok) {
                sendResponse(clientSocket, 200, "application/json", "{\"success\":true,\"message\":\"Shortcut created on Desktop!\"}");
            } else {
                sendResponse(clientSocket, 500, "application/json", "{\"success\":false,\"error\":\"Could not create shortcut\"}");
            }
        } 
        else if (method == "POST" && path == "/api/shutdown") {
            sendResponse(clientSocket, 200, "application/json", "{\"success\":true,\"message\":\"Shutting down\"}");
            this->running = false;
        } 
        else {
            sendResponse(clientSocket, 404, "application/json", "{\"error\":\"Route not found\"}");
        }
    } 
    catch (const std::exception& e) {
        std::cerr << "[HttpServer Exception] " << e.what() << std::endl;
        std::string errJson = std::string("{\"success\":false,\"error\":\"") + e.what() + "\"}";
        sendResponse(clientSocket, 500, "application/json", errJson);
    } 
    catch (...) {
        sendResponse(clientSocket, 500, "application/json", "{\"success\":false,\"error\":\"Internal Server Error\"}");
    }
}
