#include "sensor_display.h"
#include <stdio.h>
#include <stdlib.h>
#include "dht20.h"
#include "global.h"
#include "lcd.h"
#include "scheduler.h"

#define MEASURE_DELAY_TICKS 10

static char last_line[24] = "T:--.-C H:--.-%";

void sensor_show_last(void)
{
    if (mode != MODE_TUNING) {
        lcd_show_line(1, last_line);
    }
}

static void sensor_read(void)
{
    if (!dht20_read()) {
        return;
    }
    int32_t t = dht20_temperature_x10();
    uint32_t h = dht20_humidity_x10();
    int t_whole = (int)(t / 10) % 100;
    int t_frac = (int)(labs((long)(t % 10)) % 10);
    unsigned h_whole = (unsigned)(h / 10) % 1000;
    unsigned h_frac = (unsigned)(h % 10);
    snprintf(last_line, sizeof last_line, "T:%d.%dC H:%u.%u%%", t_whole, t_frac, h_whole, h_frac);
    sensor_show_last();
}

void sensor_update(void)
{
#if !USE_LCD
    return;
#endif
    dht20_start();
    SCH_Add_Task(sensor_read, MEASURE_DELAY_TICKS, 0);
}
