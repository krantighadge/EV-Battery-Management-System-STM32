
#include "bms_core.h"

int main(void)
{
    float cell_voltage[BMS_NUM_CELLS] = {
        3.75f, 3.76f, 3.74f, 3.75f,
        3.75f, 3.76f, 3.74f, 3.75f,
        3.75f, 3.76f, 3.74f, 3.75f,
        3.75f, 3.76f, 3.74f, 3.75f
    };

    BmsData bms_result;

    BMS_Analyze(
        cell_voltage,
        65.0f,
        0.5f,
        0.0f,
        &bms_result
    );

    if (bms_result.valid)
    {
        /* BMS analysis completed successfully.
           Inspect bms_result in the debugger. */
    }
    else
    {
        /* Invalid battery input detected. */
        while (1)
        {
        }
    }

    while (1)
    {
        /* Main application loop */
    }
}
