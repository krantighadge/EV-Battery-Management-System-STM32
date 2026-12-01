
#include "lcd_engine.h"
#include <stddef.h>

/* Fill a 16-character LCD line */
static void ClearLine(char *line)
{
    unsigned int i;

    for (i = 0; i < LCD_COLS; i++)
    {
        line[i] = ' ';
    }

    line[LCD_COLS] = '\0';
}

/* Copy text into an LCD line */
static void PutText(char *line, unsigned int position,
                    const char *text, unsigned int max_length)
{
    unsigned int i = 0;

    while (text[i] != '\0' &&
           i < max_length &&
           position + i < LCD_COLS)
    {
        line[position + i] = text[i];
        i++;
    }
}

/* Convert an integer into LCD characters */
static unsigned int PutNumber(char *line, unsigned int position,
                              unsigned int value)
{
    char digits[10];
    unsigned int count = 0;
    unsigned int i;

    do
    {
        digits[count++] = (char)('0' + value % 10U);
        value /= 10U;
    }
    while (value > 0U && count < 10U);

    for (i = 0; i < count; i++)
    {
        line[position + i] = digits[count - 1U - i];
    }

    return count;
}

/* Display a number with two decimal places */
static void PutFixed2(char *line, unsigned int position, float value)
{
    unsigned int scaled =
        (unsigned int)(value * 100.0f + 0.5f);

    unsigned int count =
        PutNumber(line, position, scaled / 100U);

    position += count;

    line[position++] = '.';

    unsigned int fraction = scaled % 100U;

    line[position++] = (char)('0' + fraction / 10U);
    line[position] = (char)('0' + fraction % 10U);
}

/* Display a number with one decimal place */
static void PutFixed1(char *line, unsigned int position, float value)
{
    unsigned int scaled =
        (unsigned int)(value * 10.0f + 0.5f);

    unsigned int count =
        PutNumber(line, position, scaled / 10U);

    position += count;

    line[position++] = '.';
    line[position] = (char)('0' + scaled % 10U);
}

/* Display a number with three minimum digits */
static void PutThreeDigits(char *line, unsigned int position,
                           unsigned int value)
{
    if (value < 100U)
        line[position++] = '0';

    if (value < 10U)
        line[position++] = '0';

    PutNumber(line, position, value);
}

/* Render LCD page */
static void RenderPage(char screen[2][17],
                       const LcdInput *input,
                       LcdPage page)
{
    ClearLine(screen[0]);
    ClearLine(screen[1]);

    switch (page)
    {
        case LCD_PAGE_BATTERY:

            PutText(screen[0], 0, "BATTERY: ", 9);
            PutText(screen[0], 9, input->battery_status, 7);

            PutText(screen[1], 0, "SOC: ", 5);

            PutNumber(
                screen[1],
                5,
                (unsigned int)(
                    input->state_of_charge_percent + 0.5f
                )
            );

            PutText(screen[1], 8, "%", 1);
            break;

        case LCD_PAGE_SYSTEM:

            PutText(screen[0], 0, "STATE: ", 7);
            PutText(screen[0], 7, input->system_state, 9);

            PutText(screen[1], 0, "RELAY: ", 7);

            if (input->relay_on)
                PutText(screen[1], 7, "ON", 2);
            else
                PutText(screen[1], 7, "OFF", 3);

            break;

        case LCD_PAGE_TELEMETRY:

            PutText(screen[0], 0, "W:", 2);
            PutFixed2(screen[0], 2, input->weakest_voltage);

            PutText(screen[0], 8, "S:", 2);
            PutFixed2(screen[0], 10, input->strongest_voltage);

            PutText(screen[1], 0, "IMB:", 4);
            PutNumber(
                screen[1],
                4,
                (unsigned int)(input->imbalance_mv + 0.5f)
            );

            PutText(screen[1], 8, "D:", 2);
            PutFixed1(screen[1], 10, input->discharge_rate_c);

            PutText(screen[1], 14, "C", 1);
            break;

        default:

            PutText(screen[0], 0, "LCD ERROR", 9);
            PutText(screen[1], 0, "INVALID PAGE", 12);
            break;
    }
}

/* Render critical fault */
static void RenderFault(char screen[2][17],
                        unsigned int fault_id)
{
    ClearLine(screen[0]);
    ClearLine(screen[1]);

    PutText(screen[0], 0, "!!! CRITICAL !!!", 16);
    PutText(screen[1], 0, "FAULT ID: ", 10);

    PutThreeDigits(screen[1], 10, fault_id);
}

/* Initialize LCD engine */
void LCD_Init(LcdEngine *lcd)
{
    unsigned int row;

    if (lcd == NULL)
        return;

    for (row = 0; row < LCD_ROWS; row++)
    {
        ClearLine(lcd->display[row]);
    }

    lcd->current_page = LCD_PAGE_BATTERY;
    lcd->last_page_change_ms = 0U;
    lcd->changed_characters = 0U;
    lcd->fault_latched = 0;
    lcd->fault_id = 0U;
}

/* Update LCD display */
void LCD_Update(LcdEngine *lcd,
                const LcdInput *input,
                unsigned int current_time_ms)
{
    char desired[LCD_ROWS][LCD_COLS + 1];
    unsigned int row;
    unsigned int col;

    if (lcd == NULL)
        return;

    lcd->changed_characters = 0U;

    if (lcd->fault_latched)
    {
        RenderFault(desired, lcd->fault_id);
        lcd->last_page_change_ms = current_time_ms;
    }
    else
    {
        if (input == NULL)
            return;

        unsigned int elapsed =
            current_time_ms - lcd->last_page_change_ms;

        if (elapsed >= LCD_PAGE_INTERVAL_MS)
        {
            unsigned int steps =
                elapsed / LCD_PAGE_INTERVAL_MS;

            lcd->current_page =
                (LcdPage)(
                    (lcd->current_page + steps) % LCD_PAGE_COUNT
                );

            lcd->last_page_change_ms +=
                steps * LCD_PAGE_INTERVAL_MS;
        }

        RenderPage(desired, input, lcd->current_page);
    }

    for (row = 0; row < LCD_ROWS; row++)
    {
        for (col = 0; col < LCD_COLS; col++)
        {
            if (lcd->display[row][col] != desired[row][col])
            {
                lcd->display[row][col] = desired[row][col];
                lcd->changed_characters++;
            }
        }

        lcd->display[row][LCD_COLS] = '\0';
    }
}

/* Set critical fault */
void LCD_SetCriticalFault(LcdEngine *lcd,
                          unsigned int fault_id)
{
    if (lcd == NULL)
        return;

    lcd->fault_latched = 1;
    lcd->fault_id = fault_id;
}

/* Clear critical fault */
void LCD_ClearCriticalFault(LcdEngine *lcd)
{
    if (lcd == NULL)
        return;

    lcd->fault_latched = 0;
}
