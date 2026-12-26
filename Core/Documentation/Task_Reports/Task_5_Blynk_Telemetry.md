# ELEVEN SKILLS – INTERNSHIP PROJECT REPORT

## Task 5: Event-Driven Telemetry and Live Blynk Dashboard

**Project:** Modular EV Battery Management System Using Embedded C
**Internship Organization:** ElevenSkills
**Microcontroller:** STM32C031C6
**Programming Language:** Embedded C (C11) and Python
**Development Environment:** GitHub Codespaces
**Simulation Platform:** Wokwi
**Cloud Platform:** Blynk IoT

## 1. Objective

The objective is to transfer BMS telemetry from the STM32 firmware simulation to a cloud dashboard and provide visibility into battery parameters and operating conditions.

## 2. System Architecture

The implemented communication flow is:

1. STM32 firmware generates BMS telemetry.
2. Wokwi simulation output is captured through UART output.
3. The output is stored in `wokwi_capture.log`.
4. The Python bridge reads the captured telemetry.
5. The bridge sends values to Blynk Cloud using its HTTP API.
6. The Blynk dashboard displays the received values.

## 3. Main Project Files

- `Core/main_integrated.c` – Generates telemetry and state-transition information.
- `blynk_bridge.py` – Processes captured output and communicates with Blynk.
- `wokwi_capture.log` – Stores simulation output.
- `blynk_processed_events.txt` – Tracks processed transition events.

## 4. Telemetry Parameters

The firmware sends telemetry using Blynk virtual pins V0–V10.

| Virtual Pin | Parameter |
|---|---|
| V0 | Battery Risk Score |
| V1 | Battery Health Indicator |
| V2 | Analytics Severity |
| V3 | Fault Count |
| V4 | Uptime |
| V5 | Weakest Cell Voltage |
| V6 | Strongest Cell Voltage |
| V7 | Cell Imbalance |
| V8 | State of Charge |
| V9 | Operating State |
| V10 | Maintenance Recommendation |

## 5. Event-Driven Telemetry

The firmware produces structured fault-state transition messages containing timestamp, previous state, new state, fault identifier, and fault source.

The Python bridge monitors these records and supports event submission to Blynk using the configured event code:

`bms_state_transition`

The processed-event tracking file helps prevent duplicate submissions of previously processed transition records.

## 6. Python Blynk Bridge

The Python bridge reads captured telemetry and updates the Blynk dashboard.

The value-update endpoint is:

`https://blynk.cloud/external/api/update`

The Blynk authentication token is supplied through the Codespaces environment secret `BLYNK_AUTH_TOKEN` rather than being written directly into the source code.

## 7. Dashboard Configuration

The Blynk dashboard contains eleven configured virtual-pin datastreams, V0–V10.

It presents battery risk, health indicator, severity, fault count, uptime, cell voltages, imbalance, State of Charge, operating state, and maintenance recommendation.

The dashboard values were tested and confirmed to display the simulation telemetry.

## 8. Simulation Results

The normal-operation simulation produced the following values:

| Parameter | Observed result |
|---|---:|
| Risk Score | 25 |
| Battery Health Indicator | 75% |
| Analytics Severity | NORMAL |
| Fault Count | 0 |
| Weakest Cell Voltage | 3.740 V |
| Strongest Cell Voltage | 3.760 V |
| Cell Imbalance | 20 mV |
| State of Charge | 65% |
| Operating State | NORMAL |
| Recommendation | Battery operating normally |

## 9. Results

The implementation demonstrates:

1. UART telemetry generation.
2. Simulation-output capture.
3. Python-based telemetry processing.
4. Blynk Cloud HTTP API updates.
5. Dashboard visualization using V0–V10.
6. Structured state-transition event processing.
7. Use of an environment secret for authentication.

## 10. Limitations and Future Improvements

The current implementation uses a Wokwi UART capture log and Python bridge. It does not establish a direct Wi-Fi connection from the STM32 microcontroller to Blynk.

The following assignment requirements need additional implementation and testing:

- Fixed-size offline telemetry queue and ordered replay after reconnection.
- Wi-Fi RSSI monitoring.
- Non-blocking Wi-Fi reconnection.
- Demonstration of live versus queued telemetry during network outages.

These features are not verified by the current simulation-to-cloud bridge.

## 11. Conclusion

The telemetry and Blynk dashboard integration provides cloud-based monitoring of the simulated EV Battery Management System.

The STM32 firmware generates telemetry and structured transition records. The Python bridge processes captured simulation output and updates the Blynk dashboard.

The implementation establishes a foundation for future development of direct device connectivity and reliable offline telemetry handling.
