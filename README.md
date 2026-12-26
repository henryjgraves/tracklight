# Solar Tracker with Remote Telemetry & Control
## Project Requirements & Goals Outline

**Working title:** Light-Tracking Actuator with MQTT Telemetry and Admin Dashboard

---

## 1. Project Vision

Build a complete, physically grounded distributed system: a Tiva C microcontroller drives a servo that tracks the brightest light source, streams diagnostics over MQTT (via an ESP32 co-processor) to a self-hosted backend, and exposes an authenticated admin dashboard with telemetry viewing **and** remote command capability (servo control, board shutdown).

**Why this project:** The goal is not the light tracker itself — that's a classic exercise. The differentiator is the *full stack*: real-time embedded firmware → network co-processor → message broker → backend with auth → bidirectional control. It demonstrates system-level thinking, which is the core competency to showcase when pivoting from CS into embedded systems.

---

## 2. Goals & Learning Outcomes

### Primary goals
1. **Embedded fundamentals:** ADC sampling, servo PWM control (50 Hz, 1–2 ms pulse, 0–180°), timer/interrupt-driven firmware on the Tiva C (TM4C123).
2. **Embedded-to-network boundary:** Design and document a UART protocol between the Tiva and an ESP32 co-processor.
3. **IoT messaging:** Implement MQTT publish/subscribe end-to-end with a locally hosted broker (Mosquitto).
4. **Backend engineering:** Stand up a real backend that ingests telemetry, persists it, and serves a dashboard.
5. **Security & bidirectional control:** Authentication (JWT), role-based access, and a safe remote-command path (broker → ESP32 → Tiva) including remote power-off.

### Secondary goals
- Treat it like a product: versioned repo, documented interfaces, changelog, README with photos/wiring diagrams.
- Each phase independently shippable and demoable (avoid the "one more feature" trap).

### Explicitly out of scope (for v1)
- Internet-facing deployment (local network only initially; public exposure is a later phase with hardened security).
- Precision sun-tracking for actual solar panels (this is a demonstrator, not a power system).
- OTA firmware updates.

---

## 3. System Architecture

```
[LDR array] → [Tiva C: ADC → bearing calc → servo PWM]
                    ↕ UART (JSON lines, 115200 baud)
              [ESP32: Wi-Fi + MQTT client]
                    ↕ MQTT (local Mosquitto broker)
        ┌────────────┴────────────┐
[Backend: ingest → SQLite/Postgres → REST/WebSocket API]
                    ↕
        [Admin dashboard: login, live telemetry, controls]
```

**Division of responsibility:**
- **Tiva C:** all real-time work — ADC sampling of the LDR array, bearing computation, servo PWM, command execution, safety watchdog.
- **ESP32:** Wi-Fi, MQTT publish (telemetry) and subscribe (commands), serial bridge to the Tiva.
- **Backend:** ingestion, storage, API, auth.
- **Dashboard:** visualization + command UI.

**Key documented interface:** the UART protocol between Tiva and ESP32. Planned framing — one JSON object per line, e.g.:

```json
{"type":"telemetry","light":[12,45,67,34],"servo":90}
{"type":"cmd","action":"set_servo","angle":120}
{"type":"cmd","action":"shutdown"}
{"type":"ack","status":"ok"}
```

---

## 4. Functional Requirements

### 4.1 Sensing & Actuation (on-board, Phase 1)
- **FR-1:** Read 3–4 LDR sensors via the Tiva's ADC at a fixed sample rate (target: ≥ 10 Hz, TBD).
- **FR-2:** Compute a light bearing estimate using a weighted average of sensor readings; display/log raw values for calibration.
- **FR-3:** Map bearing to a servo position and drive the servo via PWM (50 Hz, 0–180° range), with configurable rate limiting for smooth motion.
- **FR-4:** Support a calibration mode (known light position → recorded sensor values) to validate the bearing algorithm.

### 4.2 Connectivity (Phase 2)
- **FR-5:** ESP32 joins the local Wi-Fi network and maintains a persistent MQTT connection with automatic reconnect.
- **FR-6:** ESP32 publishes telemetry (sensor readings, servo angle, uptime/firmware version) to a topic at a configurable interval (e.g., 1 Hz).
- **FR-7:** ESP32 subscribes to a command topic and forwards valid commands to the Tiva over UART.
- **FR-8:** UART protocol has defined message types, direction, framing, and basic error handling (checksum or at minimum newline framing + malformed-line rejection).

