
#ifndef BMS_CORE_H
#define BMS_CORE_H

/* Battery configuration */
#ifndef BMS_NUM_CELLS
#define BMS_NUM_CELLS 16
#endif

#if BMS_NUM_CELLS < 1
#error "BMS_NUM_CELLS must be at least 1"
#endif

/* Configurable cell voltage limits (volts) */
#ifndef BMS_CELL_MIN_VOLTAGE
#define BMS_CELL_MIN_VOLTAGE 0.0f
#endif

#ifndef BMS_CELL_MAX_VOLTAGE
#define BMS_CELL_MAX_VOLTAGE 5.0f
#endif

typedef enum {
    BMS_TREND_STABLE = 0,
    BMS_TREND_INCREASING,
    BMS_TREND_DECREASING
} BmsTrend;

typedef enum {
    BMS_STATUS_NORMAL = 0,
    BMS_STATUS_IMBALANCE_WARNING
} BmsStatus;

typedef struct {
    float cell_voltage[BMS_NUM_CELLS];

    unsigned int weakest_cell;
    unsigned int strongest_cell;

    float weakest_voltage;
    float strongest_voltage;
    float imbalance_mv;

    float state_of_charge_percent;
    float discharge_rate_c;
    float adaptive_threshold_mv;

    BmsTrend trend;
    BmsStatus status;

    int valid;
} BmsData;

void BMS_Analyze(
    const float cell_voltage[BMS_NUM_CELLS],
    float state_of_charge_percent,
    float discharge_rate_c,
    float previous_imbalance_mv,
    BmsData *result
);

#endif
