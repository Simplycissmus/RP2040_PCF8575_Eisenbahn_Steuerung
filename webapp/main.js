/**
 * Railway Control Explorer - Main Application Logic
 * Version 2.1 - Enhanced with Power Control, Full Stoppoint Simulation, Console
 * 
 * Based on: Technische Dokumentation Version 6.3
 */

// ============================================
// STATE MATRICES (from documentation)
// ============================================

// Matrix 3.3: Weichenzustand (true = Abzweig ↑, false = Geradeaus →)
const SWITCH_MATRIX = {
  C: [false, false, false, false, false, true, false],
  D: [true, false, false, true, false, true, false],
  D1: [true, false, false, true, false, true, false],
  D2: [true, true, false, true, false, true, false],
  D3: [true, false, false, true, false, false, false],
  D4: [true, false, false, true, false, false, true]
};

// Matrix 3.4: Haltepunkt-LEDs defaults (L_xA = grün)
const STOPPOINT_MATRIX = {
  C: [true, false, false, false, false, true, true, false, false, false, true],
  D: [false, true, false, false, false, true, false, false, false, false, true]
};

// Matrix 3.1: Hauptrelais
const RELAY_MATRIX = {
  C: [false, false],
  D: [true, true],
  D1: [true, false],
  D2: [true, false],
  D3: [true, false],
  D4: [true, false]
};

// State names
const STATE_NAMES = {
  C: 'C (Grundzustand)',
  D: 'D (Betriebszustand)',
  D1: 'D1 (Fahrstraße ↻)',
  D2: 'D2 (Fahrstraße ↺)',
  D3: 'D3 (Fahrstraße ↻)',
  D4: 'D4 (Fahrstraße ↺)'
};

// ============================================
// APPLICATION STATE
// ============================================
let systemPowered = false;
let currentState = 'C';

// Stoppoint states: true = green (L_xA), false = red (L_xB)
let stoppointStates = new Array(11).fill(true);

// Console switch states: true = Abzweig, false = Geradeaus
let consoleSwitchStates = new Array(7).fill(false);

// ============================================
// DOM ELEMENTS
// ============================================
const tabBtns = document.querySelectorAll('.tab-btn');
const tabPanels = document.querySelectorAll('.tab-panel');
const modeBtns = document.querySelectorAll('.mode-btn');
const switchesContainer = document.getElementById('switches-container');
const stoppointsContainer = document.getElementById('stoppoints-container');
const currentStateDisplay = document.getElementById('current-state-display');
const lastActionDisplay = document.getElementById('last-action-display');
const powerBtn = document.getElementById('power-btn');
const powerIndicator = document.getElementById('power-indicator');
const powerLabel = document.getElementById('power-label');
const startupLog = document.getElementById('startup-log');
const consoleSwitchesContainer = document.getElementById('console-switches');
const consoleStoppointsContainer = document.getElementById('console-stoppoints');

// ============================================
// TAB NAVIGATION
// ============================================
function initTabs() {
  tabBtns.forEach(btn => {
    btn.addEventListener('click', () => {
      const tabId = btn.dataset.tab;
      tabBtns.forEach(b => b.classList.remove('active'));
      btn.classList.add('active');
      tabPanels.forEach(panel => {
        panel.classList.toggle('active', panel.id === tabId);
      });
    });
  });
}

// ============================================
// POWER CONTROL
// ============================================
function initPowerControl() {
  if (!powerBtn) return;

  powerBtn.addEventListener('click', togglePower);
  updatePowerUI();
}

function togglePower() {
  if (systemPowered) {
    powerOff();
  } else {
    powerOn();
  }
}

async function powerOn() {
  systemPowered = true;
  updatePowerUI();

  // Run startup sequence
  await runStartupSequence();

  // Initialize to state C
  transitionTo('C');
}

