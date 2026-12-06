#pragma once
#include <pgmspace.h>

// Stored in Flash (PROGMEM) to preserve ESP32-C3 SRAM.
const char WEB_UI_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <title>Robotic Arm ESP32-C3</title>
  <style>
    :root {
      --bg: #0f172a;
      --card: #1e293b;
      --text: #f1f5f9;
      --muted: #94a3b8;
      --accent: #38bdf8;
      --accent-hover: #0ea5e9;
      --danger: #f43f5e;
      --ok: #22c55e;
      --border: #334155;
    }
    * { box-sizing: border-box; }
    body {
      margin: 0;
      padding: 16px;
      font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
      background: var(--bg);
      color: var(--text);
      display: flex;
      justify-content: center;
    }
    .app {
      width: 100%;
      max-width: 440px;
    }
    header {
      display: flex;
      justify-content: space-between;
      align-items: center;
      margin-bottom: 14px;
    }
    h1 {
      font-size: 1.2rem;
      margin: 0;
      font-weight: 700;
      letter-spacing: 0.2px;
    }
    .badge {
      font-size: 0.75rem;
      padding: 4px 10px;
      border-radius: 999px;
      background: rgba(34, 197, 94, 0.15);
      color: var(--ok);
      border: 1px solid rgba(34, 197, 94, 0.35);
    }
    .badge.offline {
      background: rgba(244, 63, 94, 0.15);
      color: var(--danger);
      border-color: rgba(244, 63, 94, 0.35);
    }
    .card {
      background: var(--card);
      border: 1px solid var(--border);
      border-radius: 14px;
      padding: 16px;
      margin-bottom: 12px;
    }
    .axis {
      margin-bottom: 16px;
    }
    .axis:last-child {
      margin-bottom: 0;
    }
    .axis-header {
      display: flex;
      justify-content: space-between;
      align-items: baseline;
      margin-bottom: 6px;
    }
    .axis-name {
      font-size: 0.92rem;
      font-weight: 600;
    }
    .axis-pin {
      font-size: 0.75rem;
      color: var(--muted);
      margin-left: 6px;
    }
    .axis-val {
      font-variant-numeric: tabular-nums;
      font-size: 0.95rem;
      font-weight: 700;
      color: var(--accent);
    }
    input[type="range"] {
      width: 100%;
      height: 8px;
      border-radius: 4px;
      background: #334155;
      outline: none;
      -webkit-appearance: none;
      appearance: none;
      cursor: pointer;
    }
    input[type="range"]::-webkit-slider-thumb {
      -webkit-appearance: none;
      appearance: none;
      width: 22px;
      height: 22px;
      border-radius: 50%;
      background: var(--accent);
      border: 2px solid #fff;
      box-shadow: 0 2px 6px rgba(0, 0, 0, 0.35);
    }
    input[type="range"]:disabled {
      opacity: 0.4;
      cursor: not-allowed;
    }
    .row {
      display: flex;
      justify-content: space-between;
      align-items: center;
      gap: 10px;
    }
    .row + .row {
      margin-top: 12px;
      padding-top: 12px;
      border-top: 1px solid var(--border);
    }
    .label-group {
      display: flex;
      flex-direction: column;
    }
    .label-title {
      font-size: 0.9rem;
      font-weight: 600;
    }
    .label-sub {
      font-size: 0.75rem;
      color: var(--muted);
    }
    .switch {
      position: relative;
      display: inline-block;
      width: 48px;
      height: 26px;
      flex-shrink: 0;
    }
    .switch input {
      opacity: 0;
      width: 0;
      height: 0;
    }
    .slider-round {
      position: absolute;
      inset: 0;
      background: #475569;
      border-radius: 26px;
      transition: 0.2s;
      cursor: pointer;
    }
    .slider-round:before {
      content: "";
      position: absolute;
      width: 20px;
      height: 20px;
      left: 3px;
      bottom: 3px;
      background: #fff;
      border-radius: 50%;
      transition: 0.2s;
    }
    input:checked + .slider-round {
      background: var(--accent);
    }
    input:checked + .slider-round:before {
      transform: translateX(22px);
    }
    .btn-grid {
      display: grid;
      grid-template-columns: 1fr 1fr;
      gap: 10px;
    }
    button {
      padding: 11px 14px;
      border-radius: 10px;
      border: 1px solid var(--border);
      background: #0f172a;
      color: var(--text);
      font-size: 0.9rem;
      font-weight: 600;
      cursor: pointer;
      transition: background 0.15s, border-color 0.15s;
    }
    button:hover {
      background: #334155;
    }
    button.primary {
      background: var(--accent);
      color: #0f172a;
      border-color: var(--accent);
    }
    button.primary:hover {
      background: var(--accent-hover);
    }
    button.danger {
      border-color: rgba(244, 63, 94, 0.5);
      color: #fda4af;
    }
    button.danger:hover {
      background: rgba(244, 63, 94, 0.15);
    }
    footer {
      text-align: center;
      font-size: 0.75rem;
      color: var(--muted);
      margin-top: 6px;
    }
  </style>
