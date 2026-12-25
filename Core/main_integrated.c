
#include <stdint.h>
#include <stddef.h>

#include "bms_core.h"
#include "protection.h"
#include "lcd_engine.h"
#include "fault_state_machine.h"
#include "bms_analytics.h"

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

    GPIOA_MODER &= ~(3U << 4);
    GPIOA_MODER |= (2U << 4);

    GPIOA_AFRL &= ~(15U << 8);
    GPIOA_AFRL |= (1U << 8);

    USART2_CR1 = 0U;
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
    unsigned int count = 0U;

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

/* Send decimal number without unit for Blynk */
static void UART_SendDecimal3(float value)
{
    unsigned int scaled =
        (unsigned int)(value * 1000.0f + 0.5f);

    unsigned int fraction = scaled % 1000U;

    UART_SendNumber(scaled / 1000U);
    UART_SendChar('.');

    if (fraction < 100U)
    {
        UART_SendChar('0');
    }

    if (fraction < 10U)
    {
        UART_SendChar('0');
    }

    UART_SendNumber(fraction);
}

/* Send voltage with unit */
static void UART_SendVoltage(float voltage)
{
    unsigned int mv =
        (unsigned int)(voltage * 1000.0f + 0.5f);

    unsigned int fraction = mv % 1000U;

    UART_SendNumber(mv / 1000U);
    UART_SendChar('.');

    if (fraction < 100U)
        UART_SendChar('0');

    if (fraction < 10U)
        UART_SendChar('0');

    UART_SendNumber(fraction);
    UART_SendString(" V");
}

/* Print new FSM transition logs only once */
static void UART_PrintNewLogs(
    const FaultStateMachine *fsm,
    uint32_t *last_log_next)
{
    uint32_t index;
    const FsmLogEntry *entry;

    if ((fsm == NULL) || (last_log_next == NULL))
    {
        return;
    }

    UART_SendString("\r\n");

    while (*last_log_next != fsm->log_next)
    {
        index = *last_log_next;
        entry = &fsm->log[index];

        UART_SendString("\r\n========== FSM LOG ==========\r\n");

        UART_SendString("FSM_LOG: TIME=");
        UART_SendNumber((unsigned int)entry->timestamp_ms);

        UART_SendString(" PREV=");
        UART_SendString(
            FSM_GetStateName(entry->previous_state)
        );

        UART_SendString(" NEW=");
        UART_SendString(
            FSM_GetStateName(entry->new_state)
        );

        UART_SendString(" FAULT_ID=");
        UART_SendNumber((unsigned int)entry->fault_id);

        UART_SendString(" SOURCE=");
        UART_SendNumber((unsigned int)entry->fault_source);

        UART_SendString("\r\n==============================\r\n");

        *last_log_next =
            (*last_log_next + 1U) % FSM_LOG_CAPACITY;
    }
}

/* Print enterprise analytics */
static void UART_PrintAnalytics(
    const BmsAnalyticsData *analytics,
    const BmsData *bms,
    const FaultStateMachine *fsm)
{
    if (analytics == NULL || bms == NULL || fsm == NULL)
        return;

    UART_SendString("\r\n===== BMS ENTERPRISE ANALYTICS =====\r\n");

    UART_SendString("Battery Risk Score: ");
    UART_SendNumber(analytics->risk_score);
    UART_SendString(" / 100\r\n");

    UART_SendString("Battery Health Indicator: ");
    UART_SendNumber(analytics->battery_health_percent);
    UART_SendString(" %\r\n");

    UART_SendString("Analytics Severity: ");
    UART_SendString(
        BMS_AnalyticsGetSeverityName(analytics->severity)
    );
    UART_SendString("\r\n");

    UART_SendString("Fault Count: ");
    UART_SendNumber((unsigned int)analytics->fault_count);
    UART_SendString("\r\n");

    UART_SendString("Historical Samples: ");
    UART_SendNumber((unsigned int)analytics->history_count);
    UART_SendString("\r\n");

    UART_SendString("Recorded Fault Events: ");
    UART_SendNumber((unsigned int)analytics->fault_history_count);
    UART_SendString("\r\n");

    UART_SendString("Maintenance Recommendation: ");
    UART_SendString(analytics->maintenance_recommendation);
    UART_SendString("\r\n");

    /* Blynk Virtual Pin V0 - Risk Score */
    UART_SendString("BLYNK,V0,");
    UART_SendNumber(analytics->risk_score);
    UART_SendString("\r\n");

    /* Blynk Virtual Pin V1 - Battery Health */
    UART_SendString("BLYNK,V1,");
    UART_SendNumber(analytics->battery_health_percent);
    UART_SendString("\r\n");

    /* Blynk Virtual Pin V2 - Severity */
    UART_SendString("BLYNK,V2,");
    UART_SendString(BMS_AnalyticsGetSeverityName(analytics->severity));
    UART_SendString("\r\n");

    /* Blynk Virtual Pin V3 - Fault Count */
    UART_SendString("BLYNK,V3,");
    UART_SendNumber((unsigned int)analytics->fault_count);
    UART_SendString("\r\n");

    /* Blynk Virtual Pin V4 - Uptime in seconds */
    UART_SendString("BLYNK,V4,");
    UART_SendNumber((unsigned int)(analytics->uptime_ms / 1000U));
    UART_SendString("\r\n");

    /* Blynk Virtual Pin V5 - Weakest Cell Voltage */
    UART_SendString("BLYNK,V5,");
    UART_SendDecimal3(bms->weakest_voltage);
    UART_SendString("\r\n");

    /* Blynk Virtual Pin V6 - Strongest Cell Voltage */
    UART_SendString("BLYNK,V6,");
    UART_SendDecimal3(bms->strongest_voltage);
    UART_SendString("\r\n");

    /* Blynk Virtual Pin V7 - Cell Imbalance */
    UART_SendString("BLYNK,V7,");
    UART_SendDecimal3(bms->imbalance_mv);
    UART_SendString("\r\n");

    /* Blynk Virtual Pin V8 - State of Charge */
    UART_SendString("BLYNK,V8,");
    UART_SendDecimal3(bms->state_of_charge_percent);
    UART_SendString("\r\n");

    /* Blynk Virtual Pin V9 - Operating State */
    UART_SendString("BLYNK,V9,");
    UART_SendString(FSM_GetStateName(fsm->state));
    UART_SendString("\r\n");

    /* Blynk Virtual Pin V10 - Maintenance Recommendation */
    UART_SendString("BLYNK,V10,");
    UART_SendString(analytics->maintenance_recommendation);
    UART_SendString("\r\n");

    UART_SendString("====================================\r\n");
}