function powerOff() {
  systemPowered = false;
  updatePowerUI();

  // Reset all LEDs
  document.querySelectorAll('.led').forEach(led => led.classList.remove('active'));
  document.querySelectorAll('.switch-item').forEach(sw => sw.classList.remove('pulsing'));
  document.querySelectorAll('.relay').forEach(r => r.classList.remove('active'));
  document.querySelectorAll('.mode-btn').forEach(btn => btn.classList.remove('active'));

  if (startupLog) startupLog.textContent = '';
  if (lastActionDisplay) lastActionDisplay.textContent = 'System ausgeschaltet';
}

function updatePowerUI() {
  if (powerIndicator) {
    powerIndicator.classList.toggle('on', systemPowered);
  }
  if (powerLabel) {
    powerLabel.textContent = systemPowered ? 'System EIN' : 'System AUS';
  }
  if (powerBtn) {
    powerBtn.textContent = systemPowered ? '⏻ Ausschalten' : '⏻ Einschalten';
    powerBtn.classList.toggle('off', systemPowered);
  }

  // Enable/disable simulator controls
  const simulatorGrid = document.querySelector('.simulator-grid');
  const consoleSection = document.querySelector('.console-section');
  if (simulatorGrid) simulatorGrid.classList.toggle('disabled', !systemPowered);
  if (consoleSection) consoleSection.classList.toggle('disabled', !systemPowered);
}

async function runStartupSequence() {
  const leds = ['L_C', 'L_D', 'L_D1', 'L_D2', 'L_D3', 'L_D4'];

  log('Starte LED Test-Sequenz...');

  // Individual LED test
  for (const led of leds) {
    log(`LED ${led} TEST`);
    await flashLed(led, 100);
    await delay(50);
  }

  // Blink all twice
  for (let i = 0; i < 2; i++) {
    log('Alle LEDs AN');
    for (const led of leds) setSimLed(led, true);
    await delay(200);
    log('Alle LEDs AUS');
    for (const led of leds) setSimLed(led, false);
    await delay(200);
  }

  log('LED Test-Sequenz abgeschlossen.');

  // Turn off stoppoint LEDs
  for (let i = 1; i <= 11; i++) {
    const greenLed = document.getElementById(`led-green-${i}`);
    if (greenLed) greenLed.classList.remove('active');
  }
  log('Haltepunkt-LEDs initial ausgeschaltet.');

  await delay(300);
  log('System bereit.');
}

function log(msg) {
  if (startupLog) {
    startupLog.textContent = msg;
  }
}

function delay(ms) {
  return new Promise(resolve => setTimeout(resolve, ms));
}

async function flashLed(ledName, duration) {
  setSimLed(ledName, true);
  await delay(duration);
  setSimLed(ledName, false);
}

function setSimLed(ledName, on) {
  const mapping = {
    'L_C': 'led-c',
    'L_D': 'led-d',
    'L_D1': 'led-d1',
    'L_D2': 'led-d2',
    'L_D3': 'led-d3',
    'L_D4': 'led-d4'
  };
  const id = mapping[ledName];
  if (id) {
    const el = document.getElementById(id);
    if (el) {
      el.style.background = on ? 'var(--accent-green)' : 'var(--bg-primary)';
      el.style.boxShadow = on ? '0 0 10px var(--accent-green)' : 'none';
    }
  }
}

// ============================================
// SWITCH RENDERING
// ============================================
function renderSwitches() {
  if (!switchesContainer) return;
  switchesContainer.innerHTML = '';

  for (let i = 1; i <= 7; i++) {
    const switchItem = document.createElement('div');
    switchItem.className = 'switch-item';
    switchItem.id = `switch-${i}`;
    switchItem.innerHTML = `
      <div class="switch-label">W${i}</div>
      <div class="switch-direction" id="switch-dir-${i}">→</div>
      <div class="switch-state" id="switch-state-${i}">Geradeaus</div>
    `;
    switchesContainer.appendChild(switchItem);
  }
}

