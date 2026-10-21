// PRISM - Web Client interacting with C++ Backend API
let modes = [];
let settings = {};
let selectedColor = '#7B61FF';
let selectedIcon = '📌';

// DOM Elements
const modesContainer = document.getElementById('modesContainer');
const greetingText = document.getElementById('greetingText');
const settingsModal = document.getElementById('settingsModal');
const editModeModal = document.getElementById('editModeModal');
const settingsModesList = document.getElementById('settingsModesList');
const toastEl = document.getElementById('toast');

// Buttons & Inputs
const openSettingsBtn = document.getElementById('openSettingsBtn');
const closeSettingsBtn = document.getElementById('closeSettingsBtn');
const newModeBottomBtn = document.getElementById('newModeBottomBtn');
const addModeFromSettingsBtn = document.getElementById('addModeFromSettingsBtn');
const closeEditModeBtn = document.getElementById('closeEditModeBtn');
const settingStartup = document.getElementById('settingStartup');
const settingMinimize = document.getElementById('settingMinimize');
const createShortcutBtn = document.getElementById('createShortcutBtn');

// Edit Form Elements
const editModalTitle = document.getElementById('editModalTitle');
const modeIdInput = document.getElementById('modeIdInput');
const currentIconBtn = document.getElementById('currentIconBtn');
const emojiPalette = document.getElementById('emojiPalette');
const modeNameInput = document.getElementById('modeNameInput');
const modeDescInput = document.getElementById('modeDescInput');
const actionRowsContainer = document.getElementById('actionRowsContainer');
const addActionRowBtn = document.getElementById('addActionRowBtn');
const modeForm = document.getElementById('modeForm');

// Initialize
document.addEventListener('DOMContentLoaded', () => {
  setupEventListeners();
  loadData();
});

function showToast(message) {
  toastEl.textContent = message;
  toastEl.style.display = 'block';
  setTimeout(() => {
    toastEl.style.display = 'none';
  }, 3000);
}

// ============================================================================
// API Calls to C++ Backend
// ============================================================================
async function loadData() {
  await Promise.all([fetchModes(), fetchSettings()]);
}

async function fetchModes() {
  try {
    const res = await fetch('/api/modes');
    modes = await res.json();
    renderModesGrid();
    renderSettingsModesList();
  } catch (err) {
    console.error('Error fetching modes:', err);
    showToast('Failed to load modes from C++ backend.');
  }
}

async function fetchSettings() {
  try {
    const res = await fetch('/api/settings');
    settings = await res.json();
    if (settings.greeting) {
      greetingText.textContent = settings.greeting;
    }
    settingStartup.checked = !!settings.startup;
    settingMinimize.checked = !!settings.minimize_on_launch;
  } catch (err) {
    console.error('Error fetching settings:', err);
  }
}

async function launchMode(modeId, modeName) {
  try {
    showToast(`Launching ${modeName}...`);
    const res = await fetch(`/api/launch/${encodeURIComponent(modeId)}`, {
      method: 'POST'
    });
    const data = await res.json();
    if (data.success) {
      showToast(`🚀 ${modeName} launched!`);
      if (settings.minimize_on_launch) {
        window.blur();
      }
    } else {
      showToast(`Error: ${data.error || 'Failed to launch'}`);
    }
  } catch (err) {
    console.error('Launch failed:', err);
    showToast('Launch failed.');
  }
}

async function saveModeToServer(modeData, isNew) {
  try {
    const url = isNew ? '/api/modes' : `/api/modes/${encodeURIComponent(modeData.id)}`;
    const method = isNew ? 'POST' : 'PUT';

    const res = await fetch(url, {
      method: method,
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify(modeData)
    });

    const data = await res.json();
    if (data.success) {
      showToast(isNew ? 'Mode created!' : 'Mode updated!');
      closeModal(editModeModal);
      await fetchModes();
    } else {
      showToast(`Error: ${data.error || 'Save failed'}`);
    }
  } catch (err) {
    console.error('Save error:', err);
    showToast('Failed to save mode.');
  }
}

async function deleteModeFromServer(modeId, modeName) {
  if (!confirm(`Are you sure you want to delete "${modeName}"?`)) return;
  try {
    const res = await fetch(`/api/modes/${encodeURIComponent(modeId)}`, {
      method: 'DELETE'
    });
    const data = await res.json();
    if (data.success) {
      showToast(`Deleted ${modeName}`);
      await fetchModes();
    } else {
      showToast(`Delete failed: ${data.error}`);
    }
  } catch (err) {
    console.error('Delete error:', err);
    showToast('Failed to delete mode.');
  }
}

