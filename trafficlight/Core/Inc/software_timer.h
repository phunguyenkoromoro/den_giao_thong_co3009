#ifndef SOFTWARE_TIMER_H
#define SOFTWARE_TIMER_H

#include <stdint.h>

#define TICK_MS       10
#define NO_OF_TIMERS  2
#define TIMER_TRAFFIC 0
#define TIMER_BLINK   1

extern uint8_t timer_flag[NO_OF_TIMERS];

void setTimer(uint8_t index, uint32_t duration_ms);
uint32_t getTimerRemainingMs(uint8_t index);
void timer_run(void);

#endif
