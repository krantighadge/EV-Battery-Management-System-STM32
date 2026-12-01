
#include <stdio.h>
#include "protection.h"

static int passed = 0;
static int failed = 0;

#define CHECK(condition, message) do { \
    if (condition) { \
        printf("PASS: %s\n", message); \
        passed++; \
    } else { \
        printf("FAIL: %s\n", message); \
        failed++; \
    } \
} while (0)

int main(void)
{
    ProtectionData data;
    ProtectionInput input;

    /* Test 1: Normal operation */
    Protection_Init(&data);
    input.cell_voltage = 3.70f;
    input.current = 2.0f;
    input.relay_request = 1;
    Protection_Update(&input, &data, 100U);

    CHECK(data.fault == FAULT_NONE, "Normal operation");
    CHECK(data.relay_state == RELAY_ON, "Relay ON");

    /* Test 2: Overvoltage */
    Protection_Init(&data);
    input.cell_voltage = 4.30f;
    input.current = 2.0f;
    Protection_Update(&input, &data, 200U);

    CHECK(data.fault == FAULT_OVERVOLTAGE, "Overvoltage detected");
    CHECK(data.relay_state == RELAY_OFF, "Relay OFF on overvoltage");

    /* Test 3: Undervoltage */
    Protection_Init(&data);
    input.cell_voltage = 2.50f;
    input.current = 2.0f;
    Protection_Update(&input, &data, 300U);

    CHECK(data.fault == FAULT_UNDERVOLTAGE, "Undervoltage detected");
    CHECK(data.relay_state == RELAY_OFF, "Relay OFF on undervoltage");

    /* Test 4: Overcurrent */
    Protection_Init(&data);
    input.cell_voltage = 3.70f;
    input.current = 12.0f;
    Protection_Update(&input, &data, 400U);

    CHECK(data.fault == FAULT_OVERCURRENT, "Overcurrent detected");
    CHECK(data.relay_state == RELAY_OFF, "Relay OFF on overcurrent");

    /* Test 5: Recovery and manual reset */
    Protection_Init(&data);
    input.cell_voltage = 4.30f;
    input.current = 2.0f;
    input.relay_request = 1;
    Protection_Update(&input, &data, 1000U);

    input.cell_voltage = 3.70f;
    Protection_Update(&input, &data, 2000U);

    CHECK(data.fault == FAULT_OVERVOLTAGE, "Fault remains latched");
    CHECK(data.relay_state == RELAY_WAITING, "Relay waiting for recovery");
    CHECK(Protection_ResetFault(&data) == 0, "Early reset rejected");

    Protection_Update(&input, &data, 7000U);

    CHECK(Protection_ResetFault(&data) == 1, "Manual reset accepted");
    CHECK(data.relay_state == RELAY_OFF, "Relay stays OFF after reset");

    /* Test 6: Fresh relay request */
    input.relay_request = 1;
    Protection_Update(&input, &data, 7100U);

    
    CHECK(data.relay_state == RELAY_ON,
          "Relay ON after fresh request");

    printf("\n===== PROTECTION TEST SUMMARY =====\n");
    printf("Tests passed: %d\n", passed);
    printf("Tests failed: %d\n", failed);

    return (failed == 0) ? 0 : 1;
}