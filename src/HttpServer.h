#ifndef HTTPSERVER_H
#define HTTPSERVER_H

#include <string>
#include <winsock2.h>
#include "ConfigLoader.h"

// ============================================================================
// Exception Handling: Custom Exception for HTTP Server Network Errors
// ============================================================================
class ServerException : public std::runtime_error {
public:
    explicit ServerException(const std::string& msg)
        : std::runtime_error("ServerException: " + msg) {}
};

// ============================================================================
// Classes & Objects: HttpServer utilizing Windows Sockets (Winsock2)
// ============================================================================
class HttpServer {
private:
    int port;
    SOCKET listenSocket;
    bool running;
    ConfigLoader& configLoader;
    std::string webDir;

    void handleClient(SOCKET clientSocket);
    void sendResponse(SOCKET clientSocket, int statusCode, 
                      const std::string& contentType, const std::string& body);
    void serveStaticFile(SOCKET clientSocket, const std::string& relativePath, 
                         const std::string& contentType);

public:
    HttpServer(int port, ConfigLoader& loader, const std::string& webDir);
    ~HttpServer();

    void start();
    void stop();
    int getPort() const { return this->port; }
};

#endif // HTTPSERVER_H
