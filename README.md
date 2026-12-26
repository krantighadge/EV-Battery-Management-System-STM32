# EV Battery Management System Using STM32

## ElevenSkills Internship Project

**Domain:** Embedded Systems
**Project:** Modular Electric Vehicle Battery Management System
**Microcontroller:** STM32C031C6
**Programming Language:** Embedded C (C11)
**Simulation:** Wokwi
**Development Environment:** GitHub Codespaces
**IoT Dashboard:** Blynk IoT

---

## 1. Project Overview

This project implements a modular Electric Vehicle Battery Management System (EV BMS) using Embedded C and an STM32C031C6 microcontroller.

The system demonstrates battery-cell voltage analysis, protection monitoring, LCD display management, fault detection, state-machine control, telemetry transmission, and analytics.

The project is developed and tested in an online simulation environment using Wokwi and GitHub Codespaces. A Python bridge transfers captured UART telemetry to the Blynk Cloud dashboard.

This is a simulation-based project and does not represent a physical battery pack or a hardware-tested automotive safety system.

## 2. Project Objectives

- Analyze multiple battery-cell voltages using a scalable architecture.
- Identify the weakest and strongest battery cells.
- Calculate cell imbalance and adaptive thresholds.
- Implement battery protection and relay-control logic.
- Display battery information and system status.
- Detect faults and manage operating states.
- Transmit telemetry to a Blynk dashboard.
- Generate battery risk indicators and maintenance recommendations.

## 3. Six Internship Tasks

### Task 1: Modular Battery Management Engine
- Configurable battery-cell architecture.
- Weakest and strongest cell identification.
- Cell imbalance calculation.
- State-of-charge and adaptive threshold analysis.

Report: `Core/Documentation/Task_Reports/Task_1_Modular_BMS_Engine.md`

### Task 2: Non-Blocking Protection Relay and Safety System
- Overvoltage and undervoltage monitoring.
- Overcurrent protection.
- Relay-control and recovery logic.

Report: `Core/Documentation/Task_Reports/Task_2_Protection_Safety.md`

### Task 3: Flicker-Free LCD Display Engine
- Battery, system, and telemetry display pages.
- Periodic display updates.
- Critical fault display support.

Report: `Core/Documentation/Task_Reports/Task_3_LCD_Display.md`

### Task 4: Fault State Machine with Structured Recovery
- NORMAL, DEGRADED, FAILSAFE, and SHUTDOWN states.
- Fault identification and source tracking.
- Structured transition logs.
- Recovery verification logic.

Report: `Core/Documentation/Task_Reports/Task_4_Fault_State_Machine.md`

### Task 5: Event-Driven Telemetry and Live Blynk Dashboard
- UART telemetry output.
- Python-based Blynk API bridge.
- Blynk virtual datastreams V0–V10.
- Operating-state transition event logging.

Report: `Core/Documentation/Task_Reports/Task_5_Blynk_Telemetry.md`

### Task 6: Enterprise Blynk Analytics and Decision Dashboard
- Battery risk score.
- Battery health indicator.
- Fault count and operating state.
- Historical sample tracking.
- Maintenance recommendations.

Report: `Core/Documentation/Task_Reports/Task_6_Enterprise_Analytics.md`

See `Core/Documentation/Task_Reports/` for all six task reports.

## 4. System Architecture

```mermaid
flowchart TD
    A[Battery Cell Voltage Simulation] --> B[STM32C031C6 Firmware]
    B --> C[Modular BMS Engine]
    C --> D[Protection and Relay Logic]
    D --> E[Fault State Machine]
    E --> F[LCD Display Engine]
    E --> G[Analytics Engine]
    G --> H[UART Telemetry]
    H --> I[Wokwi UART Capture Log]
    I --> J[Python Blynk Bridge]
    J --> K[Blynk Cloud Dashboard]
```

## 5. Project Workflow

```mermaid
flowchart TD
    A[Start Simulation] --> B[Read Simulated Cell Voltages]
    B --> C[Analyze Battery Cells]
    C --> D[Check Protection Conditions]
    D --> E[Update Fault State Machine]
    E --> F[Update LCD and Analytics]
    F --> G[Generate UART Telemetry]
    G --> H[Capture UART Output]
    H --> I[Python Bridge Uploads Values]
    I --> J[Display Values on Blynk]
    J --> B
```

## 6. Technology Stack

| Component | Technology |
|---|---|
| Microcontroller | STM32C031C6 |
| Firmware | Embedded C |
| Compiler | ARM GCC |
| Simulation | Wokwi |
| IDE | GitHub Codespaces |
| Display | LCD simulation |
| Telemetry | UART |
| Cloud Dashboard | Blynk IoT |
| Bridge | Python |
| Version Control | Git and GitHub |

