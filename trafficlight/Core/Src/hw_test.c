#include "hw_test.h"
#include <stdio.h>
#include <string.h>
#include "main.h"

extern I2C_HandleTypeDef hi2c1;
extern UART_HandleTypeDef huart2;

volatile uint8_t hw_i2c_found[8];
volatile uint8_t hw_i2c_count;
volatile uint8_t hw_btn[5] = {2, 2, 2, 2, 2};

static void log_line(const char *text)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)text, (uint16_t)strlen(text), 100);
    HAL_UART_Transmit(&huart2, (uint8_t *)"\r\n", 2, 100);
}

static void read_buttons(uint8_t out[5])
{
    out[0] = HAL_GPIO_ReadPin(BTN_1_GPIO_Port, BTN_1_Pin);
    out[1] = HAL_GPIO_ReadPin(BTN_2_GPIO_Port, BTN_2_Pin);
    out[2] = HAL_GPIO_ReadPin(BTN_3_GPIO_Port, BTN_3_Pin);
    out[3] = HAL_GPIO_ReadPin(BTN_4_GPIO_Port, BTN_4_Pin);
    out[4] = HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin);
}

static void poll_buttons(void)
{
    uint8_t now[5];
    read_buttons(now);
    if (memcmp(now, (const void *)hw_btn, 5) != 0) {
        memcpy((void *)hw_btn, now, 5);
        char line[48];
        snprintf(line, sizeof line, "BTN_1..4 = %u %u %u %u | B1 = %u",
                 now[0], now[1], now[2], now[3], now[4]);
        log_line(line);
    }
}

static void wait_ms(uint32_t ms)
{
    while (ms >= 20) {
        poll_buttons();
        HAL_Delay(20);
        ms -= 20;
    }
}

static void lights(uint8_t a1, uint8_t b1, uint8_t a2, uint8_t b2)
{
    HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, a1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, b1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, a2 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, b2 ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void hw_test_run(void)
{
    static const char *const pin_name[4] = {"TL1_A", "TL1_B", "TL2_A", "TL2_B"};
    char line[48];

    HAL_Delay(500);
    log_line("=== HW TEST ===");
    for (uint8_t a = 8; a < 120; a++) {
        if (HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t)(a << 1), 1, 10) == HAL_OK && hw_i2c_count < 8) {
            hw_i2c_found[hw_i2c_count++] = a;
            snprintf(line, sizeof line, "I2C found: 0x%02X", a);
            log_line(line);
        }
    }
    snprintf(line, sizeof line, "I2C devices: %u", hw_i2c_count);
    log_line(line);

    while (1) {
        for (uint8_t i = 0; i < 4; i++) {
            lights(i == 0, i == 1, i == 2, i == 3);
            snprintf(line, sizeof line, "PIN: only %s = 1", pin_name[i]);
            log_line(line);
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
            wait_ms(3000);
        }
        for (uint8_t c = 0; c < 4; c++) {
            uint8_t a = c >> 1;
            uint8_t b = c & 1;
            lights(a, b, a, b);
            snprintf(line, sizeof line, "COMBO: A=%u B=%u (both roads)", a, b);
            log_line(line);
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
            wait_ms(3000);
        }
    }
}
