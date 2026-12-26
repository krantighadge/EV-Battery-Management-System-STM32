# ELEVEN SKILLS – INTERNSHIP PROJECT REPORT

## Task 1: Modular Battery Management Engine Design

**Project:** Modular EV Battery Management System Using Embedded C  
**Microcontroller:** STM32C031C6  
**Programming Language:** Embedded C (C11)  
**Development Environment:** GitHub Codespaces  
**Simulation Platform:** Wokwi

## 1. Objective

The objective is to develop a scalable and reusable Battery Management System engine that analyzes an array of battery cells and identifies important battery conditions.

## 2. System Design

The BMS engine uses a modular architecture. The number of cells is controlled using a compile-time constant:

`#define BMS_NUM_CELLS 16`

This makes the cell-analysis logic reusable for different battery pack sizes by changing the configuration.

## 3. Main Features

- Supports up to 16 configured battery cells.
- Identifies the weakest and strongest cells.
- Calculates the voltage imbalance.
- Monitors voltage trends.
- Calculates an adaptive imbalance threshold using operating parameters.
- Provides a reusable battery-analysis interface.
- Uses fixed-size data structures.

## 4. Cell Analysis

The analysis module examines cell voltage values and determines the minimum and maximum cell voltages.

The voltage imbalance is calculated as:

`Imbalance = Maximum Cell Voltage - Minimum Cell Voltage`

The adaptive threshold considers configured battery operating parameters, including State of Charge and discharge rate.

## 5. Scalability and Memory Considerations

The voltage array uses floating-point values. Assuming a 4-byte float:

| Cell count | Voltage array memory |
|---|---:|
| 4 cells | 16 bytes |
| 16 cells | 64 bytes |

The voltage-analysis process has O(N) time complexity because the cell array is traversed to identify minimum and maximum values.

These figures represent the voltage array only; additional structures, stack usage, and firmware overhead require separate measurement.

## 6. Simulation Results

The integrated firmware was tested using Wokwi.

| Parameter | Observed result |
|---|---:|
| BMS Analysis | PASS |
| Weakest Cell | Cell 2 |
| Weakest Cell Voltage | 3.740 V |
| Strongest Cell | Cell 1 |
| Strongest Cell Voltage | 3.760 V |
| Voltage Imbalance | 20 mV |
| Adaptive Threshold | 40 mV |
| State of Charge | 65% |

## 7. Results

The implementation demonstrates modular cell analysis, weakest and strongest cell identification, voltage imbalance calculation, adaptive threshold calculation, and scalable fixed-size cell storage.

## 8. Limitations and Future Improvements

- Execution-time measurements for different cell counts should be collected on the target platform.
- Total RAM and flash usage should be measured from the compiled firmware.
- Additional cell configurations and operating conditions can be tested.

## 9. Conclusion

The modular BMS engine provides a reusable foundation for battery-cell monitoring. Its compile-time cell configuration, voltage analysis, and adaptive threshold logic support scalable battery-pack monitoring within the integrated EV BMS project.