## 7. Repository Structure

```text
EV-Battery-Management-System-STM32/
├── Core/
│   ├── Documentation/
│   │   ├── project_report.md
│   │   └── Task_Reports/
│   │       ├── Task_1_Modular_BMS_Engine.md
│   │       ├── Task_2_Protection_Safety.md
│   │       ├── Task_3_LCD_Display.md
│   │       ├── Task_4_Fault_State_Machine.md
│   │       ├── Task_5_Blynk_Telemetry.md
│   │       └── Task_6_Enterprise_Analytics.md
│   ├── bms_core.c
│   ├── bms_core.h
│   ├── protection.c
│   ├── lcd_engine.c
│   ├── fault_state_machine.c
│   ├── bms_analytics.c
│   └── main_integrated.c
├── blynk_bridge.py
├── diagram.json
├── wokwi.toml
├── README.md
└── [Other firmware and configuration files]
```

## 8. Running the Project

### Requirements

- GitHub Codespaces or a compatible Linux environment.
- ARM GNU Toolchain.
- Wokwi CLI.
- Python 3.
- Python `requests` package.
- A configured Blynk template and device.

### Build Firmware

Compile the firmware using the project's STM32 build configuration and linker script.

Generate the Intel HEX file from the ELF file:

```bash
arm-none-eabi-objcopy -O ihex bms_firmware_integrated.elf bms_firmware_integrated.hex
```

### Validate Wokwi Configuration

```bash
wokwi-cli lint
```

### Run Wokwi Simulation

```bash
wokwi-cli . 2>&1 | tee wokwi_capture.log
```

### Configure Blynk Bridge

Set the `BLYNK_AUTH_TOKEN` environment secret in GitHub Codespaces. Do not place the authentication token in source code or commit it to GitHub.

Install the Python dependency if necessary:

```bash
pip install requests
```

Run the bridge in a separate terminal after generating the UART capture log:

```bash
python3 blynk_bridge.py
```

The bridge reads captured telemetry and sends supported values to Blynk using its HTTP API.

## 9. Example Simulation Results

The normal-operation simulation has produced the following example values:

| Parameter | Example Result |
|---|---:|
| BMS Analysis | PASS |
| Weakest Cell | Cell 2 |
| Weakest Cell Voltage | 3.740 V |
| Strongest Cell | Cell 1 |
| Strongest Cell Voltage | 3.760 V |
| Cell Imbalance | 20 mV |
| Adaptive Threshold | 40 mV |
| State of Charge | 65% |
| Fault State | NORMAL |
| Risk Score | 25/100 |
| Battery Health Indicator | 75% |

The battery health indicator is a prototype analytics value, not a measured battery state of health (SOH).

Results depend on the simulation inputs and firmware configuration.

## 10. Blynk Dashboard

The project uses the following virtual datastreams:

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

Dashboard screenshots should be included with the final internship submission.

## 11. Testing and Verification

The project has been checked through Wokwi simulation and firmware build validation.

Examples of observed behavior include:

- Successful battery-cell analysis.
- Weakest and strongest cell identification.
- Cell imbalance and adaptive threshold calculation.
- Normal operating-state output.
- Analytics and UART telemetry generation.
- Blynk dashboard value updates.
- Fault-state transition logging during earlier fault-injection testing.

Refer to the individual task reports for implementation details, test observations, and requirements that need additional verification.

Simulation results do not replace physical hardware testing or automotive safety certification.

## 12. Project Links

**GitHub Repository:**
https://github.com/krantighadge/EV-Battery-Management-System-STM32

**Wokwi Project:**
https://wokwi.com/projects/482016540034260993

## 13. Documentation

- Complete project report: `Core/Documentation/project_report.md`
- Individual task reports: `Core/Documentation/Task_Reports/`
- System architecture and workflow diagrams: included in this README.

## 14. Future Improvements

- Physical battery sensor integration.
- Hardware-based relay and protection testing.
- CAN communication.
- More comprehensive sensor anomaly detection.
- Persistent historical data storage.
- Offline telemetry queue and reconnection handling.
- Extended Blynk analytics and graph verification.
- MATLAB/Simulink and Proteus validation.

## 15. Internship Acknowledgement

This project was developed as part of the ElevenSkills Embedded Systems internship.

**Developer:** Kranti Ghadge
**Project:** EV Battery Management System Using STM32
**Repository:** krantighadge/EV-Battery-Management-System-STM32
