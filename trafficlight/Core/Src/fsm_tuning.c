#include "fsm_tuning.h"
#include <stdio.h>
#include "fsm_mode.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "lcd.h"

#define VALUE_MIN 1
#define VALUE_MAX 99
#define BLINK_MS  500
#define INVALID_MS 100
#define INVALID_TOGGLES 6

enum { RED_IDX, GREEN_IDX, AMBER_IDX };

static const char *const light_name[] = {"RED", "GRN", "AMB"};
static uint32_t value[3];
static uint8_t selected;
static uint8_t blink_on;
static uint8_t invalid_toggles;

static TL_Color tune_color(void)
{
#if USE_LCD
    return TL_AMBER;
#else
    static const TL_Color color_of[3] = {TL_RED, TL_GREEN, TL_AMBER};
    return color_of[selected];
#endif
}

static void blink_lights(TL_Color on_color)
{
    TL_Color color = blink_on ? on_color : TL_OFF;
    traffic_set(1, color);
    traffic_set(2, color);
}

static void show(void)
{
    char line[17];
    snprintf(line, sizeof line, "TUNE [%s] : %02us", light_name[selected], (unsigned)value[selected]);
    lcd_show_line(0, line);
    snprintf(line, sizeof line, "R:%02u G:%02u A:%02u",
             (unsigned)value[RED_IDX], (unsigned)value[GREEN_IDX], (unsigned)value[AMBER_IDX]);
    lcd_show_line(1, line);
    blink_lights(tune_color());
}

static void show_invalid(void)
{
#if USE_LCD
    lcd_show_line(1, "INVALID R<>G+A");
#else
    invalid_toggles = INVALID_TOGGLES;
    blink_on = 1;
    blink_lights(TL_RED);
    setTimer(TIMER_BLINK, INVALID_MS);
#endif
}

void fsm_tuning_enter(void)
{
    value[RED_IDX] = time_red;
    value[GREEN_IDX] = time_green;
    value[AMBER_IDX] = time_amber;
    selected = RED_IDX;
    blink_on = 1;
    invalid_toggles = 0;
    setTimer(TIMER_BLINK, BLINK_MS);
    show();
    button_clear_all();
}

void fsm_tuning_run(void)
{
    if (timer_flag[TIMER_BLINK]) {
        blink_on = !blink_on;
        if (invalid_toggles > 0) {
            invalid_toggles--;
            blink_lights(TL_RED);
            setTimer(TIMER_BLINK, invalid_toggles > 0 ? INVALID_MS : BLINK_MS);
        } else {
            blink_lights(tune_color());
            setTimer(TIMER_BLINK, BLINK_MS);
        }
    }
    if (isButtonPressed(BTN_SELECT)) {
        selected = (selected + 1) % 3;
        show();
    }
    uint8_t up = isButtonPressed(BTN_UP) | isButtonHold(BTN_UP);
    uint8_t down = isButtonPressed(BTN_DOWN) | isButtonHold(BTN_DOWN);
    if (up && value[selected] < VALUE_MAX) {
        value[selected]++;
        show();
    }
    if (down && value[selected] > VALUE_MIN) {
        value[selected]--;
        show();
    }
    if (isButtonPressed(BTN_MODE)) {
        if (value[RED_IDX] == value[GREEN_IDX] + value[AMBER_IDX]) {
            time_red = value[RED_IDX];
            time_green = value[GREEN_IDX];
            time_amber = value[AMBER_IDX];
            fsm_mode_switch(MODE_AUTO);
        } else {
            show_invalid();
        }
    }
}