</head>
<body>
  <div class="app">
    <header>
      <h1>Robotic Arm ESP32-C3</h1>
      <span id="status" class="badge">Connecting...</span>
    </header>

    <div class="card">
      <div class="axis">
        <div class="axis-header">
          <div><span class="axis-name">Base</span><span class="axis-pin" id="p1">GPIO 4</span></div>
          <span class="axis-val" id="v1">90&deg;</span>
        </div>
        <input type="range" id="s1" min="0" max="180" value="90" oninput="onSlide(1, this.value)">
      </div>

      <div class="axis">
        <div class="axis-header">
          <div><span class="axis-name">First Joint</span><span class="axis-pin" id="p2">GPIO 5</span></div>
          <span class="axis-val" id="v2">90&deg;</span>
        </div>
        <input type="range" id="s2" min="0" max="180" value="90" oninput="onSlide(2, this.value)">
      </div>

      <div class="axis">
        <div class="axis-header">
          <div><span class="axis-name">Second Joint</span><span class="axis-pin" id="p3">GPIO 6</span></div>
          <span class="axis-val" id="v3">90&deg;</span>
        </div>
        <input type="range" id="s3" min="0" max="180" value="90" oninput="onSlide(3, this.value)">
      </div>

      <div class="axis">
        <div class="axis-header">
          <div><span class="axis-name">Claw</span><span class="axis-pin" id="p4">GPIO 7</span></div>
          <span class="axis-val" id="v4">90&deg;</span>
        </div>
        <input type="range" id="s4" min="0" max="180" value="90" oninput="onSlide(4, this.value)">
      </div>
    </div>

    <div class="card">
      <div class="row">
        <div class="label-group">
          <span class="label-title">Magnets Mode</span>
          <span class="label-sub">Locks Claw servo when using magnet head</span>
        </div>
        <label class="switch">
          <input type="checkbox" id="magnets" onchange="toggleMagnets(this.checked)">
          <span class="slider-round"></span>
        </label>
      </div>

      <div class="row" style="flex-direction: column; align-items: stretch;">
        <div class="axis-header" style="margin-bottom: 4px;">
          <span class="label-title">Step Delay (Smoothness)</span>
          <span class="axis-val" id="vSpeed">10 ms</span>
        </div>
        <input type="range" id="speed" min="1" max="50" value="10" oninput="onSpeed(this.value)">
      </div>
    </div>

    <div class="card">
      <div class="btn-grid">
        <button class="primary" onclick="goHome()">Home (90&deg;)</button>
        <button class="danger" onclick="relaxServos()">Relax Servos</button>
      </div>
    </div>

    <footer id="info">ESP32-C3 Non-Blocking Servo Controller</footer>
  </div>

  <script>
    // Throttle slider requests per axis to keep single-core ESP32-C3 snappy
    const timers = {};
    const pending = {};

    function onSlide(id, val) {
      document.getElementById('v' + id).textContent = val + '\u00B0';
      pending[id] = val;
      if (!timers[id]) {
        timers[id] = setTimeout(() => {
          const angle = pending[id];
          timers[id] = null;
          fetch(`/api/servo?id=${id}&angle=${angle}`).catch(() => setOnline(false));
        }, 45);
      }
    }

    function onSpeed(val) {
      document.getElementById('vSpeed').textContent = val + ' ms';
      clearTimeout(timers.speed);
      timers.speed = setTimeout(() => {
        fetch(`/api/speed?delay=${val}`).catch(() => setOnline(false));
      }, 60);
    }

    function toggleMagnets(enabled) {
      document.getElementById('s4').disabled = enabled;
      fetch(`/api/magnets?state=${enabled ? 'on' : 'off'}`).catch(() => setOnline(false));
    }

    function goHome() {
      fetch('/api/home')
        .then(r => r.json())
        .then(applyState)
        .catch(() => setOnline(false));
    }

    function relaxServos() {
      fetch('/api/detach')
        .then(r => r.json())
        .then(applyState)
        .catch(() => setOnline(false));
    }

    function setOnline(ok) {
      const el = document.getElementById('status');
      el.textContent = ok ? 'Online' : 'Offline';
      el.className = ok ? 'badge' : 'badge offline';
    }

    function applyState(d) {
      setOnline(true);
      for (let i = 1; i <= 4; i++) {
        const angle = d['t' + i];
        document.getElementById('s' + i).value = angle;
        document.getElementById('v' + i).textContent = angle + '\u00B0';
        if (d.pins && d.pins[i - 1] !== undefined) {
          document.getElementById('p' + i).textContent = 'GPIO ' + d.pins[i - 1];
        }
      }
      document.getElementById('magnets').checked = d.magnets;
      document.getElementById('s4').disabled = d.magnets;
      document.getElementById('speed').value = d.speed;
      document.getElementById('vSpeed').textContent = d.speed + ' ms';
      document.getElementById('info').textContent =
        `PWM: ${d.attached ? 'Active' : 'Relaxed'} | Free Heap: ${Math.round(d.heap / 1024)} KB` +
        (d.rssi ? ` | RSSI: ${d.rssi} dBm` : ' | AP Mode');
    }

    function loadState() {
      fetch('/api/state')
        .then(r => r.json())
        .then(applyState)
        .catch(() => setOnline(false));
    }

    loadState();
  </script>
</body>
</html>
)rawliteral";
