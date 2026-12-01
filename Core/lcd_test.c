#include "lcd_engine.h"
#include <stdio.h>
#include <string.h>
int main(void)
{
    LcdEngine lcd;
    LcdInput input = {"NORMAL", "NORMAL", 3.72f, 3.76f, 40.0f, 65.0f, 0.5f, 1};
    LCD_Init(&lcd);
    LCD_Update(&lcd, &input, 0);
    printf("Battery page: %s\n", lcd.display[0]);
    if (strstr(lcd.display[0], "BATTERY") == NULL) return 1;
    LCD_Update(&lcd, &input, 3000);
    printf("System page: %s\n", lcd.display[0]);
    if (strstr(lcd.display[0], "STATE") == NULL) return 1;
    LCD_Update(&lcd, &input, 6000);
    printf("Telemetry page: %s\n", lcd.display[0]);
    if (strstr(lcd.display[0], "W:") == NULL) return 1;
    LCD_SetCriticalFault(&lcd, 101);
    LCD_Update(&lcd, &input, 6100);
    printf("Fault page: %s\n", lcd.display[0]);
    if (strstr(lcd.display[0], "CRITICAL") == NULL) return 1;
    LCD_ClearCriticalFault(&lcd);
    LCD_Update(&lcd, &input, 6200);
    if (strstr(lcd.display[0], "W:") == NULL) return 1;
    printf("\nALL LCD TESTS PASSED\n");
    return 0;
}
