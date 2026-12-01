#include "lcd_engine.h"
#include <stdio.h>
#include <string.h>

static void SetLine(char *line, const char *text)
{
    snprintf(line, LCD_COLS + 1, "%-16.16s", text);
}

static void RenderPage(char screen[2][17], const LcdInput *input,
                       LcdPage page)
{
    char line[17];

    switch (page)
    {
        case LCD_PAGE_BATTERY:
            snprintf(line, sizeof(line), "BATTERY: %.7s",
                     input->battery_status);
            SetLine(screen[0], line);
            snprintf(line, sizeof(line), "SOC: %3.0f%%",
                     input->state_of_charge_percent);
            SetLine(screen[1], line);
            break;

        case LCD_PAGE_SYSTEM:
            snprintf(line, sizeof(line), "STATE: %.9s",
                     input->system_state);
            SetLine(screen[0], line);
            snprintf(line, sizeof(line), "RELAY: %s",
                     input->relay_on ? "ON" : "OFF");
            SetLine(screen[1], line);
            break;

        case LCD_PAGE_TELEMETRY:
            snprintf(line, sizeof(line), "W:%.2f S:%.2f",
                     input->weakest_voltage,
                     input->strongest_voltage);
            SetLine(screen[0], line);
            snprintf(line, sizeof(line), "IMB:%.0fmV D:%.1fC",
                     input->imbalance_mv,
                     input->discharge_rate_c);
            SetLine(screen[1], line);
            break;

        default:
            SetLine(screen[0], "LCD ERROR");
            SetLine(screen[1], "INVALID PAGE");
            break;
    }
}

static void RenderFault(char screen[2][17], unsigned int fault_id)
{
    char line[17];
    SetLine(screen[0], "!!! CRITICAL !!!");
    snprintf(line, sizeof(line), "FAULT ID: %03u", fault_id);
    SetLine(screen[1], line);
}

void LCD_Init(LcdEngine *lcd)
{
    if (lcd == NULL) return;

    memset(lcd, 0, sizeof(*lcd));

    for (int row = 0; row < LCD_ROWS; row++)
        SetLine(lcd->display[row], "");

    lcd->current_page = LCD_PAGE_BATTERY;
}

void LCD_Update(LcdEngine *lcd, const LcdInput *input,
                unsigned int current_time_ms)
{
    char desired[LCD_ROWS][LCD_COLS + 1];

    if (lcd == NULL) return;

    lcd->changed_characters = 0;

    if (lcd->fault_latched)
    {
        RenderFault(desired, lcd->fault_id);
        lcd->last_page_change_ms = current_time_ms;
    }
    else
    {
        if (input == NULL) return;

        unsigned int elapsed =
            current_time_ms - lcd->last_page_change_ms;

        if (elapsed >= LCD_PAGE_INTERVAL_MS)
        {
            unsigned int steps = elapsed / LCD_PAGE_INTERVAL_MS;
            lcd->current_page =
                (LcdPage)((lcd->current_page + steps) % LCD_PAGE_COUNT);
            lcd->last_page_change_ms += steps * LCD_PAGE_INTERVAL_MS;
        }

        RenderPage(desired, input, lcd->current_page);
    }

    for (int row = 0; row < LCD_ROWS; row++)
    {
        for (int col = 0; col < LCD_COLS; col++)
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

void LCD_SetCriticalFault(LcdEngine *lcd, unsigned int fault_id)
{
    if (lcd == NULL) return;
    lcd->fault_latched = 1;
    lcd->fault_id = fault_id;
}

void LCD_ClearCriticalFault(LcdEngine *lcd)
{
    if (lcd == NULL) return;
    lcd->fault_latched = 0;
}
