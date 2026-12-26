# ELEVEN SKILLS – INTERNSHIP PROJECT REPORT

## Task 6: Enterprise Blynk Analytics and Decision Dashboard

**Project:** Modular EV Battery Management System Using Embedded C
**Internship Organization:** ElevenSkills
**Microcontroller:** STM32C031C6
**Programming Language:** Embedded C (C11) and Python
**Development Environment:** GitHub Codespaces
**Simulation Platform:** Wokwi
**Cloud Platform:** Blynk IoT

## 1. Objective

The objective is to develop an analytics and decision-support system for the EV Battery Management System.

The system analyzes battery parameters and fault information to calculate a battery risk score, provide a health indicator, classify severity, and generate maintenance recommendations.

## 2. System Architecture

The analytics module is integrated with the BMS firmware and Fault State Machine.

The processing flow is:

1. Read battery-cell voltage information.
2. Analyze cell imbalance and voltage trends.
3. Receive fault information from the Fault State Machine.
4. Calculate the battery risk score.
5. Determine analytics severity.
6. Generate a maintenance recommendation.
7. Send analytics information through UART.
8. Transfer captured telemetry to Blynk using the Python bridge.

## 3. Main Project Files

- `Core/bms_analytics.c` – Implements analytics calculations and history handling.
- `Core/bms_analytics.h` – Defines analytics structures and interfaces.
- `Core/fault_state_machine.c` – Provides fault-state information.
- `Core/main_integrated.c` – Integrates analytics with the main firmware.
- `blynk_bridge.py` – Transfers captured telemetry to Blynk.

## 4. Analytics Configuration

The analytics module uses fixed-size storage for predictable memory usage.

| Parameter | Configuration |
|---|---:|
| Analytics history capacity | 32 samples |
| Sample interval | 1000 ms |
| FAILSAFE risk threshold | 75 |
| SHUTDOWN risk threshold | 100 |

The risk analysis considers factors such as cell imbalance, voltage trends, State of Charge, and Fault State Machine information.

## 5. Battery Risk Score

The analytics module calculates a composite risk score from 0 to 100.

The score provides an indication of the simulated battery system's risk condition.

Configured severity thresholds include:

- FAILSAFE: 75
- SHUTDOWN: 100

The score is used with fault-state information to support monitoring and decision-making.

## 6. Battery Health Indicator

The analytics module provides a battery health indicator as a percentage.

This is a prototype analytics indicator. It is not a laboratory-measured battery State of Health (SOH).

## 7. Fault History and Recommendations

The analytics module uses fault information from the Fault State Machine and generates maintenance recommendations.

Example recommendations include:

- Battery operating normally.
- Inspect ADC sensor and wiring.

These recommendations provide guidance about conditions that may require inspection.

## 8. Blynk Dashboard Integration

Analytics information is transmitted through virtual pins V0–V10.

| Virtual Pin | Dashboard Information |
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

The dashboard provides a centralized view of the simulated BMS operating condition.

## 9. Simulation Results

The integrated firmware was executed using Wokwi.

The normal-operation analytics output was:

| Analytics Parameter | Observed Result |
|---|---:|
| Battery Risk Score | 25 / 100 |
| Battery Health Indicator | 75% |
| Analytics Severity | NORMAL |
| Fault Count | 0 |
| Historical Samples | Up to 32 |
| Recorded Fault Events | 0 |
| Weakest Cell Voltage | 3.740 V |
| Strongest Cell Voltage | 3.760 V |
| Cell Imbalance | 20 mV |
| State of Charge | 65% |
| Operating State | NORMAL |
| Recommendation | Battery operating normally |

The telemetry values were successfully transferred to the configured Blynk dashboard.

## 10. Results

The implementation demonstrates:

1. Modular analytics using Embedded C.
2. Fixed-capacity historical sample storage.
3. Composite battery risk calculation.
4. Analytics severity classification.
5. Integration with Fault State Machine information.
6. Maintenance recommendation generation.
7. UART telemetry integration.
8. Cloud dashboard visualization through Blynk.

## 11. Limitations and Future Improvements

- The health indicator is a prototype value, not a measured battery SOH.
- Real battery ageing and long-term degradation have not been measured.
- Persistent historical analysis requires storage beyond the current runtime buffer.
- Additional fault scenarios and long-duration tests are needed to validate analytics behavior.
- Advanced graphical trend analysis and executive reporting can be expanded.

## 12. Conclusion

The Enterprise Blynk Analytics and Decision Dashboard was integrated with the modular EV Battery Management System.

The analytics module calculates a battery risk score, provides a health indicator, tracks historical samples, processes fault information, and generates maintenance recommendations.

The Blynk dashboard displays analytics and telemetry values, providing a centralized monitoring interface for the simulated EV battery system.
