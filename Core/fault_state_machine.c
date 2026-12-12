#include "fault_state_machine.h"

#define FSM_ADC_EPSILON 0.0001f

typedef struct
{
    FsmFaultId fault_id;
    FsmFaultSource source;
    uint8_t severity;
} FaultDetection;

/*
 * Severity:
 * 0 = No fault
 * 1 = DEGRADED
 * 2 = FAILSAFE
 * 3 = SHUTDOWN
 */
static const FsmState transition_table[4][4] =
{
    /* Current NORMAL */
    {FSM_NORMAL, FSM_DEGRADED, FSM_FAILSAFE, FSM_SHUTDOWN},

    /* Current DEGRADED */
    {FSM_DEGRADED, FSM_DEGRADED, FSM_FAILSAFE, FSM_SHUTDOWN},

    /* Current FAILSAFE */
    {FSM_FAILSAFE, FSM_FAILSAFE, FSM_FAILSAFE, FSM_SHUTDOWN},

    /* Current SHUTDOWN */
    {FSM_SHUTDOWN, FSM_SHUTDOWN, FSM_SHUTDOWN, FSM_SHUTDOWN}
};

static void FSM_LogTransition(
    FaultStateMachine *fsm,
    FsmState previous,
    FsmState next,
    uint32_t timestamp,
    FsmFaultId fault_id,
    FsmFaultSource source)
{
    FsmLogEntry *entry;

    if (previous == next)
        return;

    entry = &fsm->log[fsm->log_next];

    entry->timestamp_ms = timestamp;
    entry->previous_state = previous;
    entry->new_state = next;
    entry->fault_id = fault_id;
    entry->fault_source = source;

    fsm->log_next++;
    if (fsm->log_next >= FSM_LOG_CAPACITY)
        fsm->log_next = 0U;

    if (fsm->log_count < FSM_LOG_CAPACITY)
        fsm->log_count++;
}

static void FSM_ChangeState(
    FaultStateMachine *fsm,
    FsmState next,
    uint32_t timestamp)
{
    FsmState previous;

    if (fsm->state == next)
        return;

    previous = fsm->state;

    FSM_LogTransition(
        fsm,
        previous,
        next,
        timestamp,
        fsm->active_fault,
        fsm->fault_source
    );

    fsm->state = next;
}

static FaultDetection FSM_DetectFault(
    FaultStateMachine *fsm,
    const FsmInput *input)
{
    FaultDetection detected = {
        FSM_FAULT_NONE,
        FAULT_SOURCE_NONE,
        0U
    };

    /* Critical fault has the highest priority. */
    if (input->critical_fault != 0U)
    {
        detected.fault_id = FSM_FAULT_CRITICAL;
        detected.source = FAULT_SOURCE_BATTERY;
        detected.severity = 3U;
        return detected;
    }

    /* Monitor consecutive unchanged ADC readings. */
    if (fsm->adc_initialized == 0U)
    {
        fsm->previous_adc_value = input->adc_value;
        fsm->adc_initialized = 1U;
        fsm->adc_frozen_count = 0U;
    }
    else
    {
        float difference =
            input->adc_value - fsm->previous_adc_value;

        if (difference < 0.0f)
            difference = -difference;

        if (difference <= FSM_ADC_EPSILON)
        {
            if (fsm->adc_frozen_count < FSM_ADC_FREEZE_LIMIT)
                fsm->adc_frozen_count++;
        }
        else
        {
            fsm->adc_frozen_count = 0U;
        }

        fsm->previous_adc_value = input->adc_value;
    }

    /* Relay feedback must match the commanded state. */
    if (input->relay_commanded != input->relay_feedback)
    {
        if (fsm->relay_mismatch_count < FSM_RELAY_MISMATCH_LIMIT)
            fsm->relay_mismatch_count++;
    }
    else
    {
        fsm->relay_mismatch_count = 0U;
    }

    /* Highest priority after critical fault: relay failure. */
    if (fsm->relay_mismatch_count >= FSM_RELAY_MISMATCH_LIMIT)
    {
        detected.fault_id = FSM_FAULT_RELAY;
        detected.source = FAULT_SOURCE_RELAY;
        detected.severity = 2U;
        return detected;
    }

    /* ADC frozen condition. */
    if (fsm->adc_frozen_count >= FSM_ADC_FREEZE_LIMIT)
    {
        detected.fault_id = FSM_FAULT_ADC_FROZEN;
        detected.source = FAULT_SOURCE_ADC;
        detected.severity = 2U;
        return detected;
    }

    if (input->battery_fault != 0U)
    {
        detected.fault_id = FSM_FAULT_BATTERY_CELL;
        detected.source = FAULT_SOURCE_BATTERY;
        detected.severity = 1U;
        return detected;
    }

    if (input->communication_ok == 0U)
    {
        detected.fault_id = FSM_FAULT_COMMUNICATION;
        detected.source = FAULT_SOURCE_COMMUNICATION;
        detected.severity = 1U;
        return detected;
    }

    return detected;
}

