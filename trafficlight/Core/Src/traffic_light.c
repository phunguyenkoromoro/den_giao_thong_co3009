#include "traffic_light.h"
#include "main.h"

static const uint8_t signal_of[4][2] = {
    [TL_RED]   = {1, 1},
    [TL_GREEN] = {1, 0},
    [TL_AMBER] = {0, 1},
    [TL_OFF]   = {0, 0},
};

static GPIO_TypeDef * const light_port[2][2] = {
    {TL1_A_GPIO_Port, TL1_B_GPIO_Port},
    {TL2_A_GPIO_Port, TL2_B_GPIO_Port}
};
static const uint16_t light_pin[2][2] = {
    {TL1_A_Pin, TL1_B_Pin},
    {TL2_A_Pin, TL2_B_Pin}
};

static const TL_Color state_color[4][2] = {
    [ST_R1_G2] = {TL_RED,   TL_GREEN},
    [ST_R1_A2] = {TL_RED,   TL_AMBER},
    [ST_G1_R2] = {TL_GREEN, TL_RED},
    [ST_A1_R2] = {TL_AMBER, TL_RED},
};

static TL_Color current[2] = {TL_OFF, TL_OFF};

void traffic_set(uint8_t road, TL_Color color)
{
    uint8_t r = road - 1;
    current[r] = color;
    HAL_GPIO_WritePin(light_port[r][0], light_pin[r][0], signal_of[color][0] ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(light_port[r][1], light_pin[r][1], signal_of[color][1] ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

TL_Color traffic_get(uint8_t road)
{
    return current[road - 1];
}

void traffic_set_state(RoadState state)
{
    traffic_set(1, state_color[state][0]);
    traffic_set(2, state_color[state][1]);
}