async function saveSettingsToServer(updated) {
  try {
    settings = { ...settings, ...updated };
    const res = await fetch('/api/settings', {
      method: 'PUT',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify(settings)
    });
    const data = await res.json();
    if (data.success) {
      showToast('Settings saved!');
    }
  } catch (err) {
    console.error('Settings save error:', err);
  }
}

// ============================================================================
// Render Functions
// ============================================================================
function getActionIcon(type) {
  switch (type.toLowerCase()) {
    case 'url':
    case 'link':
      return '🔗';
    case 'folder':
      return '📁';
    case 'app':
      return '⚡';
    case 'script':
      return '📜';
    default:
      return '📌';
  }
}

function renderModesGrid() {
  modesContainer.innerHTML = '';
  if (!modes || modes.length === 0) {
    modesContainer.innerHTML = `
      <div style="grid-column: 1/-1; text-align: center; color: var(--text-muted); padding: 40px;">
        No modes found. Click "+ New Mode" to create one!
      </div>
    `;
    return;
  }

  modes.forEach(mode => {
    const card = document.createElement('div');
    card.className = 'mode-card';
    card.style.setProperty('--mode-color', mode.color || '#7B61FF');

    const tasks = mode.tasks || [];
    const chipsHtml = tasks.map(t => `
      <span class="chip" title="${t.target}">
        <span class="chip-icon">${getActionIcon(t.type)}</span>
        <span>${t.name}</span>
      </span>
    `).join('');

    card.innerHTML = `
      <div class="card-header">
        <div class="mode-icon">${mode.icon || '📌'}</div>
        <div class="mode-title-wrap">
          <h3 class="mode-name">${mode.name}</h3>
          <p class="mode-desc">${mode.description || ''}</p>
        </div>
      </div>
      <div class="action-chips">
        ${chipsHtml}
      </div>
      <button class="launch-btn" data-id="${mode.id}">
        Launch →
      </button>
    `;

    card.querySelector('.launch-btn').addEventListener('click', () => {
      launchMode(mode.id, mode.name);
    });

    modesContainer.appendChild(card);
  });
}

function renderSettingsModesList() {
  settingsModesList.innerHTML = '';
  modes.forEach(mode => {
    const item = document.createElement('div');
    item.className = 'mode-list-item';
    item.innerHTML = `
      <div class="mode-list-left">
        <span style="font-size: 20px;">${mode.icon || '📌'}</span>
        <span>${mode.name}</span>
      </div>
      <div class="mode-list-actions">
        <button class="edit-mode-btn" data-id="${mode.id}">✏️ Edit</button>
        <button class="delete-mode-btn" data-id="${mode.id}">🗑️</button>
      </div>
    `;

    item.querySelector('.edit-mode-btn').addEventListener('click', () => {
      openEditModeModal(mode);
    });

    item.querySelector('.delete-mode-btn').addEventListener('click', () => {
      deleteModeFromServer(mode.id, mode.name);
    });

    settingsModesList.appendChild(item);
  });
}

// ============================================================================
// Modal & Form Handlers
// ============================================================================
function openModal(modal) {
  modal.classList.add('open');
}

function closeModal(modal) {
  modal.classList.remove('open');
}

function openEditModeModal(mode = null) {
  actionRowsContainer.innerHTML = '';
  emojiPalette.classList.remove('open');

  if (mode) {
    // Edit existing mode
    editModalTitle.textContent = `Edit — ${mode.name}`;
    modeIdInput.value = mode.id;
    modeNameInput.value = mode.name;
    modeDescInput.value = mode.description || '';
    selectedIcon = mode.icon || '📌';
    selectedColor = mode.color || '#7B61FF';

    // Populate actions
    if (mode.tasks && mode.tasks.length > 0) {
      mode.tasks.forEach(task => addActionRow(task.type, task.name, task.target));
    } else {
      addActionRow();
    }
  } else {
    // New mode
    editModalTitle.textContent = 'New Mode';
    modeIdInput.value = '';
    modeNameInput.value = '';
    modeDescInput.value = '';
    selectedIcon = '📌';
    selectedColor = '#7B61FF';
    addActionRow('url', '', '');
  }

  currentIconBtn.textContent = selectedIcon;
  updateColorPaletteUI();

  // If coming from settings modal, close settings modal first
  closeModal(settingsModal);
  openModal(editModeModal);
}

function updateColorPaletteUI() {
  document.querySelectorAll('.color-dot').forEach(dot => {
    if (dot.getAttribute('data-color') === selectedColor) {
      dot.classList.add('active');
    } else {
      dot.classList.remove('active');
    }
  });
}