function updateSwitches(state) {
  const config = SWITCH_MATRIX[state];

  config.forEach((isAbzweig, idx) => {
    const switchNum = idx + 1;
    const dirEl = document.getElementById(`switch-dir-${switchNum}`);
    const stateEl = document.getElementById(`switch-state-${switchNum}`);
    const itemEl = document.getElementById(`switch-${switchNum}`);

    if (dirEl && stateEl && itemEl) {
      dirEl.textContent = isAbzweig ? '↑' : '→';
      stateEl.textContent = isAbzweig ? 'Abzweig' : 'Geradeaus';

      itemEl.classList.add('pulsing');
      setTimeout(() => itemEl.classList.remove('pulsing'), 1000);
    }
  });
}

// ============================================
// STOPPOINT RENDERING (Enhanced with buttons)
// ============================================
function renderStoppoints() {
  if (!stoppointsContainer) return;
  stoppointsContainer.innerHTML = '';

  for (let i = 1; i <= 11; i++) {
    const spItem = document.createElement('div');
    spItem.className = 'stoppoint-item';
    spItem.id = `stoppoint-${i}`;
    spItem.innerHTML = `
      <div class="stoppoint-label">HP${i}</div>
      <div class="stoppoint-leds">
        <div class="led green" id="led-green-${i}" title="L_${i}A (Durchfahrt)"></div>
        <div class="led red" id="led-red-${i}" title="L_${i}B (Halt)"></div>
      </div>
      <div class="stoppoint-buttons">
        <button class="sp-btn green" data-hp="${i}" data-action="green" title="T_${i}A">A</button>
        <button class="sp-btn red" data-hp="${i}" data-action="red" title="T_${i}B">B</button>
      </div>
    `;
    stoppointsContainer.appendChild(spItem);
  }

  // Add event listeners
  stoppointsContainer.querySelectorAll('.sp-btn').forEach(btn => {
    btn.addEventListener('click', handleStoppointButton);
  });
}

function handleStoppointButton(e) {
  if (!systemPowered) return;

  const hp = parseInt(e.target.dataset.hp);
  const action = e.target.dataset.action;

  // Toggle: green = durchfahrt, red = halt
  stoppointStates[hp - 1] = (action === 'green');

  updateStoppointDisplay(hp);

  if (lastActionDisplay) {
    lastActionDisplay.textContent = `T_${hp}${action === 'green' ? 'A' : 'B'} gedrückt`;
  }
}

function updateStoppointDisplay(hpNum) {
  const isGreen = stoppointStates[hpNum - 1];
  const greenEl = document.getElementById(`led-green-${hpNum}`);
  const redEl = document.getElementById(`led-red-${hpNum}`);

  if (greenEl) greenEl.classList.toggle('active', isGreen);
  if (redEl) redEl.classList.toggle('active', !isGreen);

  // Also update console stoppoints
  updateConsoleStoppoint(hpNum, isGreen);
}

function updateStoppoints(state) {
  const effectiveState = ['D1', 'D2', 'D3', 'D4'].includes(state) ? 'D' : state;
  const config = STOPPOINT_MATRIX[effectiveState];

  // Reset to state defaults
  config.forEach((isGreen, idx) => {
    stoppointStates[idx] = isGreen;
    updateStoppointDisplay(idx + 1);
  });
}

// ============================================
// CONSOLE SIMULATION
// ============================================
function renderConsoleSwitches() {
  if (!consoleSwitchesContainer) return;
  consoleSwitchesContainer.innerHTML = '';

  for (let i = 1; i <= 7; i++) {
    const sw = document.createElement('div');
    sw.className = 'console-switch';
    sw.innerHTML = `
      <div class="console-switch-label">W${i}</div>
      <div class="console-switch-leds">
        <div class="led green" id="console-sw-up-${i}" title="L_W${i}↑"></div>
        <div class="led" id="console-sw-straight-${i}" title="L_W${i}→" style="background: var(--accent-blue);"></div>
      </div>
      <div class="console-switch-btns">
        <button class="console-btn" data-sw="${i}" data-dir="up" title="T_W${i}↑">↑</button>
        <button class="console-btn" data-sw="${i}" data-dir="straight" title="T_W${i}→">→</button>
      </div>
    `;
    consoleSwitchesContainer.appendChild(sw);
  }

  // Add event listeners
  consoleSwitchesContainer.querySelectorAll('.console-btn').forEach(btn => {
    btn.addEventListener('click', handleConsoleSwitchButton);
  });
}

