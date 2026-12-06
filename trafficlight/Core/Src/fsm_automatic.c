#include "fsm_automatic.h"
#include <stdio.h>
#include <string.h>
#include "fsm_mode.h"
#include "global.h"
#include "button.h"
#include "software_timer.h"
#include "traffic_light.h"
#include "lcd.h"
#include "sensor_display.h"

static char shown[17];

static void show(void)
{
    uint32_t left = (getTimerRemainingMs(TIMER_TRAFFIC) + 999) / 1000;
    uint32_t red_extra = (road_state == ST_R1_G2 || road_state == ST_G1_R2) ? time_amber : 0;
    char c1 = road_color_letter(1, road_state);
    char c2 = road_color_letter(2, road_state);
    unsigned t1 = (unsigned)(left + (c1 == 'R' ? red_extra : 0)) % 100;
    unsigned t2 = (unsigned)(left + (c2 == 'R' ? red_extra : 0)) % 100;
    char line[17];
    snprintf(line, sizeof line, "AUTO %c1:%02u %c2:%02u", c1, t1, c2, t2);
    if (strcmp(line, shown) != 0) {
        lcd_show_line(0, line);
        strcpy(shown, line);
    }
}

void fsm_automatic_enter(void)
{
    road_state = ST_R1_G2;
    traffic_set_state(road_state);
    setTimer(TIMER_TRAFFIC, road_duration_ms(road_state));
    shown[0] = '\0';
    show();
    sensor_show_last();
    button_clear_all();
}

void fsm_automatic_run(void)
{
    if (isButtonPressed(BTN_MODE)) {
        fsm_mode_switch(MODE_MANUAL);
        return;
    }
    if (timer_flag[TIMER_TRAFFIC]) {
        road_state = road_next(road_state);
        traffic_set_state(road_state);
        setTimer(TIMER_TRAFFIC, road_duration_ms(road_state));
    }
    show();
}
