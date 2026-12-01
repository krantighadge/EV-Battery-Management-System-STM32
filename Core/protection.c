
#include "protection.h"

static ProtectionFault DetectFault(const ProtectionInput *input)
{
    if (input->cell_voltage > PROTECTION_OVERVOLTAGE_LIMIT)
        return FAULT_OVERVOLTAGE;

    if (input->cell_voltage < PROTECTION_UNDERVOLTAGE_LIMIT)
        return FAULT_UNDERVOLTAGE;

    if (input->current > PROTECTION_OVERCURRENT_LIMIT)
        return FAULT_OVERCURRENT;

    return FAULT_NONE;
}

void Protection_Init(ProtectionData *data)
{
    if (data == 0)
        return;

    data->fault = FAULT_NONE;
    data->relay_state = RELAY_OFF;
    data->fault_timestamp = 0U;
    data->recovery_timestamp = 0U;
    data->recovery_ready = 0;
}

void Protection_Update(
    const ProtectionInput *input,
    ProtectionData *data,
    unsigned int current_time_ms)
{
    ProtectionFault detected_fault;

    if ((input == 0) || (data == 0))
        return;

    detected_fault = DetectFault(input);

    /* Active fault: switch relay OFF and restart recovery. */
    if (detected_fault != FAULT_NONE)
    {
        if (data->fault == FAULT_NONE)
            data->fault_timestamp = current_time_ms;

        data->fault = detected_fault;
        data->relay_state = RELAY_OFF;
        data->recovery_timestamp = 0U;
        data->recovery_ready = 0;
        return;
    }

    /* Fault cleared: wait for safe conditions for 5 seconds. */
    if (data->fault != FAULT_NONE)
    {
        data->relay_state = RELAY_WAITING;

        if (data->recovery_ready == 0)
        {
            data->recovery_timestamp = current_time_ms;
            data->recovery_ready = 1;
        }

        if ((unsigned int)(current_time_ms -
            data->recovery_timestamp) >=
            PROTECTION_RECOVERY_DELAY_MS)
        {
            data->recovery_ready = 2;
        }

        return;
    }

    /* Normal operation. */
    data->relay_state =
        (input->relay_request != 0) ? RELAY_ON : RELAY_OFF;
}

int Protection_ResetFault(ProtectionData *data)
{
    if (data == 0)
        return 0;

    if (data->fault == FAULT_NONE)
        return 1;

    if (data->recovery_ready != 2)
        return 0;

    data->fault = FAULT_NONE;
    data->relay_state = RELAY_OFF;
    data->fault_timestamp = 0U;
    data->recovery_timestamp = 0U;
    data->recovery_ready = 0;

    return 1;
}