function handleConsoleSwitchButton(e) {
  if (!systemPowered) return;

  const sw = parseInt(e.target.dataset.sw);
  const dir = e.target.dataset.dir;

  consoleSwitchStates[sw - 1] = (dir === 'up');
  updateConsoleSwitchDisplay(sw);

  if (lastActionDisplay) {
    lastActionDisplay.textContent = `Konsole: T_W${sw}${dir === 'up' ? '↑' : '→'} gedrückt`;
  }
}

function updateConsoleSwitchDisplay(swNum) {
  const isUp = consoleSwitchStates[swNum - 1];
  const upEl = document.getElementById(`console-sw-up-${swNum}`);
  const straightEl = document.getElementById(`console-sw-straight-${swNum}`);

  if (upEl) {
    upEl.classList.toggle('active', isUp);
    upEl.style.background = isUp ? 'var(--accent-green)' : 'var(--bg-primary)';
    upEl.style.boxShadow = isUp ? '0 0 8px var(--accent-green)' : 'none';
  }
  if (straightEl) {
    straightEl.style.background = !isUp ? 'var(--accent-blue)' : 'var(--bg-primary)';
    straightEl.style.boxShadow = !isUp ? '0 0 8px var(--accent-blue)' : 'none';
  }
}

function renderConsoleStoppoints() {
  if (!consoleStoppointsContainer) return;
  consoleStoppointsContainer.innerHTML = '';

  for (let i = 1; i <= 11; i++) {
    const sp = document.createElement('div');
    sp.className = 'console-sp';
    sp.innerHTML = `
      <div class="led red" id="console-sp-red-${i}" title="L_${i}B"></div>
      <div class="console-sp-label">${i}B</div>
    `;
    consoleStoppointsContainer.appendChild(sp);
  }
}

function updateConsoleStoppoint(hpNum, isGreen) {
  const redEl = document.getElementById(`console-sp-red-${hpNum}`);
  if (redEl) {
    redEl.classList.toggle('active', !isGreen);
  }
}

// ============================================
// RELAY & LED UPDATES
// ============================================
function updateRelays(state) {
  const [rl1, rl2] = RELAY_MATRIX[state];

  const rl1El = document.getElementById('relay-rl1');
  const rl2El = document.getElementById('relay-rl2');

  if (rl1El) rl1El.classList.toggle('active', rl1);
  if (rl2El) rl2El.classList.toggle('active', rl2);
}

function updateModeLeds(state) {
  const ledIds = ['c', 'd', 'd1', 'd2', 'd3', 'd4'];
  const states = ['C', 'D', 'D1', 'D2', 'D3', 'D4'];

  states.forEach((s, idx) => {
    setSimLed(`L_${s === 'C' ? 'C' : s === 'D' ? 'D' : s}`, s === state);
  });
}

// ============================================
// STATE TRANSITION
// ============================================
function transitionTo(newState) {
  if (!systemPowered) return;

  currentState = newState;

  updateSwitches(newState);
  updateStoppoints(newState);
  updateRelays(newState);
  updateModeLeds(newState);

  // Sync console switches with RP2040 switches
  SWITCH_MATRIX[newState].forEach((isAbzweig, idx) => {
    consoleSwitchStates[idx] = isAbzweig;
    updateConsoleSwitchDisplay(idx + 1);
  });

  modeBtns.forEach(btn => {
    btn.classList.toggle('active', btn.dataset.state === newState);
  });

  if (currentStateDisplay) {
    currentStateDisplay.textContent = STATE_NAMES[newState];
  }
  if (lastActionDisplay) {
    lastActionDisplay.textContent = `Taste T_${newState === 'D' ? 'OP' : newState} gedrückt`;
  }
}

