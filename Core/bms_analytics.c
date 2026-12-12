
#include "bms_analytics.h"

/* Limit a value to the range 0-100 */
static uint8_t Analytics_ClampScore(int score)
{
    if (score < 0)
        return 0U;

    if (score > 100)
        return 100U;

    return (uint8_t)score;
}

/* Count fault events in the available FSM log */
static uint32_t Analytics_CountFaults(
    const FaultStateMachine *fsm)
{
    uint32_t count = 0U;
    uint32_t i;
    uint32_t index;
    uint32_t oldest;

    if (fsm == 0)
        return 0U;

    oldest =
        (fsm->log_next + FSM_LOG_CAPACITY -
         fsm->log_count) % FSM_LOG_CAPACITY;

    for (i = 0U; i < fsm->log_count; i++)
    {
        index = (oldest + i) % FSM_LOG_CAPACITY;

        if (fsm->log[index].fault_id != FSM_FAULT_NONE)
        {
            count++;
        }
    }

    return count;
}

/* Calculate composite battery risk score */
static uint8_t Analytics_CalculateRisk(
    const BmsData *bms,
    const FaultStateMachine *fsm)
{
    int risk = 0;
    uint32_t faults;
    float ratio;

    /* Imbalance risk: maximum 40 points */
    if (bms->adaptive_threshold_mv > 0.0f)
    {
        ratio =
            bms->imbalance_mv /
            bms->adaptive_threshold_mv;

        if (ratio >= 2.0f)
            risk += 40;
        else if (ratio >= 1.0f)
            risk += 25;
        else if (ratio > 0.0f)
            risk += 10;
    }
    else if (bms->imbalance_mv > 0.0f)
    {
        risk += 40;
    }

    /* Increasing imbalance trend: 15 points */
    if (bms->trend == BMS_TREND_INCREASING)
    {
        risk += 15;
    }

    /* Low state of charge risk: maximum 15 points */
    if (bms->state_of_charge_percent <= 10.0f)
        risk += 15;
    else if (bms->state_of_charge_percent <= 20.0f)
        risk += 10;
    else if (bms->state_of_charge_percent <= 30.0f)
        risk += 5;

    /* Fault history risk: maximum 30 points */
    faults = Analytics_CountFaults(fsm);

    if (faults > 3U)
        faults = 3U;

    risk += (int)(faults * 10U);

    /* Enforce minimum risk for active FSM states */
    if (fsm->state == FSM_DEGRADED && risk < 40)
        risk = 40;

    if (fsm->state == FSM_FAILSAFE && risk < 75)
        risk = 75;

    if (fsm->state == FSM_SHUTDOWN)
        risk = 100;

    return Analytics_ClampScore(risk);
}

/* Determine severity */
static BmsAnalyticsSeverity Analytics_GetSeverity(
    uint8_t risk,
    FsmState state)
{
    if (state == FSM_SHUTDOWN)
        return ANALYTICS_SHUTDOWN;

    if (state == FSM_FAILSAFE)
        return ANALYTICS_CRITICAL;

    if (state == FSM_DEGRADED)
        return ANALYTICS_WARNING;

    if (risk >= 70U)
        return ANALYTICS_CRITICAL;

    if (risk >= 40U)
        return ANALYTICS_WARNING;

    return ANALYTICS_NORMAL;
}

/* Generate maintenance recommendation */
static const char *Analytics_GetRecommendation(
    BmsAnalyticsSeverity severity,
    const BmsData *bms,
    const FaultStateMachine *fsm)
{
    if (severity == ANALYTICS_SHUTDOWN)
    {
        return "SHUTDOWN: Inspect battery system";
    }

    if (severity == ANALYTICS_CRITICAL)
    {
        if (fsm->active_fault == FSM_FAULT_ADC_FROZEN)
        {
            return "Inspect ADC sensor and wiring";
        }

        if (fsm->active_fault == FSM_FAULT_RELAY)
        {
            return "Inspect relay and feedback";
        }

        if (fsm->active_fault == FSM_FAULT_CRITICAL)
        {
            return "Critical fault: Inspect system";
        }

        return "Critical risk: Inspect battery";
    }

    if (severity == ANALYTICS_WARNING)
    {
        if (bms->trend == BMS_TREND_INCREASING)
        {
            return "Monitor increasing imbalance";
        }

        if (bms->state_of_charge_percent <= 20.0f)
        {
            return "Low charge: Plan recharge";
        }

        return "Schedule battery inspection";
    }

    if (bms->trend == BMS_TREND_DECREASING)
    {
        return "Battery imbalance improving";
    }

    return "Battery operating normally";
}

/* Store new FSM log records */
static void Analytics_UpdateFaultHistory(
    BmsAnalyticsData *analytics,
    const FaultStateMachine *fsm)
{
    uint32_t index;
    const FsmLogEntry *entry;
    BmsAnalyticsFault *record;

    while (analytics->last_fsm_log_next != fsm->log_next)
    {
        index = analytics->last_fsm_log_next;

        entry = &fsm->log[index];

        record =
            &analytics->fault_history[
                analytics->fault_history_next
            ];

        record->timestamp_ms = entry->timestamp_ms;
        record->previous_state = entry->previous_state;
        record->new_state = entry->new_state;
        record->fault_id = entry->fault_id;
        record->fault_source = entry->fault_source;

        analytics->fault_history_next++;

        if (analytics->fault_history_next >=
            BMS_ANALYTICS_FAULT_CAPACITY)
        {
            analytics->fault_history_next = 0U;
        }

        if (analytics->fault_history_count <
            BMS_ANALYTICS_FAULT_CAPACITY)
        {
            analytics->fault_history_count++;
        }

        analytics->last_fsm_log_next =
            (analytics->last_fsm_log_next + 1U) %
            FSM_LOG_CAPACITY;
    }
}

