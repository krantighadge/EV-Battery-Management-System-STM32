# ELEVEN SKILLS – INTERNSHIP PROJECT REPORT

## Task 3: Flicker-Free LCD Display Engine

**Project:** Modular EV Battery Management System Using Embedded C  
**Microcontroller:** STM32C031C6  
**Programming Language:** Embedded C (C11)  
**Development Environment:** GitHub Codespaces  
**Simulation Platform:** Wokwi

## 1. Objective

The objective is to develop a modular LCD display engine that presents important battery and system information in an organized manner.

The design uses timed page rotation and critical-fault display handling.

## 2. Display Design

The project uses a 2-row by 16-column LCD display layout.

The display engine is organized into separate source and header files:

- `Core/lcd_engine.c`
- `Core/lcd_engine.h`

The LCD engine is integrated with `Core/main_integrated.c`.

## 3. Display Pages

The display design supports the following information pages:

| Page | Information |
|---|---|
| Battery | Battery voltage and cell information |
| System | BMS operating state and protection status |
| Telemetry | Battery monitoring values |
| Fault | Fault and warning information |

The normal display page interval is configured to 3000 ms.

## 4. Critical Fault Display

The implementation includes a critical-fault display interface:

`LCD_SetCriticalFault`

This interface allows critical fault information to take priority over normal page information until the fault is explicitly cleared through the display-control logic.

## 5. Non-Blocking Display Operation

The display engine uses a timed page-update approach rather than requiring a long blocking delay for normal page rotation.

This allows the main firmware to continue executing other BMS functions.

## 6. Simulation Results

The LCD engine was integrated with the STM32C031C6 firmware and tested in the Wokwi simulation environment.

The integrated firmware repeatedly reported:

`Protection and LCD: UPDATED`

The normal-operation simulation also reported:

| Parameter | Observed result |
|---|---|
| BMS Analysis | PASS |
| Fault State | NORMAL |
| State of Charge | 65% |
| Weakest Cell Voltage | 3.740 V |
| Strongest Cell Voltage | 3.760 V |

## 7. Results

The implementation demonstrates:

1. A modular LCD engine.
2. Multiple information pages.
3. Timed page rotation.
4. Critical-fault display handling.
5. Integration with the protection and BMS firmware.

## 8. Limitations and Future Improvements

- Physical LCD hardware has not been tested.
- Actual flicker-free behavior requires verification on a physical display.
- The LCD source should be reviewed to confirm that only changed character positions are updated and unnecessary full-screen clearing is avoided.
- Display refresh timing can be evaluated under different operating conditions.

## 9. Conclusion

The LCD display engine provides an organized interface for presenting battery, system, telemetry, and fault information.

Its modular design and timed page rotation allow display functions to be integrated with the main BMS firmware while supporting critical-fault presentation.
