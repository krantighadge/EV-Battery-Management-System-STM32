#ifndef PROTECTION_H
#define PROTECTION_H

#define PROTECTION_OVERVOLTAGE_LIMIT 4.20f
#define PROTECTION_UNDERVOLTAGE_LIMIT 2.80f
#define PROTECTION_OVERCURRENT_LIMIT 10.0f
#define PROTECTION_RECOVERY_DELAY_MS 5000U

typedef enum
{
    FAULT_NONE = 0,
    FAULT_OVERVOLTAGE,
    FAULT_UNDERVOLTAGE,
    FAULT_OVERCURRENT
} ProtectionFault;

typedef enum
{
    RELAY_OFF = 0,
    RELAY_ON,
    RELAY_WAITING
} RelayState;

typedef struct
{
    float cell_voltage;
    float current;
    int relay_request;
} ProtectionInput;

typedef struct
{
    ProtectionFault fault;
    RelayState relay_state;
    unsigned int fault_timestamp;
    unsigned int recovery_timestamp;
    int recovery_ready;
} ProtectionData;

void Protection_Init(ProtectionData *data);

void Protection_Update(
    const ProtectionInput *input,
    ProtectionData *data,
    unsigned int current_time_ms
);

int Protection_ResetFault(ProtectionData *data);

#endif
