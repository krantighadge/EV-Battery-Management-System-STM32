
#include <stdio.h>
#include "bms_core.h"

static int check_trend(
    const float cells[BMS_NUM_CELLS],
    float previous_imbalance,
    BmsTrend expected,
    const char *test_name
)
{
    BmsData result;

    BMS_Analyze(cells, 65.0f, 0.5f,
                previous_imbalance, &result);

    if (!result.valid || result.trend != expected) {
        printf("FAIL: %s\n", test_name);
        return 1;
    }

    printf("PASS: %s\n", test_name);
    return 0;
}

int main(void)
{
    float cells[BMS_NUM_CELLS];
    BmsData result;
    unsigned int i;
    int failures = 0;

    /* Prepare test cell voltages */
    for (i = 0; i < BMS_NUM_CELLS; i++) {
        cells[i] = 3.75f;
    }

    cells[0] = 3.70f;
    cells[BMS_NUM_CELLS - 1] = 3.80f;

    printf("\n===== BMS EXTENDED TEST =====\n");
    printf("Cell count: %d\n", BMS_NUM_CELLS);

    /* Basic analysis */
    BMS_Analyze(cells, 65.0f, 0.5f, 80.0f, &result);

    if (!result.valid) {
        printf("FAIL: Basic analysis\n");
        return 1;
    }

    printf("PASS: Basic analysis\n");
    printf("Weakest cell: %u\n", result.weakest_cell + 1);
    printf("Strongest cell: %u\n", result.strongest_cell + 1);
    printf("Imbalance: %.2f mV\n", result.imbalance_mv);
    printf("Adaptive threshold: %.2f mV\n",
           result.adaptive_threshold_mv);

    /* Trend tests */
    failures += check_trend(
        cells, 80.0f, BMS_TREND_INCREASING, "Increasing trend");

    failures += check_trend(
        cells, 120.0f, BMS_TREND_DECREASING, "Decreasing trend");

    failures += check_trend(
        cells, 100.0f, BMS_TREND_STABLE, "Stable trend");

    /* Invalid voltage test */
    cells[0] = BMS_CELL_MAX_VOLTAGE + 0.1f;

    BMS_Analyze(cells, 65.0f, 0.5f, 80.0f, &result);

    if (result.valid) {
        printf("FAIL: Invalid voltage detection\n");
        failures++;
    } else {
        printf("PASS: Invalid voltage detection\n");
    }

    /* Memory measurement */
    printf("BmsData structure size: %lu bytes\n",
           (unsigned long)sizeof(BmsData));

    printf("Total test failures: %d\n", failures);

    if (failures == 0) {
        printf("ALL EXTENDED TESTS PASSED\n");
    } else {
        printf("SOME TESTS FAILED\n");
    }

    printf("============================\n");

    return failures;
}