/* Store historical battery sample */
static void Analytics_StoreSample(
    BmsAnalyticsData *analytics,
    const BmsData *bms,
    const FaultStateMachine *fsm,
    uint32_t timestamp_ms)
{
    BmsAnalyticsSample *sample;

    sample =
        &analytics->history[analytics->history_next];

    sample->timestamp_ms = timestamp_ms;

    sample->weakest_voltage =
        bms->weakest_voltage;

    sample->strongest_voltage =
        bms->strongest_voltage;

    sample->imbalance_mv =
        bms->imbalance_mv;

    sample->state_of_charge_percent =
        bms->state_of_charge_percent;

    sample->risk_score =
        analytics->risk_score;

    sample->battery_health_percent =
        analytics->battery_health_percent;

    sample->operating_state =
        fsm->state;

    analytics->history_next++;

    if (analytics->history_next >=
        BMS_ANALYTICS_HISTORY_CAPACITY)
    {
        analytics->history_next = 0U;
    }

    if (analytics->history_count <
        BMS_ANALYTICS_HISTORY_CAPACITY)
    {
        analytics->history_count++;
    }
}

/* Initialize analytics module */
void BMS_AnalyticsInit(
    BmsAnalyticsData *analytics)
{
    uint32_t i;

    if (analytics == 0)
        return;

    analytics->uptime_ms = 0U;

    analytics->risk_score = 0U;
    analytics->battery_health_percent = 100U;

    analytics->fault_count = 0U;

    analytics->severity = ANALYTICS_NORMAL;
    analytics->operating_state = FSM_NORMAL;

    analytics->maintenance_recommendation =
        "Waiting for battery data";

    analytics->history_count = 0U;
    analytics->history_next = 0U;

    analytics->fault_history_count = 0U;
    analytics->fault_history_next = 0U;

    analytics->last_fsm_log_next = 0U;

    analytics->last_sample_timestamp = 0U;
    analytics->sample_initialized = 0U;

    for (i = 0U; i < BMS_ANALYTICS_HISTORY_CAPACITY; i++)
    {
        analytics->history[i].timestamp_ms = 0U;
        analytics->history[i].risk_score = 0U;
        analytics->history[i].battery_health_percent = 100U;
        analytics->history[i].operating_state = FSM_NORMAL;
    }

    for (i = 0U; i < BMS_ANALYTICS_FAULT_CAPACITY; i++)
    {
        analytics->fault_history[i].timestamp_ms = 0U;
        analytics->fault_history[i].previous_state = FSM_NORMAL;
        analytics->fault_history[i].new_state = FSM_NORMAL;
        analytics->fault_history[i].fault_id = FSM_FAULT_NONE;
        analytics->fault_history[i].fault_source = FAULT_SOURCE_NONE;
    }
}

/* Update analytics */
void BMS_AnalyticsUpdate(
    BmsAnalyticsData *analytics,
    const BmsData *bms,
    const FaultStateMachine *fsm,
    uint32_t timestamp_ms)
{
    if ((analytics == 0) || (bms == 0) || (fsm == 0))
        return;

    if (bms->valid == 0)
        return;

    analytics->uptime_ms = timestamp_ms;

    analytics->operating_state = fsm->state;

    /* Update structured fault history */
    Analytics_UpdateFaultHistory(analytics, fsm);

    /* Calculate battery risk */
    analytics->risk_score =
        Analytics_CalculateRisk(bms, fsm);

    /* Estimated health indicator */
    analytics->battery_health_percent =
        (uint8_t)(100U - analytics->risk_score);

    /* Determine severity */
    analytics->severity =
        Analytics_GetSeverity(
            analytics->risk_score,
            fsm->state
        );

    /* Generate maintenance recommendation */
    analytics->maintenance_recommendation =
        Analytics_GetRecommendation(
            analytics->severity,
            bms,
            fsm
        );

    /* Count available fault events */
    analytics->fault_count =
        Analytics_CountFaults(fsm);

    /* Store one historical sample per second */
    if ((analytics->sample_initialized == 0U) ||
        ((uint32_t)(timestamp_ms -
                    analytics->last_sample_timestamp) >=
         BMS_ANALYTICS_SAMPLE_INTERVAL_MS))
    {
        Analytics_StoreSample(
            analytics,
            bms,
            fsm,
            timestamp_ms
        );

        analytics->last_sample_timestamp = timestamp_ms;
        analytics->sample_initialized = 1U;
    }
}

/* Return severity name */
const char *BMS_AnalyticsGetSeverityName(
    BmsAnalyticsSeverity severity)
{
    switch (severity)
    {
        case ANALYTICS_NORMAL:
            return "NORMAL";

        case ANALYTICS_WARNING:
            return "WARNING";

        case ANALYTICS_CRITICAL:
            return "CRITICAL";

        case ANALYTICS_SHUTDOWN:
            return "SHUTDOWN";

        default:
            return "UNKNOWN";
    }
}

