
#include <float.h>
#include <stddef.h>
#include "bms_core.h"

#define BASE_THRESHOLD_MV       30.0f
#define SOC_FACTOR_MV           0.20f
#define DISCHARGE_FACTOR_MV     5.0f
#define MIN_THRESHOLD_MV        20.0f
#define MAX_THRESHOLD_MV        100.0f
#define TREND_DEADBAND_MV       1.0f

static int BMS_IsFinite(float value)
{
    return (value == value &&
            value <= FLT_MAX &&
            value >= -FLT_MAX);
}

void BMS_Analyze(
    const float cell_voltage[BMS_NUM_CELLS],
    float state_of_charge_percent,
    float discharge_rate_c,
    float previous_imbalance_mv,
    BmsData *result
)
{
    unsigned int i;
    float threshold;

    if (result == NULL) {
        return;
    }

    result->valid = 0;

    if (cell_voltage == NULL ||
        !BMS_IsFinite(state_of_charge_percent) ||
        !BMS_IsFinite(discharge_rate_c) ||
        !BMS_IsFinite(previous_imbalance_mv) ||
        previous_imbalance_mv < 0.0f ||
        state_of_charge_percent < 0.0f ||
        state_of_charge_percent > 100.0f ||
        discharge_rate_c < 0.0f) {
        return;
    }

    /* Validate every cell before analysis */
    for (i = 0; i < BMS_NUM_CELLS; i++) {
        if (!BMS_IsFinite(cell_voltage[i]) ||
            cell_voltage[i] < BMS_CELL_MIN_VOLTAGE ||
            cell_voltage[i] > BMS_CELL_MAX_VOLTAGE) {
            return;
        }

        result->cell_voltage[i] = cell_voltage[i];
    }

    /* Initialize weakest and strongest cells */
    result->weakest_cell = 0;
    result->strongest_cell = 0;

    result->weakest_voltage = cell_voltage[0];
    result->strongest_voltage = cell_voltage[0];

    /* Find minimum and maximum cell voltages */
    for (i = 1; i < BMS_NUM_CELLS; i++) {

        if (cell_voltage[i] < result->weakest_voltage) {
            result->weakest_voltage = cell_voltage[i];
            result->weakest_cell = i;
        }

        if (cell_voltage[i] > result->strongest_voltage) {
            result->strongest_voltage = cell_voltage[i];
            result->strongest_cell = i;
        }
    }

    /* Calculate voltage imbalance */
    result->imbalance_mv =
        (result->strongest_voltage -
         result->weakest_voltage) * 1000.0f;

    result->state_of_charge_percent =
        state_of_charge_percent;

    result->discharge_rate_c = discharge_rate_c;

    /* Adaptive imbalance threshold */
    threshold = BASE_THRESHOLD_MV
        + SOC_FACTOR_MV * (100.0f - state_of_charge_percent)
        + DISCHARGE_FACTOR_MV * discharge_rate_c;

    if (threshold < MIN_THRESHOLD_MV)
        threshold = MIN_THRESHOLD_MV;

    if (threshold > MAX_THRESHOLD_MV)
        threshold = MAX_THRESHOLD_MV;

    result->adaptive_threshold_mv = threshold;

    /* Imbalance trend detection */
    if (result->imbalance_mv >
        previous_imbalance_mv + TREND_DEADBAND_MV) {

        result->trend = BMS_TREND_INCREASING;
    }
    else if (result->imbalance_mv <
             previous_imbalance_mv - TREND_DEADBAND_MV) {

        result->trend = BMS_TREND_DECREASING;
    }
    else {
        result->trend = BMS_TREND_STABLE;
    }

    /* Battery imbalance status */
    if (result->imbalance_mv > threshold) {
        result->status = BMS_STATUS_IMBALANCE_WARNING;
    }
    else {
        result->status = BMS_STATUS_NORMAL;
    }

    result->valid = 1;
}
