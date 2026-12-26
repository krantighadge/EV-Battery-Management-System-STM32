# EV Battery Management System – Bug Log

## ElevenSkills Embedded Systems Internship

**Project:** EV Battery Management System Using STM32  
**Controller:** STM32C031C6  
**Development Environment:** GitHub Codespaces  
**Simulation:** Wokwi  
**Dashboard:** Blynk IoT

This document records significant development issues, their causes, resolutions, and remaining limitations observed during project development.

---

## 1. Startup Assembly File Was Empty

**Issue:** The STM32 startup assembly file contained no usable startup code.

**Impact:** The firmware could not be linked and initialized correctly.

**Resolution:** Added the STM32C0 GCC startup assembly template to `Core/startup_stm32c031xx.s`.

**Status:** Resolved.

---

## 2. Firmware Flash Size Overflow

**Issue:** An early firmware build exceeded the available flash memory.

**Impact:** The linker reported a memory-region overflow.

**Resolution:** Reviewed compiler and linker settings and enabled size optimization and section garbage collection.

**Status:** A later firmware build completed successfully. The final memory usage should be checked against the target linker configuration.

---

## 3. Wokwi Simulation Timeout

**Issue:** Some Wokwi CLI simulation runs timed out before completing the requested execution period.

**Impact:** Long simulation sessions could not always finish within the available execution limit.

**Resolution:** Checked the output produced before timeout and used captured simulation logs for analysis.

**Status:** Workaround used. Long-duration simulation remains subject to execution limits.

---

## 4. Blynk Datastream Configuration Error

**Issue:** Blynk returned HTTP 400 errors indicating that requested datastreams did not exist in the selected product template.

**Impact:** Some telemetry values could not initially be uploaded.

**Resolution:** Reviewed the Blynk template and configured the required virtual datastreams V0–V10.

**Status:** Resolved for the configured dashboard values.

---

## 5. Blynk Event Configuration Error

**Issue:** Blynk initially reported that the event code `bms_state_transition` could not be found in the device template.

**Impact:** State-transition event logging was initially unsuccessful.

**Resolution:** Created the event with the matching event code in the appropriate Blynk template and checked the event history.

**Status:** Event was subsequently visible in Blynk event history.

---

## 6. UART Telemetry and Cloud Integration

**Issue:** The simulated STM32 firmware does not directly provide a physical Wi-Fi connection to Blynk.

**Impact:** A separate mechanism was needed to transfer simulation telemetry to the cloud dashboard.

**Resolution:** Implemented a Python bridge that reads `wokwi_capture.log` and sends supported telemetry values through the Blynk HTTP API.

**Status:** Dashboard value updates verified.

**Limitation:** This is a simulation-based UART capture and HTTP bridge, not direct hardware-to-cloud communication.

---

## 7. Blynk Device Online Status

**Issue:** Updating Blynk values through the HTTP API does not necessarily make the Blynk device show Online.

**Impact:** Dashboard values can update even while the device connection status remains Offline.

**Resolution:** Documented the distinction between HTTP API value updates and a live device connection.

**Status:** Architectural limitation understood.

---

## 8. Verification Limitations

The following assignment requirements require additional testing or implementation evidence:

- Continuous fault-injection and recovery testing.
- LCD flicker-free behavior under repeated updates.
- Comprehensive sensor anomaly detection.
- Offline telemetry queue and reconnect behavior.
- Wi-Fi RSSI monitoring.
- Historical dashboard graph and persistent data verification.

These items are not marked as fully verified unless supported by implementation and test evidence.

---

## 9. Final Verification

The following checks have been observed during development:

- Firmware compilation completed successfully.
- Wokwi configuration lint completed without reported issues.
- Battery analysis produced PASS in normal simulation.
- Fault-state output and transition logging were observed.
- UART telemetry values were generated.
- Blynk dashboard values were updated successfully.

Physical hardware testing has not been performed.

---

**Document:** BUG_LOG.md  
**Project:** EV Battery Management System Using STM32  
**Internship:** ElevenSkills – Embedded Systems