// ============================================
// ARCHITECTURE DIAGRAM
// ============================================
function renderArchitectureDiagram() {
  const container = document.getElementById('architecture-diagram');
  if (!container) return;

  container.innerHTML = `
    <svg width="900" height="450" viewBox="0 0 900 450" style="max-width: 100%;">
      <defs>
        <pattern id="grid" width="20" height="20" patternUnits="userSpaceOnUse">
          <path d="M 20 0 L 0 0 0 20" fill="none" stroke="rgba(255,255,255,0.03)" stroke-width="1"/>
        </pattern>
      </defs>
      <rect width="900" height="450" fill="url(#grid)"/>
      
      <rect x="20" y="10" width="860" height="60" rx="8" fill="rgba(230,126,34,0.1)" stroke="#e67e22" stroke-width="1"/>
      <text x="40" y="35" fill="#e67e22" font-size="12" font-weight="600">STROMVERSORGUNG</text>
      <text x="200" y="45" fill="#fff" font-size="14" font-family="monospace">USB 5V</text>
      <text x="340" y="45" fill="#fff" font-size="14">→</text>
      <text x="380" y="45" fill="#2ecc71" font-size="14" font-weight="600" font-family="monospace">3.3V</text>
      <text x="600" y="45" fill="#e67e22" font-size="14" font-family="monospace">15V (Konsole)</text>
      
      <rect x="350" y="90" width="200" height="120" rx="10" fill="#111820" stroke="#3498db" stroke-width="2"/>
      <text x="450" y="130" text-anchor="middle" fill="#fff" font-size="16" font-weight="bold">RP2040</text>
      <text x="450" y="150" text-anchor="middle" fill="#8b949e" font-size="11">Raspberry Pi Pico</text>
      <text x="450" y="175" text-anchor="middle" fill="#3498db" font-size="10" font-family="monospace">24 GPIO + I2C</text>
      
      <line x1="450" y1="210" x2="450" y2="280" stroke="#3498db" stroke-width="3" stroke-dasharray="5,3"/>
      <text x="465" y="245" fill="#3498db" font-size="10" font-family="monospace">I2C</text>
      <line x1="130" y1="280" x2="770" y2="280" stroke="#3498db" stroke-width="3"/>
      
      <g transform="translate(80, 300)">
        <rect width="150" height="80" rx="8" fill="#111820" stroke="#3498db" stroke-width="1"/>
        <text x="75" y="25" text-anchor="middle" fill="#fff" font-size="12" font-weight="600">PCF8575</text>
        <text x="75" y="45" text-anchor="middle" fill="#3498db" font-size="11" font-family="monospace">0x20</text>
        <text x="75" y="65" text-anchor="middle" fill="#8b949e" font-size="9">T_1A–T_11A</text>
        <line x1="75" y1="-20" x2="75" y2="0" stroke="#3498db" stroke-width="2"/>
      </g>
      
      <g transform="translate(375, 300)">
        <rect width="150" height="80" rx="8" fill="#111820" stroke="#3498db" stroke-width="1"/>
        <text x="75" y="25" text-anchor="middle" fill="#fff" font-size="12" font-weight="600">PCF8575</text>
        <text x="75" y="45" text-anchor="middle" fill="#3498db" font-size="11" font-family="monospace">0x21</text>
        <text x="75" y="65" text-anchor="middle" fill="#8b949e" font-size="9">T_1B–T_11B</text>
        <line x1="75" y1="-20" x2="75" y2="0" stroke="#3498db" stroke-width="2"/>
      </g>
      
      <g transform="translate(670, 300)">
        <rect width="150" height="80" rx="8" fill="#111820" stroke="#2ecc71" stroke-width="1"/>
        <text x="75" y="25" text-anchor="middle" fill="#fff" font-size="12" font-weight="600">PCF8575</text>
        <text x="75" y="45" text-anchor="middle" fill="#2ecc71" font-size="11" font-family="monospace">0x22</text>
        <text x="75" y="65" text-anchor="middle" fill="#8b949e" font-size="9">L_1A–L_11A, L_D1–D4</text>
        <line x1="75" y1="-20" x2="75" y2="0" stroke="#3498db" stroke-width="2"/>
      </g>
      
      <g transform="translate(20, 100)">
        <rect width="120" height="100" rx="6" fill="rgba(241,196,15,0.1)" stroke="#f1c40f" stroke-width="1"/>
        <text x="60" y="20" text-anchor="middle" fill="#f1c40f" font-size="10" font-weight="600">TASTER</text>
        <text x="60" y="40" text-anchor="middle" fill="#fff" font-size="9">T_C, T_D</text>
        <text x="60" y="55" text-anchor="middle" fill="#fff" font-size="9">T_D1–T_D4</text>
        <text x="60" y="75" text-anchor="middle" fill="#8b949e" font-size="8">6x Input</text>
        <line x1="120" y1="50" x2="350" y2="130" stroke="#f1c40f" stroke-width="1" stroke-dasharray="3,2"/>
      </g>
      
      <g transform="translate(760, 100)">
        <rect width="120" height="100" rx="6" fill="rgba(46,204,113,0.1)" stroke="#2ecc71" stroke-width="1"/>
        <text x="60" y="20" text-anchor="middle" fill="#2ecc71" font-size="10" font-weight="600">RELAIS</text>
        <text x="60" y="40" text-anchor="middle" fill="#fff" font-size="9">RL1, RL2</text>
        <text x="60" y="55" text-anchor="middle" fill="#fff" font-size="9">R_W1–R_W7</text>
        <text x="60" y="75" text-anchor="middle" fill="#8b949e" font-size="8">16x Output</text>
        <line x1="0" y1="50" x2="-210" y2="130" stroke="#2ecc71" stroke-width="1" stroke-dasharray="3,2"/>
      </g>
      
      <rect x="80" y="400" width="740" height="40" rx="6" fill="rgba(230,126,34,0.1)" stroke="#e67e22" stroke-width="1" stroke-dasharray="4,2"/>
      <text x="450" y="425" text-anchor="middle" fill="#e67e22" font-size="11">EXTERNE KONSOLE (15V): T_W1–W7, L_W1–W7, L_1B–L_11B</text>
    </svg>
  `;
}

