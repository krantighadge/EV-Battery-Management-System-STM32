
#include <stdio.h>
#include <time.h>
#include "bms_core.h"

#define BENCHMARK_ITERATIONS 1000000UL

int main(void)
{
    float cells[BMS_NUM_CELLS];
    BmsData result;
    unsigned int i;
    unsigned long count;
    clock_t start, end;
    double elapsed_seconds;
    volatile float result_check = 0.0f;

    for (i = 0; i < BMS_NUM_CELLS; i++) {
        cells[i] = 3.75f;
    }

    cells[0] = 3.70f;
    cells[BMS_NUM_CELLS - 1] = 3.80f;

    start = clock();

    for (count = 0; count < BENCHMARK_ITERATIONS; count++) {
        BMS_Analyze(cells, 65.0f, 0.5f, 80.0f, &result);
        result_check += result.imbalance_mv;
    }

    end = clock();

    elapsed_seconds =
        (double)(end - start) / CLOCKS_PER_SEC;

    printf("\n===== BMS EXECUTION BENCHMARK =====\n");
    printf("Cell count: %d\n", BMS_NUM_CELLS);
    printf("Iterations: %lu\n", BENCHMARK_ITERATIONS);
    printf("Total execution time: %.6f seconds\n",
           elapsed_seconds);

    printf("Average time per call: %.3f microseconds\n",
           elapsed_seconds * 1000000.0 /
           BENCHMARK_ITERATIONS);

    printf("Structure memory: %lu bytes\n",
           (unsigned long)sizeof(BmsData));

    printf("Result check: %.2f\n", (double)result_check);
    printf("===================================\n");

    return 0;
}
