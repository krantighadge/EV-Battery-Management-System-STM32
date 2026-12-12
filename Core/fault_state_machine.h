#ifndef FAULT_STATE_MACHINE_H
#define FAULT_STATE_MACHINE_H

#include <stdint.h>

#define FSM_LOG_CAPACITY 32U
#define FSM_ADC_FREEZE_LIMIT 10U
#define FSM_RELAY_MISMATCH_LIMIT 3U
#define FSM_RECOVERY_CHECKS 5U

typedef enum
{
    FSM_NORMAL = 0,
    FSM_DEGRADED,
    FSM_FAILSAFE,
    FSM_SHUTDOWN
} FsmState;

typedef enum
{
    FSM_FAULT_NONE = 0,
    FSM_FAULT_BATTERY_CELL,
    FSM_FAULT_RELAY,
    FSM_FAULT_COMMUNICATION,
    FSM_FAULT_ADC_FROZEN,
    FSM_FAULT_CRITICAL
} FsmFaultId;

typedef enum
{
    FAULT_SOURCE_NONE = 0,
    FAULT_SOURCE_BATTERY,
    FAULT_SOURCE_RELAY,
    FAULT_SOURCE_COMMUNICATION,
    FAULT_SOURCE_ADC
} FsmFaultSource;

typedef struct
{
    uint32_t timestamp_ms;
    FsmState previous_state;
    FsmState new_state;
    FsmFaultId fault_id;
    FsmFaultSource fault_source;
} FsmLogEntry;

typedef struct
{
    FsmState state;
    FsmFaultId active_fault;
    FsmFaultSource fault_source;

    uint32_t adc_frozen_count;
    uint32_t relay_mismatch_count;
    uint32_t recovery_good_count;

    float previous_adc_value;
    uint8_t adc_initialized;
    uint8_t recovery_requested;

    FsmLogEntry log[FSM_LOG_CAPACITY];
    uint32_t log_count;
    uint32_t log_next;
} FaultStateMachine;

typedef struct
{
    uint32_t timestamp_ms;
    float adc_value;
    uint8_t relay_commanded;
    uint8_t relay_feedback;
    uint8_t communication_ok;
    uint8_t battery_fault;
    uint8_t critical_fault;
} FsmInput;

void FSM_Init(FaultStateMachine *fsm);
void FSM_Update(FaultStateMachine *fsm, const FsmInput *input);
void FSM_RequestRecovery(FaultStateMachine *fsm);
const char *FSM_GetStateName(FsmState state);

#endif
