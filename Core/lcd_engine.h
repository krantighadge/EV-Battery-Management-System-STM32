#ifndef LCD_ENGINE_H

#define LCD_ENGINE_H
#define LCD_ROWS 2
#define LCD_COLS 16
#define LCD_PAGE_INTERVAL_MS 3000U

typedef enum {
    LCD_PAGE_BATTERY = 0,
    LCD_PAGE_SYSTEM,
    LCD_PAGE_TELEMETRY,
    LCD_PAGE_COUNT
} LcdPage;

typedef struct {
    char battery_status[17];
    char system_state[17];
    float weakest_voltage;
    float strongest_voltage;
    float imbalance_mv;
    float state_of_charge_percent;
    float discharge_rate_c;
    int relay_on;
} LcdInput;

typedef struct {
    char display[LCD_ROWS][LCD_COLS + 1];
    LcdPage current_page;
    unsigned int last_page_change_ms;
    unsigned int changed_characters;
    int fault_latched;
    unsigned int fault_id;
} LcdEngine;

void LCD_Init(LcdEngine *lcd);
void LCD_Update(LcdEngine *lcd, const LcdInput *input,
                unsigned int current_time_ms);
void LCD_SetCriticalFault(LcdEngine *lcd, unsigned int fault_id);
void LCD_ClearCriticalFault(LcdEngine *lcd);

#endif
