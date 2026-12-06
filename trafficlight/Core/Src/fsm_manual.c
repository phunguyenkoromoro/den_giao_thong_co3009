#include "fsm_manual.h"
#include <stdio.h>
#include "fsm_mode.h"
#include "global.h"
#include "button.h"
#include "traffic_light.h"
#include "lcd.h"
#include "sensor_display.h"

static void show(void)
{
    char line[17];
    snprintf(line, sizeof line, "MANU R1:%c R2:%c",
             road_color_letter(1, road_state), road_color_letter(2, road_state));
    lcd_show_line(0, line);
}

void fsm_manual_enter(void)
{
    traffic_set_state(road_state);
    show();
    sensor_show_last();
    button_clear_all();
}

void fsm_manual_run(void)
{
    if (isButtonPressed(BTN_MODE)) {
        fsm_mode_switch(MODE_TUNING);
        return;
    }
    if (isButtonPressed(BTN_SELECT)) {
        road_state = road_next(road_state);
        traffic_set_state(road_state);
        show();
    }
}
