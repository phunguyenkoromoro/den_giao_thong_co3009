#include "hw_test.h"
#include <stdio.h>
#include <string.h>
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

volatile uint8_t hw_i2c_found[8];
volatile uint8_t hw_i2c_count;
volatile uint8_t hw_btn[5];
volatile uint8_t hw_btn_idle[5];
volatile char hw_msg[48];
volatile uint32_t hw_step;
volatile uint8_t hw_i2c_ok_cnt;
volatile uint8_t hw_i2c_busy_cnt;
volatile uint8_t hw_i2c_err_cnt;
volatile uint32_t hw_i2c_errcode;
volatile uint32_t hw_i2c_state;
volatile uint8_t hw_scl;
volatile uint8_t hw_sda;
volatile uint8_t hw_alt_found[8];
volatile uint8_t hw_alt_count;

static void set_msg(const char *text)
{
    strncpy((char *)hw_msg, text, sizeof hw_msg - 1);
    hw_msg[sizeof hw_msg - 1] = '\0';
    hw_step++;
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
    hw_scl = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_8);
    hw_sda = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_9);
    read_buttons(now);
    memcpy((void *)hw_btn, now, 5);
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

static void i2c_scan(void)
{
    char line[48];
    hw_i2c_count = 0;
    hw_i2c_busy_cnt = 0;
    hw_i2c_err_cnt = 0;
    for (uint8_t a = 8; a < 120; a++) {
        HAL_StatusTypeDef r = HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t)(a << 1), 1, 10);
        if (r == HAL_OK) {
            if (hw_i2c_count < 8) hw_i2c_found[hw_i2c_count++] = a;
        } else if (r == HAL_BUSY) {
            hw_i2c_busy_cnt++;
        } else {
            hw_i2c_err_cnt++;
        }
    }
    hw_i2c_errcode = hi2c1.ErrorCode;
    hw_i2c_state = hi2c1.State;
    snprintf(line, sizeof line, "I2C scan: %u dev, busy=%u", hw_i2c_count, hw_i2c_busy_cnt);
    set_msg(line);
}

typedef struct {
    GPIO_TypeDef *port;
    uint16_t pin;
    const char *name;
} bb_pin_t;

static const bb_pin_t bb_pins[] = {
    {GPIOC, GPIO_PIN_0, "PC0"}, {GPIOC, GPIO_PIN_1, "PC1"}, {GPIOB, GPIO_PIN_7, "PB7"},
    {GPIOB, GPIO_PIN_11, "PB11"}, {GPIOB, GPIO_PIN_0, "PB0"}, {GPIOA, GPIO_PIN_0, "PA0"},
    {GPIOA, GPIO_PIN_1, "PA1"}, {GPIOA, GPIO_PIN_4, "PA4"}, {GPIOA, GPIO_PIN_10, "PA10"},
    {GPIOB, GPIO_PIN_8, "PB8"}, {GPIOB, GPIO_PIN_9, "PB9"},
    {GPIOC, GPIO_PIN_10, "PC10"}, {GPIOC, GPIO_PIN_11, "PC11"}, {GPIOC, GPIO_PIN_2, "PC2"},
    {GPIOC, GPIO_PIN_3, "PC3"},
};
#define BB_N ((uint8_t)(sizeof bb_pins / sizeof bb_pins[0]))

static const uint8_t bb_addrs[] = {0x27, 0x3F, 0x38};

volatile char hw_hit[8][24];
volatile char hw_idle[24][12];
volatile uint8_t hw_idle_count;
volatile uint8_t hw_hit_count;
volatile uint8_t hw_bb_pairs_done;

static void bb_dly(void)
{
    for (volatile uint32_t i = 0; i < 300; i++) {
    }
}

static void bb_w(const bb_pin_t *p, uint8_t v)
{
    HAL_GPIO_WritePin(p->port, p->pin, v ? GPIO_PIN_SET : GPIO_PIN_RESET);
    bb_dly();
}

static uint8_t bb_probe(const bb_pin_t *scl, const bb_pin_t *sda, uint8_t addr)
{
    uint8_t byte = (uint8_t)(addr << 1);
    uint8_t ack;
    bb_w(sda, 1);
    bb_w(scl, 1);
    bb_w(sda, 0);
    bb_w(scl, 0);
    for (uint8_t i = 0; i < 8; i++) {
        bb_w(sda, (byte & 0x80) != 0);
        bb_w(scl, 1);
        bb_w(scl, 0);
        byte <<= 1;
    }
    bb_w(sda, 1);
    bb_w(scl, 1);
    ack = HAL_GPIO_ReadPin(sda->port, sda->pin) == GPIO_PIN_RESET;
    bb_w(scl, 0);
    bb_w(sda, 0);
    bb_w(scl, 1);
    bb_w(sda, 1);
    return ack;
}

