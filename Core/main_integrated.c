
#include "bms_core.h"
#include "protection.h"
#include "lcd_engine.h"


/* STM32C031 register addresses */
#define RCC_BASE       0x40021000UL
#define GPIOA_BASE     0x50000000UL
#define USART2_BASE    0x40004400UL

#define RCC_IOPENR     (*(volatile unsigned int *)(RCC_BASE + 0x34))
#define RCC_APBENR1    (*(volatile unsigned int *)(RCC_BASE + 0x3C))

#define GPIOA_MODER    (*(volatile unsigned int *)(GPIOA_BASE + 0x00))
#define GPIOA_AFRL     (*(volatile unsigned int *)(GPIOA_BASE + 0x20))

#define USART2_CR1     (*(volatile unsigned int *)(USART2_BASE + 0x00))
#define USART2_BRR     (*(volatile unsigned int *)(USART2_BASE + 0x0C))
#define USART2_ISR     (*(volatile unsigned int *)(USART2_BASE + 0x1C))
#define USART2_TDR     (*(volatile unsigned int *)(USART2_BASE + 0x28))

#define USART_TX_READY  (1U << 7)
#define USART_ENABLE    (1U << 0)
#define USART_TX_ENABLE (1U << 3)

/* UART initialization */
static void UART_Init(void)
{
    RCC_IOPENR |= (1U << 0);
    RCC_APBENR1 |= (1U << 17);

    /* PA2: Alternate function mode */
    GPIOA_MODER &= ~(3U << 4);
    GPIOA_MODER |= (2U << 4);

    /* PA2 AF1 = USART2_TX */
    GPIOA_AFRL &= ~(15U << 8);
    GPIOA_AFRL |= (1U << 8);

    /* 48 MHz clock / 115200 baud */
    USART2_CR1 = 0;
    USART2_BRR = 417U;
    USART2_CR1 = USART_ENABLE | USART_TX_ENABLE;
}

/* Send one character */
static void UART_SendChar(char c)
{
    while ((USART2_ISR & USART_TX_READY) == 0U)
    {
    }

    USART2_TDR = (unsigned int)c;
}

/* Send a string */
static void UART_SendString(const char *str)
{
    while (*str != '\0')
    {
        UART_SendChar(*str++);
    }
}

/* Send an integer */
static void UART_SendNumber(unsigned int value)
{
    char digits[10];
    unsigned int count = 0;

    do
    {
        digits[count++] = (char)('0' + (value % 10U));
        value /= 10U;
    }
    while (value > 0U);

    while (count > 0U)
    {
        UART_SendChar(digits[--count]);
    }
}

/* Send voltage */
static void UART_SendVoltage(float voltage)
{
    unsigned int mv =
        (unsigned int)(voltage * 1000.0f + 0.5f);

    UART_SendNumber(mv / 1000U);
    UART_SendChar('.');

    unsigned int fraction = mv % 1000U;

    if (fraction < 100U)
        UART_SendChar('0');

    if (fraction < 10U)
        UART_SendChar('0');

    UART_SendNumber(fraction);
    UART_SendString(" V");
}

/* Main application */
int main(void)
{
    /* Simulated voltage readings for 16 battery cells */
    float cell_voltage[BMS_NUM_CELLS] = {
        3.75f, 3.76f, 3.74f, 3.75f,
        3.75f, 3.76f, 3.74f, 3.75f,
        3.75f, 3.76f, 3.74f, 3.75f,
        3.75f, 3.76f, 3.74f, 3.75f
    };

    BmsData bms_result;

    ProtectionData protection_data;
    ProtectionInput protection_input;

    LcdEngine lcd;
    LcdInput lcd_input;

    unsigned int simulated_time_ms = 0U;

    /* Initialize modules */
    UART_Init();
    Protection_Init(&protection_data);
    LCD_Init(&lcd);

    UART_SendString(
        "\r\n===== EV BATTERY MANAGEMENT SYSTEM =====\r\n"
    );

    /* Perform BMS analysis */
    BMS_Analyze(
        cell_voltage,
        65.0f,
        0.5f,
        0.0f,
        &bms_result
    );

    if (bms_result.valid)
    {
        /* Protection monitoring */
        protection_input.current = 0.0f;
        protection_input.relay_request = 1;

        if (bms_result.strongest_voltage >
            PROTECTION_OVERVOLTAGE_LIMIT)
        {
            protection_input.cell_voltage =
                bms_result.strongest_voltage;
        }
        else
        {
            protection_input.cell_voltage =
                bms_result.weakest_voltage;
        }

        Protection_Update(
            &protection_input,
            &protection_data,
            simulated_time_ms
        );

        /* Prepare LCD information */
               const char *battery_text =
            (bms_result.status == BMS_STATUS_NORMAL)
            ? "NORMAL" : "IMBALANCE";

        const char *system_text =
            (protection_data.fault == FAULT_NONE)
            ? "NORMAL" : "FAULT";

        unsigned int i = 0U;

        while (battery_text[i] != '\0' && i < 16U)
        {
            lcd_input.battery_status[i] = battery_text[i];
            i++;
        }
        lcd_input.battery_status[i] = '\0';

        i = 0U;

        while (system_text[i] != '\0' && i < 16U)
        {
            lcd_input.system_state[i] = system_text[i];
            i++;
        }
        lcd_input.system_state[i] = '\0';

        lcd_input.weakest_voltage =
            bms_result.weakest_voltage;

        lcd_input.strongest_voltage =
            bms_result.strongest_voltage;

        lcd_input.imbalance_mv =
            bms_result.imbalance_mv;

        lcd_input.state_of_charge_percent =
            bms_result.state_of_charge_percent;

        lcd_input.discharge_rate_c =
            bms_result.discharge_rate_c;

        lcd_input.relay_on =
            (protection_data.relay_state == RELAY_ON);

        /* Update LCD software display */
        LCD_Update(
            &lcd,
            &lcd_input,
            simulated_time_ms
        );

        if (protection_data.fault != FAULT_NONE)
        {
            LCD_SetCriticalFault(
                &lcd,
                (unsigned int)protection_data.fault
            );
        }

        /* Print BMS results */
        UART_SendString("BMS Analysis: PASS\r\n");

        UART_SendString("Weakest Cell: ");
        UART_SendNumber(bms_result.weakest_cell);
        UART_SendString(" | Voltage: ");
        UART_SendVoltage(bms_result.weakest_voltage);
        UART_SendString("\r\n");

        UART_SendString("Strongest Cell: ");
        UART_SendNumber(bms_result.strongest_cell);
        UART_SendString(" | Voltage: ");
        UART_SendVoltage(bms_result.strongest_voltage);
        UART_SendString("\r\n");

        UART_SendString("Imbalance: ");
        UART_SendNumber(
            (unsigned int)(bms_result.imbalance_mv + 0.5f)
        );
        UART_SendString(" mV\r\n");

        UART_SendString("Adaptive Threshold: ");
        UART_SendNumber(
            (unsigned int)(bms_result.adaptive_threshold_mv + 0.5f)
        );
        UART_SendString(" mV\r\n");

        UART_SendString("State of Charge: ");
        UART_SendNumber(
            (unsigned int)(bms_result.state_of_charge_percent + 0.5f)
        );
        UART_SendString(" %\r\n");

        UART_SendString("Protection and LCD: UPDATED\r\n");

        UART_SendString(
            "========================================\r\n"
        );
    }
    else
    {
        UART_SendString(
            "BMS Analysis: FAILED - INVALID INPUT\r\n"
        );
    }

    /* Main application loop */
    while (1)
    {
    }
}