### 4.3 Backend & Storage (Phase 3)
- **FR-9:** Backend subscribes to telemetry topics and stores readings with timestamps in SQLite or Postgres.
- **FR-10:** REST API (or WebSocket stream) exposes: latest status, historical time-series, device health.
- **FR-11:** Dashboard shows live sensor values, servo angle, and connection state; plots historical data.

### 4.4 Auth & Remote Control (Phase 4)
- **FR-12:** Login portal with JWT-based sessions; only authenticated admins can access the dashboard.
- **FR-13:** Authenticated admin can publish commands: set servo angle (manual override mode), resume autonomous tracking, and remote shutdown/power-off.
- **FR-14:** Board acknowledges each command; dashboard displays command history and delivery status.
- **FR-15:** Manual override and autonomous mode are mutually exclusive and the active mode is reported in telemetry.

---

## 5. Non-Functional Requirements

- **NFR-1 Safety:** remote shutdown must actuate even if the network stack is wedged — the Tiva treats loss of heartbeat/keepalive by entering a safe state (e.g., park servo, or continue autonomous mode per config).
- **NFR-2 Robustness:** firmware survives Wi-Fi/broker outages gracefully (buffer-or-drop policy defined and documented; no crashes, watchdog reset on hang).
- **NFR-3 Performance:** end-to-end latency for command → servo motion target: < 500 ms on LAN; telemetry rate ≥ 1 Hz sustained.
- **NFR-4 Security (local network baseline):** MQTT credentials, TLS if broker supports it, hashed passwords, tokens with expiry, no secrets committed to the repo.
- **NFR-5 Documentation:** UART protocol spec, MQTT topic schema, wiring diagram, and build instructions in the repo.
- **NFR-6 Observability:** firmware version string, uptime, and error counters included in telemetry.

---

## 6. Milestones (Phased)

| Phase | Deliverable | Exit criteria |
|---|---|---|
| **1 — Bare-metal tracker** | Tiva reads LDRs, computes bearing, drives servo | Servo tracks a moving flashlight smoothly on a bench test; raw values logged over debug UART |
| **2 — Network link** | ESP32 bridged over UART; telemetry on Mosquitto | `mosquitto_sub` shows clean telemetry lines; a published command moves the servo end-to-end |
| **3 — Backend + dashboard** | Ingest → DB → API → dashboard | Live dashboard shows streaming data; historical chart renders from stored rows |
| **4 — Auth + remote control** | JWT login, manual override, remote shutdown | Logged-out access rejected; admin can override servo and shut the board down remotely with ack |

**Stretch goals (post-v1):** TSL2561/I²C precision sensor upgrade, deploy backend publicly behind TLS + hardened broker ACLs, watchdog/recovery dashboard alerts, multi-device support.

---

## 7. Hardware & Software Bill of Materials

**Hardware**
- Tiva C LaunchPad (TM4C123)
- ESP32 dev board (~$5–8)
- 3–4× LDR photoresistors + matched resistors (voltage-divider ADC inputs)
- 1× standard hobby servo (0–180°)
- Breadboard, jumper wires, bench USB power supply

**Software**
- Firmware: C on Tiva (bare-metal interrupt-driven or FreeRTOS — see open decisions); Arduino/ESP-IDF on ESP32
- Broker: Mosquitto (local machine or Pi)
- Backend: Python + FastAPI *or* Node.js + WebSocket (see open decisions)
- Database: SQLite (start) → Postgres (if scale demands)
- Tooling: TivaWare/driverlib, debugger/UART terminal, Git

---

## 8. Open Decisions

1. **Firmware model on the Tiva:** bare-metal with interrupts (simpler, fully understandable) vs. FreeRTOS (more portfolio-relevant RTOS experience, more complexity).
2. **Sensor layout:** 4 LDRs in a cross (full 360°-ish discrimination on two axes) vs. an arc (single axis, simpler math).
3. **Backend stack:** Python/FastAPI (fast to build, great async) vs. Node.js (single language across backend/dashboard).
4. **Payload format:** JSON lines (human-readable, easy debugging) vs. compact binary framing (efficiency, more impressive protocol design).

---

## 9. Definition of Done / Demo Scenario

A single recorded demo where: a flashlight moves around the LDR array → the servo follows → the dashboard (logged in via JWT) shows live telemetry → the admin overrides the servo manually → switches back to autonomous mode → issues a remote shutdown, all captured on video with the repo linked. Plus: documented UART/MQTT specs, wiring diagram, and a README telling the phased story
