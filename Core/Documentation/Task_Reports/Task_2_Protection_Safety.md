# ELEVEN SKILLS – INTERNSHIP PROJECT REPORT

## Task 2: Non-Blocking Protection Relay and Safety System

**Project:** Modular EV Battery Management System Using Embedded C  
**Microcontroller:** STM32C031C6  
**Programming Language:** Embedded C (C11)  
**Development Environment:** GitHub Codespaces  
**Simulation Platform:** Wokwi

## 1. Objective

The objective is to implement a protection system that monitors battery operating conditions and controls relay operation when unsafe conditions are detected.

## 2. Protection Parameters

The current firmware uses the following configured protection limits:

| Parameter | Configured value |
|---|---:|
| Overvoltage limit | 4.20 V |
| Undervoltage limit | 2.80 V |
| Overcurrent limit | 10.0 A |
| Recovery delay | 5000 ms |

## 3. System Design

The protection logic is integrated with the BMS firmware and Fault State Machine.

Main project files:

- `Core/protection.c`
- `Core/protection.h`
- `Core/fault_state_machine.c`
- `Core/main_integrated.c`

The system evaluates battery conditions and updates protection and relay status.

## 4. Relay Protection

The relay control logic supports:

- Relay ON operation during acceptable conditions.
- Relay OFF operation when protection is required.
- Recovery waiting before restoring normal operation.
- Protection status integration with the BMS.

## 5. Fault Handling

The system is integrated with fault-state monitoring for abnormal operating conditions.

The Fault State Machine supports battery, relay, communication, ADC, and critical fault categories.

## 6. Simulation Results

The protection system was integrated into the STM32C031C6 firmware and executed using Wokwi.

The normal-operation simulation displayed:

| Parameter | Observed result |
|---|---|
| BMS Analysis | PASS |
| Fault State | NORMAL |
| Protection and LCD | UPDATED |
| Weakest Cell Voltage | 3.740 V |
| Strongest Cell Voltage | 3.760 V |
| State of Charge | 65% |

## 7. Results

The implementation demonstrates configurable voltage and current protection limits, relay control integration, recovery timing configuration, and connection to the Fault State Machine.

## 8. Limitations and Future Improvements

- Physical relay operation has not been tested on hardware.
- Anti-chatter hysteresis and debounce behavior require further verification.
- Frozen sensor readings and unrealistic voltage jumps need additional test cases.
- Statistical filtering and continuous fault-injection testing require further validation.

## 9. Conclusion

The protection system provides a safety-control foundation for the integrated EV Battery Management System. It monitors configured operating limits and connects protection decisions with relay control and fault-state handling.
