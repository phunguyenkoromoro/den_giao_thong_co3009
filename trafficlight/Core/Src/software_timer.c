#include "software_timer.h"

uint8_t timer_flag[NO_OF_TIMERS];
static uint32_t timer_counter[NO_OF_TIMERS];

void setTimer(uint8_t index, uint32_t duration_ms)
{
    timer_counter[index] = duration_ms / TICK_MS;
    timer_flag[index] = 0;
}

uint32_t getTimerRemainingMs(uint8_t index)
{
    return timer_counter[index] * TICK_MS;
}

void timer_run(void)
{
    for (uint8_t i = 0; i < NO_OF_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] == 0) {
                timer_flag[i] = 1;
            }
        }
    }
}