void FSM_Init(FaultStateMachine *fsm)
{
    uint32_t i;

    if (fsm == 0)
        return;

    fsm->state = FSM_NORMAL;
    fsm->active_fault = FSM_FAULT_NONE;
    fsm->fault_source = FAULT_SOURCE_NONE;

    fsm->adc_frozen_count = 0U;
    fsm->relay_mismatch_count = 0U;
    fsm->recovery_good_count = 0U;

    fsm->previous_adc_value = 0.0f;
    fsm->adc_initialized = 0U;
    fsm->recovery_requested = 0U;

    fsm->log_count = 0U;
    fsm->log_next = 0U;

    for (i = 0U; i < FSM_LOG_CAPACITY; i++)
    {
        fsm->log[i].timestamp_ms = 0U;
        fsm->log[i].previous_state = FSM_NORMAL;
        fsm->log[i].new_state = FSM_NORMAL;
        fsm->log[i].fault_id = FSM_FAULT_NONE;
        fsm->log[i].fault_source = FAULT_SOURCE_NONE;
    }
}

void FSM_RequestRecovery(FaultStateMachine *fsm)
{
    if (fsm == 0)
        return;

    if (fsm->state == FSM_FAILSAFE)
    {
        fsm->recovery_requested = 1U;
        fsm->recovery_good_count = 0U;
    }
}

void FSM_Update(FaultStateMachine *fsm, const FsmInput *input)
{
    FaultDetection detected;
    FsmState next_state;

    if ((fsm == 0) || (input == 0))
        return;

    /* SHUTDOWN is latched and cannot automatically recover. */
    if (fsm->state == FSM_SHUTDOWN)
        return;

    detected = FSM_DetectFault(fsm, input);

    if (detected.severity > 0U)
    {
        /* Retain the latest detected fault and its source. */
        fsm->active_fault = detected.fault_id;
        fsm->fault_source = detected.source;
        fsm->recovery_good_count = 0U;

        next_state = transition_table[fsm->state][detected.severity];

        FSM_ChangeState(fsm, next_state, input->timestamp_ms);

        if (fsm->state == FSM_SHUTDOWN)
            fsm->recovery_requested = 0U;

        return;
    }

    /* No current fault: verify recovery over consecutive checks. */
    if ((fsm->state == FSM_FAILSAFE) ||
        (fsm->state == FSM_DEGRADED))
    {
        if (fsm->recovery_good_count < FSM_RECOVERY_CHECKS)
            fsm->recovery_good_count++;

        if (fsm->recovery_good_count >= FSM_RECOVERY_CHECKS)
        {
            if (fsm->state == FSM_DEGRADED)
            {
                FSM_ChangeState(
                    fsm,
                    FSM_NORMAL,
                    input->timestamp_ms
                );

                fsm->active_fault = FSM_FAULT_NONE;
                fsm->fault_source = FAULT_SOURCE_NONE;
                fsm->recovery_good_count = 0U;
            }
            else if ((fsm->state == FSM_FAILSAFE) &&
                     (fsm->recovery_requested != 0U))
            {
                FSM_ChangeState(
                    fsm,
                    FSM_NORMAL,
                    input->timestamp_ms
                );

                fsm->active_fault = FSM_FAULT_NONE;
                fsm->fault_source = FAULT_SOURCE_NONE;
                fsm->recovery_good_count = 0U;
                fsm->recovery_requested = 0U;
            }
        }
    }
}

const char *FSM_GetStateName(FsmState state)
{
    switch (state)
    {
        case FSM_NORMAL:
            return "NORMAL";

        case FSM_DEGRADED:
            return "DEGRADED";

        case FSM_FAILSAFE:
            return "FAILSAFE";

        case FSM_SHUTDOWN:
            return "SHUTDOWN";

        default:
            return "UNKNOWN";
    }
}