// ============================================
// MATRIX TABLES
// ============================================
function renderSwitchMatrixTable() {
  const tbody = document.getElementById('switch-matrix-body');
  if (!tbody) return;

  const states = ['C', 'D', 'D1', 'D2', 'D3', 'D4'];

  tbody.innerHTML = states.map(state => {
    const config = SWITCH_MATRIX[state];
    return `
      <tr>
        <td>${state}</td>
        ${config.map(isAbzweig => `<td>${isAbzweig ? '↑' : '→'}</td>`).join('')}
      </tr>
    `;
  }).join('');
}

function renderHpMatrixTable() {
  const tbody = document.getElementById('hp-matrix-body');
  if (!tbody) return;

  tbody.innerHTML = `
    <tr>
      <td>C</td>
      ${STOPPOINT_MATRIX.C.map(on => `<td class="${on ? 'active' : ''}">${on ? '●' : '○'}</td>`).join('')}
    </tr>
    <tr>
      <td>D</td>
      ${STOPPOINT_MATRIX.D.map(on => `<td class="${on ? 'active' : ''}">${on ? '●' : '○'}</td>`).join('')}
    </tr>
  `;
}

// ============================================
// INITIALIZATION
// ============================================
function init() {
  initTabs();
  initPowerControl();

  renderSwitches();
  renderStoppoints();
  renderConsoleSwitches();
  renderConsoleStoppoints();
  renderArchitectureDiagram();
  renderSwitchMatrixTable();
  renderHpMatrixTable();

  // Attach mode button handlers
  modeBtns.forEach(btn => {
    btn.addEventListener('click', () => {
      transitionTo(btn.dataset.state);
    });
  });

  // Initial state
  updatePowerUI();

  console.log('Railway Control Explorer v2.1 initialized');
}

document.addEventListener('DOMContentLoaded', init);