function addActionRow(type = 'url', name = '', target = '') {
  const row = document.createElement('div');
  row.className = 'action-row';
  row.innerHTML = `
    <select class="action-type-select">
      <option value="url" ${type === 'url' || type === 'link' ? 'selected' : ''}>🔗 URL</option>
      <option value="folder" ${type === 'folder' ? 'selected' : ''}>📁 Folder</option>
      <option value="app" ${type === 'app' ? 'selected' : ''}>⚡ App</option>
      <option value="script" ${type === 'script' ? 'selected' : ''}>📜 Script</option>
    </select>
    <input type="text" class="action-name-input" placeholder="Action Name" value="${name}" required>
    <input type="text" class="action-target-input" placeholder="Target / URL / Path" value="${target}" required>
    <button type="button" class="remove-action-btn" title="Remove">&times;</button>
  `;

  row.querySelector('.remove-action-btn').addEventListener('click', () => {
    row.remove();
  });

  actionRowsContainer.appendChild(row);
}

function setupEventListeners() {
  // Settings Modal toggles
  openSettingsBtn.addEventListener('click', () => openModal(settingsModal));
  closeSettingsBtn.addEventListener('click', () => closeModal(settingsModal));

  // Edit Mode Modal toggles
  closeEditModeBtn.addEventListener('click', () => closeModal(editModeModal));
  newModeBottomBtn.addEventListener('click', () => openEditModeModal(null));
  addModeFromSettingsBtn.addEventListener('click', () => openEditModeModal(null));

  // Close modals on clicking overlay backdrop
  [settingsModal, editModeModal].forEach(modal => {
    modal.addEventListener('click', e => {
      if (e.target === modal) closeModal(modal);
    });
  });

  // Icon / Emoji picker toggle
  currentIconBtn.addEventListener('click', (e) => {
    e.stopPropagation();
    emojiPalette.classList.toggle('open');
  });

  document.querySelectorAll('.emoji-opt').forEach(opt => {
    opt.addEventListener('click', () => {
      selectedIcon = opt.textContent;
      currentIconBtn.textContent = selectedIcon;
      emojiPalette.classList.remove('open');
    });
  });

  document.addEventListener('click', () => {
    emojiPalette.classList.remove('open');
  });

  // Color Swatch click
  document.querySelectorAll('.color-dot').forEach(dot => {
    dot.addEventListener('click', () => {
      selectedColor = dot.getAttribute('data-color');
      updateColorPaletteUI();
    });
  });

  // Add Action Row
  addActionRowBtn.addEventListener('click', () => addActionRow());

  // Submit Mode Form
  modeForm.addEventListener('submit', async (e) => {
    e.preventDefault();

    const name = modeNameInput.value.trim();
    if (!name) return;

    let id = modeIdInput.value.trim();
    const isNew = !id;
    if (isNew) {
      // Create slug id
      id = name.toLowerCase().replace(/[^a-z0-9]+/g, '_').replace(/^_+|_+$/g, '');
      if (!id) id = 'mode_' + Date.now();
    }

    // Collect actions
    const taskRows = actionRowsContainer.querySelectorAll('.action-row');
    const tasks = [];
    taskRows.forEach(row => {
      const type = row.querySelector('.action-type-select').value;
      const tName = row.querySelector('.action-name-input').value.trim();
      const target = row.querySelector('.action-target-input').value.trim();
      if (tName && target) {
        tasks.push({
          type: type === 'url' ? 'link' : type,
          name: tName,
          target: target
        });
      }
    });

    const modeData = {
      id: id,
      name: name,
      icon: selectedIcon,
      description: modeDescInput.value.trim(),
      color: selectedColor,
      tasks: tasks
    };

    await saveModeToServer(modeData, isNew);
  });

  // Settings Toggles
  settingStartup.addEventListener('change', () => {
    saveSettingsToServer({ startup: settingStartup.checked });
  });

  settingMinimize.addEventListener('change', () => {
    saveSettingsToServer({ minimize_on_launch: settingMinimize.checked });
  });

  // Create Desktop Shortcut Button
  createShortcutBtn.addEventListener('click', async () => {
    try {
      showToast('Creating desktop shortcut...');
      const res = await fetch('/api/shortcut', { method: 'POST' });
      const data = await res.json();
      if (data.success) {
        showToast('Desktop shortcut created!');
      } else {
        showToast(`Failed: ${data.error}`);
      }
    } catch (err) {
      showToast('Error creating shortcut.');
    }
  });

  // Gracefully terminate backend server when desktop app window is closed
  window.addEventListener('beforeunload', () => {
    navigator.sendBeacon('/api/shutdown');
  });
}
