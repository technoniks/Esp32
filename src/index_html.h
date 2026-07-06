#ifndef INDEX_HTML_H
#define INDEX_HTML_H

#include <Arduino.h>

// --- HTML Control Panel Webpage ---
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP32 IoT Dashboard</title>
    <style>
        :root {
            --bg: #0b0f17;
            --card-bg: #161e2e;
            --border: #243049;
            --text: #f3f4f6;
            --text-muted: #9ca3af;
            --primary: #2563eb;
            --primary-glow: rgba(37, 99, 235, 0.4);
            --active: #10b981;
            --active-glow: rgba(16, 185, 129, 0.3);
            --slider-track: #1f2937;
        }

        * {
            box-sizing: border-box;
            margin: 0;
            padding: 0;
            user-select: none;
            -webkit-user-select: none;
            font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
        }

        body {
            background-color: var(--bg);
            color: var(--text);
            min-height: 100vh;
            display: flex;
            justify-content: center;
            align-items: center;
            padding: 20px;
        }

        .container {
            width: 100%;
            max-width: 900px;
            text-align: center;
        }

        header {
            margin-bottom: 30px;
        }

        h1 {
            font-size: 1.8rem;
            font-weight: 800;
            letter-spacing: -0.5px;
            margin-bottom: 6px;
        }

        .subtitle {
            font-size: 0.95rem;
            color: var(--text-muted);
        }

        /* Dashboard Grid Layout */
        .dashboard-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(280px, 1fr));
            gap: 20px;
            margin-bottom: 30px;
        }

        /* Peripheral Card Styling */
        .card {
            background-color: var(--card-bg);
            border: 1px solid var(--border);
            border-radius: 20px;
            padding: 24px;
            box-shadow: 0 10px 30px rgba(0, 0, 0, 0.5);
            display: flex;
            flex-direction: column;
            justify-content: space-between;
            min-height: 240px;
            transition: transform 0.2s ease, box-shadow 0.2s ease;
        }

        .card:hover {
            transform: translateY(-2px);
            box-shadow: 0 12px 35px rgba(0, 0, 0, 0.6);
        }

        .card-header {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 20px;
            border-bottom: 1px solid rgba(255, 255, 255, 0.05);
            padding-bottom: 12px;
        }

        .card-header h3 {
            font-size: 1.1rem;
            font-weight: 700;
            color: var(--text);
        }

        .status-badge {
            font-size: 0.75rem;
            font-weight: 700;
            text-transform: uppercase;
            letter-spacing: 0.5px;
            color: var(--text-muted);
            background: rgba(255, 255, 255, 0.05);
            padding: 4px 10px;
            border-radius: 12px;
            transition: all 0.25s ease;
        }

        .status-badge.active {
            color: var(--active);
            background: rgba(16, 185, 129, 0.1);
        }

        .card-body {
            flex-grow: 1;
            display: flex;
            flex-direction: column;
            justify-content: center;
            align-items: center;
            gap: 20px;
        }

        /* Power LED controls */
        .power-control {
            display: flex;
            justify-content: center;
            align-items: center;
        }

        .power-btn {
            width: 80px;
            height: 80px;
            border-radius: 50%;
            border: none;
            outline: none;
            cursor: pointer;
            background-color: #1f2937;
            display: flex;
            justify-content: center;
            align-items: center;
            box-shadow: 0 6px 12px rgba(0,0,0,0.3), inset 0 2px 4px rgba(255,255,255,0.05);
            transition: all 0.25s cubic-bezier(0.4, 0, 0.2, 1);
        }

        .power-btn svg {
            width: 34px;
            height: 34px;
            fill: none;
            stroke: var(--text-muted);
            stroke-width: 3;
            stroke-linecap: round;
            stroke-linejoin: round;
            transition: all 0.25s ease;
        }

        .power-btn.active {
            background-color: var(--active);
            box-shadow: 0 0 20px var(--active-glow), 0 6px 12px rgba(16, 185, 129, 0.2);
        }

        .power-btn.active svg {
            stroke: #ffffff;
            transform: scale(1.05);
        }

        /* Slider Controls */
        .slider-group {
            width: 100%;
            text-align: left;
        }

        .slider-info {
            display: flex;
            justify-content: space-between;
            margin-bottom: 8px;
        }

        .slider-info .label {
            font-size: 0.8rem;
            color: var(--text-muted);
            font-weight: 600;
        }

        .slider-info .value {
            font-size: 0.85rem;
            font-weight: 700;
            color: var(--text);
        }

        .pwm-slider {
            -webkit-appearance: none;
            width: 100%;
            height: 6px;
            border-radius: 3px;
            background: var(--slider-track);
            outline: none;
        }

        .pwm-slider::-webkit-slider-thumb {
            -webkit-appearance: none;
            appearance: none;
            width: 20px;
            height: 20px;
            border-radius: 50%;
            background: #ffffff;
            cursor: pointer;
            box-shadow: 0 2px 5px rgba(0,0,0,0.4);
            transition: transform 0.1s, background-color 0.2s;
        }

        .pwm-slider::-webkit-slider-thumb:active {
            transform: scale(1.2);
            background-color: var(--active);
        }

        /* Switch Card Controls */
        .switch-body {
            justify-content: center;
        }

        .toggle-switch {
            position: relative;
            display: inline-block;
            width: 68px;
            height: 36px;
        }

        .toggle-switch input {
            opacity: 0;
            width: 0;
            height: 0;
        }

        .toggle-slider {
            position: absolute;
            cursor: pointer;
            top: 0; left: 0; right: 0; bottom: 0;
            background-color: #1f2937;
            transition: 0.3s cubic-bezier(0.4, 0, 0.2, 1);
            border-radius: 34px;
            border: 1px solid var(--border);
        }

        .toggle-slider:before {
            position: absolute;
            content: "";
            height: 28px;
            width: 28px;
            left: 3px;
            bottom: 3px;
            background-color: var(--text-muted);
            transition: 0.3s cubic-bezier(0.4, 0, 0.2, 1);
            border-radius: 50%;
            box-shadow: 0 2px 6px rgba(0,0,0,0.4);
        }

        .toggle-switch input:checked + .toggle-slider {
            background-color: var(--active);
        }

        .toggle-switch input:checked + .toggle-slider:before {
            transform: translateX(32px);
            background-color: #ffffff;
        }

        /* Error Banner */
        .error {
            grid-column: 1 / -1;
            background: rgba(239, 68, 68, 0.1);
            border: 1px solid rgba(239, 68, 68, 0.3);
            color: #ef4444;
            padding: 16px;
            border-radius: 12px;
            font-size: 0.95rem;
            font-weight: 600;
        }

        /* Footer Info */
        footer {
            font-size: 0.8rem;
            color: var(--text-muted);
            display: flex;
            justify-content: center;
            align-items: center;
            gap: 8px;
            margin-top: 10px;
        }

        .badge {
            background: rgba(255, 255, 255, 0.05);
            padding: 2px 8px;
            border-radius: 6px;
            font-family: monospace;
            color: var(--text);
        }

        .action-btn:hover {
            background: rgba(37, 99, 235, 1) !important;
            box-shadow: 0 12px 30px rgba(37, 99, 235, 0.4), inset 0 1px 0 rgba(255, 255, 255, 0.3) !important;
            transform: translateY(-2px);
        }
        .action-btn:active {
            transform: translateY(0) scale(0.95);
        }
        .spinning {
            animation: spin 0.8s linear infinite;
        }
        @keyframes spin {
            from { transform: rotate(0deg); }
            to { transform: rotate(360deg); }
        }
    </style>