/* Main application */
int main(void)
{
    float cell_voltage[BMS_NUM_CELLS] =
    {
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

    FaultStateMachine fault_fsm;
    FsmInput fsm_input;

    BmsAnalyticsData analytics;

    uint32_t simulated_time_ms = 0U;
    uint32_t last_log_next = 0U;
    uint32_t last_analytics_print_ms = 0U;

    /* Initialize modules */
    UART_Init();

    Protection_Init(&protection_data);
    LCD_Init(&lcd);
    FSM_Init(&fault_fsm);
    BMS_AnalyticsInit(&analytics);

    UART_SendString("\r\n===== EV BATTERY MANAGEMENT SYSTEM =====\r\n");

    /* Continuous monitoring loop */
    while (1)
    {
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

            /* Protection fault recovery */
            if ((protection_data.fault != FAULT_NONE) &&
                (protection_data.recovery_ready == 2))
            {
                if (Protection_ResetFault(&protection_data))
                {
                    UART_SendString(
                        "Protection recovery: SUCCESS\r\n"
                    );
                }
            }

            /* Prepare FSM inputs */
            fsm_input.timestamp_ms = simulated_time_ms;

            /* Simulate ADC frozen sensor fault */
          /* Simulate a changing ADC sensor reading */
static float simulated_adc_voltage = 3.740f;

simulated_adc_voltage += 0.001f;

if (simulated_adc_voltage > 3.750f)
{
    simulated_adc_voltage = 3.740f;
}

fsm_input.adc_value = simulated_adc_voltage;

            /* Relay command status */
            fsm_input.relay_commanded =
                (uint8_t)(
                    (protection_data.fault == FAULT_NONE) &&
                    (protection_input.relay_request != 0)
                );

            /* Relay feedback status */
            fsm_input.relay_feedback =
                (uint8_t)(
                    protection_data.relay_state == RELAY_ON
                );

            /* Communication status */
            fsm_input.communication_ok = 1U;

            /* Battery fault status */
            fsm_input.battery_fault =
                (uint8_t)(
                    bms_result.status != BMS_STATUS_NORMAL
                );

            /* Critical fault status */
            fsm_input.critical_fault = 0U;

            /* Run Fault State Machine */
            FSM_Update(&fault_fsm, &fsm_input);

            /* Update Enterprise Analytics */
            BMS_AnalyticsUpdate(
                &analytics,
                &bms_result,
                &fault_fsm,
                simulated_time_ms
            );

            /* Print newly generated FSM logs */
            UART_PrintNewLogs(
                &fault_fsm,
                &last_log_next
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

            LCD_Update(&lcd, &lcd_input, simulated_time_ms);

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
                (unsigned int)(
                    bms_result.adaptive_threshold_mv + 0.5f
                )
            );
            UART_SendString(" mV\r\n");

            UART_SendString("State of Charge: ");
            UART_SendNumber(
                (unsigned int)(
                    bms_result.state_of_charge_percent + 0.5f
                )
            );
            UART_SendString(" %\r\n");

            UART_SendString("Protection and LCD: UPDATED\r\n");

            UART_SendString("Fault State: ");
            UART_SendString(FSM_GetStateName(fault_fsm.state));
            UART_SendString("\r\n");

            /* Print analytics results every 1000 ms */
            if ((simulated_time_ms - last_analytics_print_ms) >= 1000U)
            {
                UART_PrintAnalytics(
                    &analytics,
                    &bms_result,
                    &fault_fsm
                );

                last_analytics_print_ms = simulated_time_ms;
            }

            UART_SendString("========================================\r\n");
        }
        else
        {
            UART_SendString("BMS Analysis: FAILED\r\n");
        }

        simulated_time_ms += 100U;
    }
}
