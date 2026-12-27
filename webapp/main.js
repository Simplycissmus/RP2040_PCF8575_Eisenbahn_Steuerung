/**
 * RP2040 Stellwerk - Industrial Control Panel
 * Version 3.3 - Bilingual control desk
 *
 * Features: State Machine, Power Control, Stoppoint Simulation, Console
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
// Labels change in place so routes, manual stops and the lamp test keep running.
function label(element, en, de) {
  element.dataset.en = en;
  element.dataset.de = de;
  element.textContent = element.dataset[document.documentElement.lang];
}

function setLanguage(lang) {
  document.documentElement.lang = lang;
  document.querySelectorAll('[data-de]').forEach(el => {
    el.dataset.en ??= el.textContent;
    el.textContent = el.dataset[lang];
  });
  for (const attr of ['aria-label', 'title', 'alt']) {
    document.querySelectorAll(`[data-de-${attr}]`).forEach(el => {
      const english = 'data-en-' + attr;
      if (!el.hasAttribute(english)) el.setAttribute(english, el.getAttribute(attr));
      el.setAttribute(attr, el.getAttribute('data-' + lang + '-' + attr));
    });
  }
  document.querySelectorAll('[data-lang]').forEach(btn => {
    btn.setAttribute('aria-pressed', String(btn.dataset.lang === lang));
  });
}

function initLanguage() {
  const url = new URL(location.href);
  setLanguage(url.searchParams.get('lang') === 'de' ? 'de' : 'en');
  document.querySelectorAll('[data-lang]').forEach(btn => {
    btn.addEventListener('click', () => {
      const lang = btn.dataset.lang;
      setLanguage(lang);
      const current = new URL(location.href);
      if (lang === 'de') current.searchParams.set('lang', lang);
      else current.searchParams.delete('lang');
      history.replaceState(null, '', current);
    });
  });
}

const STATE_NAMES = {
  C: ['C (Home)', 'C (Grundzustand)'],
  D: ['D (Operating)', 'D (Betriebszustand)'],
  D1: ['D1 (Route ↻)', 'D1 (Fahrstrasse ↻)'],
  D2: ['D2 (Route ↺)', 'D2 (Fahrstrasse ↺)'],
  D3: ['D3 (Route ↻)', 'D3 (Fahrstrasse ↻)'],
  D4: ['D4 (Route ↺)', 'D4 (Fahrstrasse ↺)']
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
  function showTab() {
    const hash = location.hash.slice(1);
    const id = [...tabBtns].some(b => b.dataset.tab === hash) ? hash : 'simulator';
    tabBtns.forEach(btn => {
      const selected = btn.dataset.tab === id;
      btn.classList.toggle('active', selected);
      btn.setAttribute('aria-pressed', String(selected));
      btn.setAttribute('aria-controls', btn.dataset.tab);
    });
    tabPanels.forEach(panel => panel.classList.toggle('active', panel.id === id));
    window.scrollTo(0, 0);
  }
  tabBtns.forEach(btn => btn.addEventListener('click', () => {
    history.pushState(null, '', '#' + btn.dataset.tab);
    showTab();
  }));
  window.addEventListener('hashchange', showTab);
  window.addEventListener('popstate', () => {
    setLanguage(new URL(location.href).searchParams.get('lang') === 'de' ? 'de' : 'en');
  });
  showTab();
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
  powerBtn.disabled = true;
  label(powerBtn, 'Lamp test …', 'Lampentest …');
  if (!matchMedia('(prefers-reduced-motion: reduce)').matches) {
    await runStartupSequence();
  }
  systemPowered = true;
  powerBtn.disabled = false;
  updatePowerUI();
  transitionTo('C');
  log('Ready · Choose a route', 'Bereit · Fahrstrasse wählen');
}

function powerOff() {
  systemPowered = false;
  updatePowerUI();
  document.querySelectorAll('#simulator .active:not(.legend-item .led)').forEach(el => el.classList.remove('active'));
  document.querySelectorAll('#simulator .led, .led-indicator').forEach(el => el.removeAttribute('style'));
  document.querySelectorAll('#simulator [aria-pressed]').forEach(el => el.setAttribute('aria-pressed', 'false'));
  document.querySelectorAll('.switch-item').forEach(el => el.classList.remove('pulsing'));
  label(currentStateDisplay, 'Off', 'Aus');
  label(lastActionDisplay, 'Switched off', 'System ausgeschaltet');
  log('');
}

function updatePowerUI() {
  if (powerIndicator) {
    powerIndicator.classList.toggle('on', systemPowered);
  }
  if (powerLabel) {
    label(powerLabel, systemPowered ? 'System ON' : 'System OFF', systemPowered ? 'System EIN' : 'System AUS');
  }
  if (powerBtn) {
    label(powerBtn, systemPowered ? '⏻ Switch off' : '⏻ Switch on', systemPowered ? '⏻ Ausschalten' : '⏻ Einschalten');
    powerBtn.classList.toggle('off', systemPowered);
  }

  document.querySelectorAll('.mode-btn, .sp-btn, .console-btn').forEach(btn => {
    btn.disabled = !systemPowered;
  });
  // Enable/disable simulator controls
  const simulatorGrid = document.querySelector('.simulator-grid');
  const consoleSection = document.querySelector('.console-section');
  if (simulatorGrid) simulatorGrid.classList.toggle('disabled', !systemPowered);
  if (consoleSection) consoleSection.classList.toggle('disabled', !systemPowered);
}

async function runStartupSequence() {
  const leds = ['L_C', 'L_D', 'L_D1', 'L_D2', 'L_D3', 'L_D4'];

  log('Starting lamp test …', 'Starte LED Test-Sequenz...');

  // Individual LED test
  for (const led of leds) {
    log(`LED ${led} TEST`);
    await flashLed(led, 100);
    await delay(50);
  }

  // Blink all twice
  for (let i = 0; i < 2; i++) {
    log('All LEDs on', 'Alle LEDs AN');
    for (const led of leds) setSimLed(led, true);
    await delay(200);
    log('All LEDs off', 'Alle LEDs AUS');
    for (const led of leds) setSimLed(led, false);
    await delay(200);
  }

  log('Lamp test complete.', 'LED Test-Sequenz abgeschlossen.');

  // Turn off stoppoint LEDs
  for (let i = 1; i <= 11; i++) {
    const greenLed = document.getElementById(`led-green-${i}`);
    if (greenLed) greenLed.classList.remove('active');
  }
  log('Stop LEDs off.', 'Haltepunkt-LEDs initial ausgeschaltet.');

  await delay(300);
  log('System ready.', 'System bereit.');
}

function log(msg, de = msg) {
  if (startupLog) {
    label(startupLog, msg, de);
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
      el.style.background = on ? 'var(--phosphor-green)' : 'var(--bg-panel-inset)';
      el.style.boxShadow = on ? '0 0 15px var(--phosphor-green-glow), 0 0 30px var(--phosphor-green-glow)' : 'none';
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
      <div class="switch-state" id="switch-state-${i}" data-de="Geradeaus">Straight</div>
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
      label(stateEl, isAbzweig ? 'Diverging' : 'Straight', isAbzweig ? 'Abzweig' : 'Geradeaus');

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
        <div class="led green" id="led-green-${i}" title="L_${i}A (clear)" data-de-title="L_${i}A (Durchfahrt)"></div>
        <div class="led red" id="led-red-${i}" title="L_${i}B (stop)" data-de-title="L_${i}B (Halt)"></div>
      </div>
      <div class="stoppoint-buttons">
        <button class="sp-btn green" data-hp="${i}" data-action="green" aria-label="Stop point ${i}, clear" data-de-aria-label="Haltepunkt ${i} Durchfahrt" title="T_${i}A">A</button>
        <button class="sp-btn red" data-hp="${i}" data-action="red" aria-label="Stop point ${i}, stop" data-de-aria-label="Haltepunkt ${i} Halt" title="T_${i}B">B</button>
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
    label(lastActionDisplay, `T_${hp}${action === 'green' ? 'A' : 'B'} pressed`, `T_${hp}${action === 'green' ? 'A' : 'B'} gedrückt`);
  }
}

function updateStoppointDisplay(hpNum) {
  const isGreen = stoppointStates[hpNum - 1];
  const greenEl = document.getElementById(`led-green-${hpNum}`);
  const redEl = document.getElementById(`led-red-${hpNum}`);

  if (greenEl) greenEl.classList.toggle('active', isGreen);
  if (redEl) redEl.classList.toggle('active', !isGreen);

  document.querySelectorAll('#stoppoint-' + hpNum + ' button').forEach(btn => {
    btn.setAttribute('aria-pressed', String((btn.dataset.action === 'green') === isGreen));
  });
  // Also update console stoppoints
  updateConsoleStoppoint(hpNum, isGreen);
}

function updateStoppoints(state) {
  // StateManager only applies the defaults on C and D.
  const config = STOPPOINT_MATRIX[state];
  if (!config) return;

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
        <div class="led" id="console-sw-straight-${i}" title="L_W${i}→"></div>
      </div>
      <div class="console-switch-btns">
        <button class="console-btn" data-sw="${i}" data-dir="up" aria-label="Turnout ${i}, diverging" data-de-aria-label="Weiche ${i} Abzweig" title="T_W${i}↑">↑</button>
        <button class="console-btn" data-sw="${i}" data-dir="straight" aria-label="Turnout ${i}, straight" data-de-aria-label="Weiche ${i} Geradeaus" title="T_W${i}→">→</button>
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
    label(lastActionDisplay, `Console · T_W${sw}${dir === 'up' ? '↑' : '→'} pressed`, `Konsole: T_W${sw}${dir === 'up' ? '↑' : '→'} gedrückt`);
  }
}

function updateConsoleSwitchDisplay(swNum) {
  const isUp = consoleSwitchStates[swNum - 1];
  const upEl = document.getElementById(`console-sw-up-${swNum}`);
  const straightEl = document.getElementById(`console-sw-straight-${swNum}`);

  document.querySelectorAll('button[data-sw="' + swNum + '"]').forEach(btn => {
    btn.setAttribute('aria-pressed', String((btn.dataset.dir === 'up') === isUp));
  });
  if (upEl) {
    upEl.classList.toggle('active', isUp);
    upEl.style.background = isUp ? 'var(--phosphor-green)' : 'var(--bg-panel-inset)';
    upEl.style.boxShadow = isUp ? '0 0 12px var(--phosphor-green-glow)' : 'none';
  }
  if (straightEl) {
    straightEl.style.background = !isUp ? 'var(--indicator-blue)' : 'var(--bg-panel-inset)';
    straightEl.style.boxShadow = !isUp ? '0 0 12px rgba(0, 212, 255, 0.4)' : 'none';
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
    btn.setAttribute('aria-pressed', String(btn.dataset.state === newState));
  });

  if (currentStateDisplay) {
    label(currentStateDisplay, ...STATE_NAMES[newState]);
  }
  if (lastActionDisplay) {
    label(lastActionDisplay, `T_${newState === 'D' ? 'OP' : newState} pressed`, `Taste T_${newState === 'D' ? 'OP' : newState} gedrückt`);
  }
}

// ============================================
// ARCHITECTURE DIAGRAM
// ============================================
function renderArchitectureDiagram() {
  const container = document.getElementById('architecture-diagram');
  if (!container) return;

  // Industrial color palette
  const phosphorGreen = '#39ff14';
  const amber = '#ffb000';
  const cyanBlue = '#00d4ff';
  const metalDark = '#2a2f2c';
  const textDim = '#8a9a8c';
  const textBright = '#c4d4c6';

  container.innerHTML = `
    <svg width="900" height="450" viewBox="0 0 900 450" style="max-width: 100%;">
      <defs>
        <pattern id="grid" width="20" height="20" patternUnits="userSpaceOnUse">
          <path d="M 20 0 L 0 0 0 20" fill="none" stroke="rgba(57,255,20,0.03)" stroke-width="1"/>
        </pattern>
        <filter id="glow">
          <feGaussianBlur stdDeviation="2" result="coloredBlur"/>
          <feMerge>
            <feMergeNode in="coloredBlur"/>
            <feMergeNode in="SourceGraphic"/>
          </feMerge>
        </filter>
      </defs>
      <rect width="900" height="450" fill="url(#grid)"/>

      <!-- Power Supply Section -->
      <rect x="20" y="10" width="860" height="60" rx="4" fill="rgba(255,176,0,0.08)" stroke="${amber}" stroke-width="2"/>
      <text x="40" y="35" fill="${amber}" font-size="11" font-weight="bold" font-family="Orbitron, monospace" letter-spacing="2" data-de="STROMVERSORGUNG">POWER SUPPLY</text>
      <text x="200" y="47" fill="${textBright}" font-size="16" font-family="VT323, monospace">USB 5V</text>
      <text x="320" y="47" fill="${textDim}" font-size="16">→</text>
      <text x="360" y="47" fill="${phosphorGreen}" font-size="16" font-weight="bold" font-family="VT323, monospace" filter="url(#glow)">3.3V</text>
      <text x="580" y="47" fill="${amber}" font-size="16" font-family="VT323, monospace" data-de="15V EXTERN">15V EXTERNAL</text>

      <!-- RP2040 Main Unit -->
      <rect x="350" y="90" width="200" height="120" rx="6" fill="#0f1210" stroke="${cyanBlue}" stroke-width="2"/>
      <rect x="355" y="95" width="190" height="110" rx="4" fill="none" stroke="${metalDark}" stroke-width="1"/>
      <text x="450" y="125" text-anchor="middle" fill="${cyanBlue}" font-size="18" font-weight="bold" font-family="Orbitron, monospace" filter="url(#glow)">RP2040</text>
      <text x="450" y="148" text-anchor="middle" fill="${textDim}" font-size="12" font-family="Space Mono, monospace">RASPBERRY PI PICO</text>
      <text x="450" y="175" text-anchor="middle" fill="${phosphorGreen}" font-size="11" font-family="VT323, monospace">24 GPIO + I2C BUS</text>

      <!-- I2C Bus -->
      <line x1="450" y1="210" x2="450" y2="280" stroke="${cyanBlue}" stroke-width="3" stroke-dasharray="8,4"/>
      <text x="470" y="250" fill="${cyanBlue}" font-size="12" font-family="VT323, monospace">I2C</text>
      <line x1="130" y1="280" x2="770" y2="280" stroke="${cyanBlue}" stroke-width="3"/>

      <!-- PCF8575 @ 0x20 -->
      <g transform="translate(80, 300)">
        <rect width="150" height="80" rx="4" fill="#0f1210" stroke="${cyanBlue}" stroke-width="2"/>
        <text x="75" y="22" text-anchor="middle" fill="${textBright}" font-size="13" font-weight="bold" font-family="Orbitron, monospace">PCF8575</text>
        <text x="75" y="45" text-anchor="middle" fill="${cyanBlue}" font-size="14" font-family="VT323, monospace" filter="url(#glow)">0x20</text>
        <text x="75" y="68" text-anchor="middle" fill="${textDim}" font-size="10" font-family="Space Mono, monospace">T_1A–T_11A</text>
        <line x1="75" y1="-20" x2="75" y2="0" stroke="${cyanBlue}" stroke-width="2"/>
      </g>

      <!-- PCF8575 @ 0x21 -->
      <g transform="translate(375, 300)">
        <rect width="150" height="80" rx="4" fill="#0f1210" stroke="${cyanBlue}" stroke-width="2"/>
        <text x="75" y="22" text-anchor="middle" fill="${textBright}" font-size="13" font-weight="bold" font-family="Orbitron, monospace">PCF8575</text>
        <text x="75" y="45" text-anchor="middle" fill="${cyanBlue}" font-size="14" font-family="VT323, monospace" filter="url(#glow)">0x21</text>
        <text x="75" y="68" text-anchor="middle" fill="${textDim}" font-size="10" font-family="Space Mono, monospace">T_1B–T_11B</text>
        <line x1="75" y1="-20" x2="75" y2="0" stroke="${cyanBlue}" stroke-width="2"/>
      </g>

      <!-- PCF8575 @ 0x22 (Output) -->
      <g transform="translate(670, 300)">
        <rect width="150" height="80" rx="4" fill="#0f1210" stroke="${phosphorGreen}" stroke-width="2"/>
        <text x="75" y="22" text-anchor="middle" fill="${textBright}" font-size="13" font-weight="bold" font-family="Orbitron, monospace">PCF8575</text>
        <text x="75" y="45" text-anchor="middle" fill="${phosphorGreen}" font-size="14" font-family="VT323, monospace" filter="url(#glow)">0x22</text>
        <text x="75" y="68" text-anchor="middle" fill="${textDim}" font-size="10" font-family="Space Mono, monospace">L_1A–L_11A, L_D1–D4</text>
        <line x1="75" y1="-20" x2="75" y2="0" stroke="${cyanBlue}" stroke-width="2"/>
      </g>

      <!-- Input Panel (Buttons) -->
      <g transform="translate(20, 100)">
        <rect width="120" height="100" rx="4" fill="rgba(255,176,0,0.08)" stroke="${amber}" stroke-width="2"/>
        <text x="60" y="22" text-anchor="middle" fill="${amber}" font-size="10" font-weight="bold" font-family="Orbitron, monospace" data-de="TASTER">BUTTONS</text>
        <text x="60" y="42" text-anchor="middle" fill="${textBright}" font-size="12" font-family="VT323, monospace">T_C, T_OP</text>
        <text x="60" y="58" text-anchor="middle" fill="${textBright}" font-size="12" font-family="VT323, monospace">T_D1–T_D4</text>
        <text x="60" y="80" text-anchor="middle" fill="${textDim}" font-size="10" font-family="Space Mono, monospace">6x INPUT</text>
        <line x1="120" y1="50" x2="350" y2="130" stroke="${amber}" stroke-width="1" stroke-dasharray="4,3"/>
      </g>

      <!-- Output Panel (Relays) -->
      <g transform="translate(760, 100)">
        <rect width="120" height="100" rx="4" fill="rgba(57,255,20,0.08)" stroke="${phosphorGreen}" stroke-width="2"/>
        <text x="60" y="22" text-anchor="middle" fill="${phosphorGreen}" font-size="10" font-weight="bold" font-family="Orbitron, monospace" data-de="RELAIS">RELAYS</text>
        <text x="60" y="42" text-anchor="middle" fill="${textBright}" font-size="12" font-family="VT323, monospace">RL1, RL2</text>
        <text x="60" y="58" text-anchor="middle" fill="${textBright}" font-size="12" font-family="VT323, monospace">R_W1–R_W7</text>
        <text x="60" y="80" text-anchor="middle" fill="${textDim}" font-size="10" font-family="Space Mono, monospace">16x OUTPUT</text>
        <line x1="0" y1="50" x2="-210" y2="130" stroke="${phosphorGreen}" stroke-width="1" stroke-dasharray="4,3"/>
      </g>

      <!-- External Console -->
      <rect x="80" y="400" width="740" height="40" rx="4" fill="rgba(255,176,0,0.05)" stroke="${amber}" stroke-width="2" stroke-dasharray="6,3"/>
      <text x="450" y="425" text-anchor="middle" fill="${amber}" font-size="12" font-family="Orbitron, monospace" letter-spacing="1" data-de="EXTERNE KONSOLE 15V: T_W1–W7, L_W1–W7, L_1B–L_11B">EXTERNAL CONSOLE 15 V · T_W1–W7, L_W1–W7, L_1B–L_11B</text>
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
// Centres on the KiCad render, as percentages of the full image.
function initBoardTour() {
  const parts = {
    J4: [9, 47, 'J4 · The A button for stop 3 connects to this header.', 'J4 · Hier kommt das Signal der A-Taste von Haltepunkt 3 an.'],
    U1: [14.2, 35.8, 'U1 · This PCF8575 reads all eleven A buttons.', 'U1 · Dieser PCF8575 liest die elf A-Taster ein.'],
    U3: [45.8, 56.5, 'U3 · The ESP32-S3 reads the button over I²C and selects the green light for stop 3.', 'U3 · Der ESP32-S3 liest den Taster über I²C und wählt die grüne Anzeige für Haltepunkt 3.'],
    U4: [31.5, 35.5, 'U4 · A second PCF8575 switches the indicator output.', 'U4 · Ein weiterer PCF8575 schaltet den Ausgang für die Anzeige.'],
    J5: [19.6, 47, 'J5 · The signal returns to the desk here. The green light for stop 3 comes on.', 'J5 · Hier geht das Signal zurück zum Stellpult. Die grüne Anzeige für Haltepunkt 3 leuchtet.']
  };
  const marker = document.querySelector('.locator');
  const buttons = document.querySelectorAll('[data-part]');
  const select = ref => {
    const [x, y, en, de] = parts[ref];
    marker.style.left = x + '%';
    marker.style.top = y + '%';
    marker.textContent = ref;
    buttons.forEach(button => button.setAttribute('aria-pressed', String(button.dataset.part === ref)));
    label(document.querySelector('.signal-note'), en, de);
  };
  buttons.forEach(button => button.addEventListener('click', () => select(button.dataset.part)));
  select('J4');
}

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
  initLanguage();
  initBoardTour();

  // Attach mode button handlers
  modeBtns.forEach(btn => {
    btn.addEventListener('click', () => {
      transitionTo(btn.dataset.state);
    });
  });

  // Initial state
  updatePowerUI();

  console.log('Railway signal box v3.3 // Industrial Control Panel initialized');
}

document.addEventListener('DOMContentLoaded', init);