static void bb_cfg(const bb_pin_t *p, uint32_t mode)
{
    GPIO_InitTypeDef g = {0};
    g.Pin = p->pin;
    g.Mode = mode;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(p->port, &g);
}

static void bb_scan_all(void)
{
    char line[24];
    hw_hit_count = 0;
    hw_idle_count = 0;
    for (uint8_t i = 0; i < BB_N; i++) {
        for (uint8_t j = 0; j < BB_N; j++) {
            if (i == j) continue;
            bb_cfg(&bb_pins[i], GPIO_MODE_OUTPUT_OD);
            bb_cfg(&bb_pins[j], GPIO_MODE_OUTPUT_OD);
            bb_w(&bb_pins[i], 1);
            bb_w(&bb_pins[j], 1);
            if (HAL_GPIO_ReadPin(bb_pins[i].port, bb_pins[i].pin) != GPIO_PIN_SET ||
                HAL_GPIO_ReadPin(bb_pins[j].port, bb_pins[j].pin) != GPIO_PIN_SET) {
                bb_cfg(&bb_pins[i], GPIO_MODE_INPUT);
                bb_cfg(&bb_pins[j], GPIO_MODE_INPUT);
                hw_bb_pairs_done++;
                continue;
            }
            if (bb_probe(&bb_pins[i], &bb_pins[j], 0x10)) {
                bb_cfg(&bb_pins[i], GPIO_MODE_INPUT);
                bb_cfg(&bb_pins[j], GPIO_MODE_INPUT);
                hw_bb_pairs_done++;
                continue;
            }
            if (hw_idle_count < 24) {
                char t[12];
                snprintf(t, sizeof t, "%s/%s", bb_pins[i].name, bb_pins[j].name);
                strncpy((char *)hw_idle[hw_idle_count], t, 11);
                hw_idle[hw_idle_count][11] = '\0';
                hw_idle_count++;
            }
            for (uint8_t k = 0; k < sizeof bb_addrs; k++) {
                if (bb_probe(&bb_pins[i], &bb_pins[j], bb_addrs[k]) && hw_hit_count < 8) {
                    snprintf(line, sizeof line, "SCL=%s SDA=%s 0x%02X", bb_pins[i].name, bb_pins[j].name, bb_addrs[k]);
                    strncpy((char *)hw_hit[hw_hit_count], line, 23);
                    hw_hit[hw_hit_count][23] = '\0';
                    hw_hit_count++;
                }
            }
            bb_cfg(&bb_pins[i], GPIO_MODE_INPUT);
            bb_cfg(&bb_pins[j], GPIO_MODE_INPUT);
            hw_bb_pairs_done++;
        }
    }
}

static void i2c_scan_alt(void)
{
    GPIO_InitTypeDef g = {0};
    hw_alt_count = 0;
    __HAL_AFIO_REMAP_I2C1_DISABLE();
    g.Pin = GPIO_PIN_6 | GPIO_PIN_7;
    g.Mode = GPIO_MODE_AF_OD;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &g);
    for (uint8_t a = 8; a < 120; a++) {
        if (HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t)(a << 1), 1, 10) == HAL_OK && hw_alt_count < 8) {
            hw_alt_found[hw_alt_count++] = a;
        }
    }
    __HAL_AFIO_REMAP_I2C1_ENABLE();
    g.Pin = GPIO_PIN_6;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOB, &g);
}

void hw_test_run(void)
{
    static const char *const pin_name[4] = {"TL1_A", "TL1_B", "TL2_A", "TL2_B"};
    char line[48];

    HAL_Delay(500);
    HAL_I2C_DeInit(&hi2c1);
    bb_scan_all();
    HAL_I2C_Init(&hi2c1);
    i2c_scan();
    i2c_scan_alt();
    read_buttons((uint8_t *)hw_btn_idle);
    memcpy((void *)hw_btn, (const void *)hw_btn_idle, 5);
    wait_ms(3000);

    while (1) {
        i2c_scan();
        wait_ms(1000);
        for (uint8_t i = 0; i < 4; i++) {
            lights(i == 0, i == 1, i == 2, i == 3);
            snprintf(line, sizeof line, "PIN: only %s = 1", pin_name[i]);
            set_msg(line);
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
            wait_ms(3000);
        }
        for (uint8_t c = 0; c < 4; c++) {
            uint8_t a = c >> 1;
            uint8_t b = c & 1;
            lights(a, b, a, b);
            snprintf(line, sizeof line, "COMBO: A=%u B=%u (both roads)", a, b);
            set_msg(line);
            HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
            wait_ms(3000);
        }
    }
}
