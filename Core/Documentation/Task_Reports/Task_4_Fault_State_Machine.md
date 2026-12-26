# ELEVEN SKILLS – INTERNSHIP PROJECT REPORT

## Task 4: Fault State Machine with Structured Recovery

**Project:** Modular EV Battery Management System Using Embedded C  
**Internship Organization:** ElevenSkills  
**Microcontroller:** STM32C031C6  
**Programming Language:** Embedded C (C11)  
**Development Environment:** GitHub Codespaces  
**Simulation Platform:** Wokwi

## 1. Objective

The objective is to implement a deterministic Fault State Machine that identifies abnormal battery-system conditions, manages operating states, records fault transitions, and verifies recovery.

## 2. Operating States

The state machine supports four operating states:

| State | Description |
|---|---|
| NORMAL | Normal system operation |
| DEGRADED | Operation with an abnormal condition |
| FAILSAFE | Protective state for serious faults |
| SHUTDOWN | System shutdown for critical conditions |

The states are defined using enumerated values.

## 3. Fault Identification

The implementation supports fault categories associated with:

- Battery cell conditions.
- Relay feedback mismatch.
- Communication failure.
- Frozen ADC readings.
- Critical system faults.

The fault information includes an identifier and source category.

## 4. Fault Monitoring Configuration

The current implementation uses these configured values:

| Parameter | Configuration |
|---|---:|
| Fault log capacity | 32 entries |
| ADC freeze limit | 10 |
| Relay mismatch limit | 3 |
| Recovery verification checks | 5 |

These settings are defined in the Fault State Machine module.

## 5. Structured Transition Logging

Each recorded transition can contain:

- Timestamp in milliseconds.
- Previous operating state.
- New operating state.
- Fault identifier.
- Fault source.

The log uses a fixed-size circular buffer to retain recent transition information without dynamic memory allocation.

An example UART log format is:

`FSM_LOG: TIME=<time> PREV=<state> NEW=<state> FAULT_ID=<id> SOURCE=<source>`

## 6. Recovery Mechanism

The state machine uses recovery verification checks before allowing recovery from protective states.

The configured recovery verification count is five.

This approach helps prevent immediate recovery based on a single acceptable sensor reading.

## 7. Firmware Integration

The main firmware integrates the state machine with battery analysis and enterprise analytics.

The UART logging function sends new transition records so that the Python bridge can process them for external monitoring.

## 8. Simulation Results

The integrated STM32 firmware was executed using Wokwi.

The clean normal-operation simulation reported:

| Parameter | Observed result |
|---|---|
| BMS Analysis | PASS |
| Fault State | NORMAL |
| Fault Count | 0 |
| Recorded Fault Events | 0 |
| Analytics Severity | NORMAL |

Earlier fault-injection testing also produced a FAILSAFE transition log. This demonstrates a fault-state transition, but does not by itself verify every fault category or recovery sequence.

## 9. Results

The implementation demonstrates:

1. Four operating states.
2. Enumerated fault and state definitions.
3. Multiple fault-source categories.
4. ADC freeze and relay mismatch monitoring configuration.
5. Fixed-size timestamped transition logging.
6. Recovery verification logic.
7. UART integration with the telemetry system.

## 10. Limitations and Future Improvements

- Repeated fault-injection testing is required for all fault categories.
- Every recovery path should be tested with recorded evidence.
- Hardware relay and sensor behavior has not been verified on physical hardware.
- Long-duration testing is required to validate fault handling under continuous abnormal conditions.

## 11. Conclusion

The Fault State Machine provides structured fault identification, operating-state management, transition logging, and recovery verification for the integrated EV Battery Management System.

It improves the organization of fault-handling logic and provides information that can be used by the BMS analytics and telemetry modules.
