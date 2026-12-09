#include "button.h"
#include "main.h"

#define DEBOUNCE_TICKS      3
#define HOLD_START_TICKS    100
#define HOLD_REPEAT_TICKS   20

static GPIO_TypeDef * const button_port[NO_OF_BUTTONS] = {
    BTN_1_GPIO_Port, BTN_2_GPIO_Port, BTN_3_GPIO_Port, BTN_4_GPIO_Port
};
static const uint16_t button_pin[NO_OF_BUTTONS] = {
    BTN_1_Pin, BTN_2_Pin, BTN_3_Pin, BTN_4_Pin
};

static GPIO_PinState active_level[NO_OF_BUTTONS];
static uint8_t last_raw[NO_OF_BUTTONS];
static uint8_t stable[NO_OF_BUTTONS];
static uint8_t same_count[NO_OF_BUTTONS];
static uint32_t held_ticks[NO_OF_BUTTONS];
static uint8_t pressed_flag[NO_OF_BUTTONS];
static uint8_t hold_flag[NO_OF_BUTTONS];

static uint8_t button_raw(uint8_t i)
{
    return HAL_GPIO_ReadPin(button_port[i], button_pin[i]) == active_level[i];
}

void button_init(void)
{
    GPIO_InitTypeDef gpio = {0};
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_PULLUP;
    for (uint8_t i = 0; i < NO_OF_BUTTONS; i++) {
        gpio.Pin = button_pin[i];
        HAL_GPIO_Init(button_port[i], &gpio);
    }
    HAL_Delay(5);
    for (uint8_t i = 0; i < NO_OF_BUTTONS; i++) {
        GPIO_PinState idle = HAL_GPIO_ReadPin(button_port[i], button_pin[i]);
        active_level[i] = idle == GPIO_PIN_SET ? GPIO_PIN_RESET : GPIO_PIN_SET;
    }
}

void button_read(void)
{
    for (uint8_t i = 0; i < NO_OF_BUTTONS; i++) {
        uint8_t raw = button_raw(i);
        if (raw != last_raw[i]) {
            last_raw[i] = raw;
            same_count[i] = 1;
        } else if (same_count[i] < DEBOUNCE_TICKS) {
            same_count[i]++;
        }
        if (same_count[i] >= DEBOUNCE_TICKS && stable[i] != raw) {
            stable[i] = raw;
            held_ticks[i] = 0;
            if (raw) {
                pressed_flag[i] = 1;
            }
        }
        if (stable[i]) {
            held_ticks[i]++;
            if (held_ticks[i] >= HOLD_START_TICKS &&
                (held_ticks[i] - HOLD_START_TICKS) % HOLD_REPEAT_TICKS == 0) {
                hold_flag[i] = 1;
            }
        }
    }
}

void button_clear_all(void)
{
    for (uint8_t i = 0; i < NO_OF_BUTTONS; i++) {
        pressed_flag[i] = 0;
        hold_flag[i] = 0;
    }
}

uint8_t isButtonPressed(uint8_t index)
{
    uint8_t flag = pressed_flag[index];
    pressed_flag[index] = 0;
    return flag;
}

uint8_t isButtonHold(uint8_t index)
{
    uint8_t flag = hold_flag[index];
    hold_flag[index] = 0;
    return flag;
}