</head>
<body>
    <div class="container">
        <header>
            <h1>ESP32 Control Center</h1>
            <p class="subtitle">Dynamic Device Dashboard</p>
            <div style="margin-top: 16px; display: flex; justify-content: center; align-items: center; gap: 12px; font-size: 0.85rem;">
                <div style="display: flex; align-items: center; gap: 6px; color: var(--text-muted);">
                    <span>Device IP:</span>
                    <span class="badge" id="ipAddress">192.168.4.1</span>
                </div>
            </div>
        </header>

        <div id="dashboard" class="dashboard-grid">
            <div class="subtitle" style="grid-column: 1/-1;">Loading configurations...</div>
        </div>
    </div>

    <!-- Floating Action Button for Refreshing Status -->
    <button id="refreshBtn" class="action-btn" style="
        position: fixed;
        bottom: 24px;
        right: 24px;
        z-index: 1000;
        display: flex;
        align-items: center;
        gap: 8px;
        background: rgba(37, 99, 235, 0.9);
        border: 1px solid rgba(255, 255, 255, 0.1);
        box-shadow: 0 10px 25px rgba(0, 0, 0, 0.3), inset 0 1px 0 rgba(255, 255, 255, 0.2);
        backdrop-filter: blur(12px);
        color: #ffffff;
        padding: 12px 20px;
        border-radius: 50px;
        font-size: 0.85rem;
        font-weight: 600;
        cursor: pointer;
        transition: all 0.3s cubic-bezier(0.4, 0, 0.2, 1);
    ">
        <svg viewBox="0 0 24 24" style="width: 16px; height: 16px; fill: none; stroke: currentColor; stroke-width: 2.5; transition: transform 0.6s ease;" id="refreshIcon">
            <path d="M21.5 2v6h-6M21.34 15.57a10 10 0 1 1-.57-8.38l.73-.73"/>
        </svg>
        <span>GPIO Pins</span>
    </button>

    <script>
        // Config-driven Dashboard Engine
        class ConfigDrivenDashboard {
            constructor(containerId) {
                this.container = document.getElementById(containerId);
                this.devices = {}; // Map of id -> DOM elements & states
            }

            async init() {
                try {
                    const res = await fetch('/api/config');
                    if (!res.ok) throw new Error("Failed to read board config");
                    const configs = await res.json();
                    
                    this.container.innerHTML = ''; // Clear loading message
                    if (configs.length === 0) {
                        this.container.innerHTML = '<div class="error" style="background:transparent;border:none;color:var(--text-muted)">No peripherals registered. Add them in main.cpp!</div>';
                        return;
                    }
                    
                    configs.forEach(device => this.renderDevice(device));

                    // Bind Refresh button action
                    const refreshBtn = document.getElementById('refreshBtn');
                    const refreshIcon = document.getElementById('refreshIcon');
                    if (refreshBtn) {
                        refreshBtn.addEventListener('click', async () => {
                            if (refreshIcon.classList.contains('spinning')) return;
                            refreshIcon.classList.add('spinning');
                            refreshBtn.querySelector('span').textContent = 'Scanning...';
                            
                            try {
                                const statusRes = await fetch('/api/status');
                                if (statusRes.ok) {
                                    const states = await statusRes.json();
                                    states.forEach(status => {
                                        this.updateUI(status.id, status.state, status.value, status.connected);
                                    });
                                }
                            } catch (err) {
                                console.error("Manual refresh error:", err);
                            } finally {
                                setTimeout(() => {
                                    refreshIcon.classList.remove('spinning');
                                    refreshBtn.querySelector('span').textContent = 'GPIO Pins';
                                }, 600);
                            }
                        });
                    }
                } catch (err) {
                    console.error("Initialization error:", err);
                    this.container.innerHTML = `<div class="error">Failed to connect to dashboard server: ${err.message}</div>`;
                }
            }

            renderDevice(device) {
                const card = document.createElement('div');
                let typeClass = 'switch-card';
                if (device.type === 0) typeClass = 'led-card';
                else if (device.type === 3) typeClass = 'fan-card';
                else if (device.type === 4) typeClass = 'button-card';
                else if (device.type === 6) typeClass = 'sensor-card';
                
                card.className = `card peripheral-card ${typeClass}`;
                card.id = `card-${device.id}`;

                let bodyHtml = '';
                if (device.type === 0 || device.type === 3) {
                    const labelText = device.type === 3 ? 'Speed' : 'Brightness';
                    bodyHtml = `
                        <div class="power-control">
                            <button class="power-btn" id="btn-${device.id}">
                                <svg viewBox="0 0 24 24">
                                    <path d="M18.36 6.64a9 9 0 1 1-12.73 0M12 2v10"/>
                                </svg>
                            </button>
                        </div>
                        ${device.pwm ? `
                        <div class="slider-group">
                            <div class="slider-info">
                                <span class="label">${labelText}</span>
                                <span class="value" id="val-${device.id}">0%</span>
                            </div>
                            <input type="range" min="0" max="255" value="${device.value}" class="pwm-slider" id="slider-${device.id}">
                        </div>
                        ` : ''}
                    `;
                } else if (device.type === 4 || device.type === 6) {
                    const iconSvg = device.type === 4 ? `
                        <svg viewBox="0 0 24 24" style="width:48px;height:48px;fill:none;stroke:currentColor;stroke-width:2">
                            <circle cx="12" cy="12" r="9"/>
                            <circle cx="12" cy="12" r="5" fill="currentColor" style="opacity:0.3"/>
                        </svg>
                    ` : `
                        <svg viewBox="0 0 24 24" style="width:48px;height:48px;fill:none;stroke:currentColor;stroke-width:2">
                            <path d="M12 2v20M17 5H9.5a3.5 3.5 0 0 0 0 7h5a3.5 3.5 0 0 1 0 7H6"/>
                        </svg>
                    `;
                    bodyHtml = `
                        <div class="sensor-display" style="display:flex;flex-direction:column;align-items:center;justify-content:center;gap:12px;margin:auto;">
                            <div class="sensor-icon-wrapper" id="sensor-icon-${device.id}" style="transition: all 0.3s ease; color: var(--text-muted);">
                                ${iconSvg}
                            </div>
                            <span id="sensor-status-${device.id}" style="font-size: 1.1rem; font-weight: 700; color: var(--text-muted);">Idle</span>
                        </div>
                    `;
                } else {
                    bodyHtml = `
                        <label class="toggle-switch">
                            <input type="checkbox" id="toggle-${device.id}">
                            <span class="toggle-slider"></span>
                        </label>
                    `;
                }

                card.innerHTML = `
                    <div class="card-header">
                        <div style="text-align: left; display: flex; flex-direction: column; gap: 2px;">
                            <h3>${device.label}</h3>
                            <span class="gpio-status" style="font-size: 0.72rem; color: ${device.connected ? '#10b981' : '#f59e0b'}; font-weight: 600; letter-spacing: 0.3px;">
                                ${device.connected ? '●' : '▲'} GPIO ${device.pin} ${device.connected ? 'Connected' : 'Floating'}
                            </span>
                        </div>
                        <span class="status-badge" id="badge-${device.id}">Off</span>
                    </div>
                    <div class="card-body ${device.type === 1 || device.type === 2 || device.type === 5 ? 'switch-body' : ''}">
                        ${bodyHtml}
                    </div>
                `;
                this.container.appendChild(card);

                // Cache elements & states
                this.devices[device.id] = {
                    type: device.type,
                    pwm: device.pwm,
                    state: device.state,
                    value: device.value || 0,
                    pin: device.pin,
                    gpioStatus: card.querySelector('.gpio-status'),
                    btn: card.querySelector(`#btn-${device.id}`),
                    badge: card.querySelector(`#badge-${device.id}`),
                    slider: card.querySelector(`#slider-${device.id}`),
                    valDisplay: card.querySelector(`#val-${device.id}`),
                    toggleInput: card.querySelector(`#toggle-${device.id}`),
                    sensorIcon: card.querySelector(`#sensor-icon-${device.id}`),
                    sensorStatus: card.querySelector(`#sensor-status-${device.id}`)
                };

                const cached = this.devices[device.id];

                // Initial UI state setup
                this.updateUI(device.id, device.state, device.value, device.connected);

                // Bind Event Listeners
                if (device.type === 0 || device.type === 3) {
                    cached.btn.addEventListener('click', () => this.toggleLed(device.id));
                    if (device.pwm && cached.slider) {
                        let debounceTimer;
                        cached.slider.addEventListener('input', (e) => {
                            const val = parseInt(e.target.value);
                            cached.valDisplay.textContent = Math.round((val / 255) * 100) + '%';
                            const powerOn = val > 0;
                            this.setOptimisticState(device.id, powerOn);

                            clearTimeout(debounceTimer);
                            debounceTimer = setTimeout(() => this.setBrightness(device.id, val), 50);
                        });
                    }
                } else if (device.type === 4 || device.type === 6) {
                    // Read-only inputs (no controller listeners)
                } else {
                    cached.toggleInput.addEventListener('change', () => {
                        this.toggleSwitch(device.id, cached.toggleInput.checked);
                    });
                }
            }

            updateUI(id, state, value, connected) {
                const dev = this.devices[id];
                if (!dev) return;

                dev.state = state;
                dev.value = value;
                
                if (connected !== undefined && dev.gpioStatus) {
                    dev.gpioStatus.textContent = `${connected ? '●' : '▲'} GPIO ${dev.pin} ${connected ? 'Connected' : 'Floating'}`;
                    dev.gpioStatus.style.color = connected ? '#10b981' : '#f59e0b';
                }

                if (dev.type === 4 || dev.type === 6) {
                    if (state) {
                        dev.badge.textContent = dev.type === 4 ? 'Pressed' : 'Active';
                        dev.badge.classList.add('active');
                        if (dev.sensorIcon) {
                            dev.sensorIcon.style.color = 'var(--active)';
                            dev.sensorIcon.style.filter = 'drop-shadow(0 0 8px var(--active-glow))';
                        }
                        if (dev.sensorStatus) {
                            dev.sensorStatus.textContent = dev.type === 4 ? 'Pressed' : 'Triggered';
                            dev.sensorStatus.style.color = 'var(--text)';
                        }
                    } else {
                        dev.badge.textContent = 'Idle';
                        dev.badge.classList.remove('active');
                        if (dev.sensorIcon) {
                            dev.sensorIcon.style.color = 'var(--text-muted)';
                            dev.sensorIcon.style.filter = 'none';
                        }
                        if (dev.sensorStatus) {
                            dev.sensorStatus.textContent = 'Idle';
                            dev.sensorStatus.style.color = 'var(--text-muted)';
                        }
                    }
                } else {
                    if (state) {
                        dev.badge.textContent = 'On';
                        dev.badge.classList.add('active');
                    } else {
                        dev.badge.textContent = 'Off';
                        dev.badge.classList.remove('active');
                    }

                    if (dev.type === 0 || dev.type === 3) {
                        if (state) {
                            dev.btn.classList.add('active');
                        } else {
                            dev.btn.classList.remove('active');
                        }
                        if (dev.pwm && dev.slider) {
                            dev.slider.value = value;
                            dev.valDisplay.textContent = Math.round((value / 255) * 100) + '%';
                        }
                    } else {
                        dev.toggleInput.checked = state;
                    }
                }
            }

            setOptimisticState(id, state) {
                const dev = this.devices[id];
                if (!dev) return;
                
                if (dev.type === 4 || dev.type === 6) return;

                if (state) {
                    dev.badge.textContent = 'On';
                    dev.badge.classList.add('active');
                } else {
                    dev.badge.textContent = 'Off';
                    dev.badge.classList.remove('active');
                }

                if (dev.type === 0 || dev.type === 3) {
                    if (state) {
                        dev.btn.classList.add('active');
                    } else {
                        dev.btn.classList.remove('active');
                    }
                }
            }

            async toggleLed(id) {
                const dev = this.devices[id];
                if (!dev) return;
                const nextState = !dev.state;
                
                this.setOptimisticState(id, nextState);

                try {
                    const res = await fetch(`/api/control?id=${id}&state=${nextState ? 'on' : 'off'}`);
                    if (res.ok) {
                        const data = await res.json();
                        this.updateUI(id, data.state, data.value);
                    }
                } catch (err) {
                    console.error("Toggle error:", err);
                }
            }

            async setBrightness(id, val) {
                try {
                    const res = await fetch(`/api/control?id=${id}&value=${val}`);
                    if (res.ok) {
                        const data = await res.json();
                        this.updateUI(id, data.state, data.value);
                    }
                } catch (err) {
                    console.error("Brightness control error:", err);
                }
            }

            async toggleSwitch(id, checkState) {
                try {
                    const res = await fetch(`/api/control?id=${id}&state=${checkState ? 'on' : 'off'}`);
                    if (res.ok) {
                        const data = await res.json();
                        this.updateUI(id, data.state, 0);
                    }
                } catch (err) {
                    console.error("Switch control error:", err);
                }
            }
        }

        // Initialize dashboard
        const dashboard = new ConfigDrivenDashboard('dashboard');
        dashboard.init();

        // Update IP label
        document.getElementById('ipAddress').textContent = window.location.hostname || "192.168.4.1";
    </script>
</body>
</html>
)rawliteral";

#endif // INDEX_HTML_H
