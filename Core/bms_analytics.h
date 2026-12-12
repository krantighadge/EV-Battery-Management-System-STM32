
#ifndef BMS_ANALYTICS_H
#define BMS_ANALYTICS_H

#include <stdint.h>
#include "bms_core.h"
#include "fault_state_machine.h"

/* Analytics configuration */
#define BMS_ANALYTICS_HISTORY_CAPACITY 32U
#define BMS_ANALYTICS_FAULT_CAPACITY   32U
#define BMS_ANALYTICS_SAMPLE_INTERVAL_MS 1000U

/* Analytics severity */
typedef enum
{
    ANALYTICS_NORMAL = 0,
    ANALYTICS_WARNING,
    ANALYTICS_CRITICAL,
    ANALYTICS_SHUTDOWN
} BmsAnalyticsSeverity;

/* Historical battery sample */
typedef struct
{
    uint32_t timestamp_ms;

    float weakest_voltage;
    float strongest_voltage;
    float imbalance_mv;
    float state_of_charge_percent;

    uint8_t risk_score;
    uint8_t battery_health_percent;

    FsmState operating_state;

} BmsAnalyticsSample;

/* Structured analytics fault record */
typedef struct
{
    uint32_t timestamp_ms;

    FsmState previous_state;
    FsmState new_state;

    FsmFaultId fault_id;
    FsmFaultSource fault_source;

} BmsAnalyticsFault;

/* Complete analytics information */
typedef struct
{
    uint32_t uptime_ms;

    uint8_t risk_score;
    uint8_t battery_health_percent;

    uint32_t fault_count;

    BmsAnalyticsSeverity severity;

    FsmState operating_state;

    const char *maintenance_recommendation;

    /* Historical trend storage */
    BmsAnalyticsSample history[
        BMS_ANALYTICS_HISTORY_CAPACITY
    ];

    uint32_t history_count;
    uint32_t history_next;

    /* Fault history storage */
    BmsAnalyticsFault fault_history[
        BMS_ANALYTICS_FAULT_CAPACITY
    ];

    uint32_t fault_history_count;
    uint32_t fault_history_next;

    /* FSM log tracking */
    uint32_t last_fsm_log_next;

    /* Sampling control */
    uint32_t last_sample_timestamp;
    uint8_t sample_initialized;

} BmsAnalyticsData;

/* Initialize analytics */
void BMS_AnalyticsInit(
    BmsAnalyticsData *analytics
);

/* Update analytics from BMS and FSM */
void BMS_AnalyticsUpdate(
    BmsAnalyticsData *analytics,
    const BmsData *bms,
    const FaultStateMachine *fsm,
    uint32_t timestamp_ms
);

/* Get severity name */
const char *BMS_AnalyticsGetSeverityName(
    BmsAnalyticsSeverity severity
);

#endif

