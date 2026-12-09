#ifndef GLOBAL_H
#define GLOBAL_H

#include <stdint.h>

#ifndef USE_LCD
#define USE_LCD 0
#endif

#define BTN_MODE   0
#define BTN_SELECT 1
#define BTN_UP     2
#define BTN_DOWN   3

typedef enum { MODE_AUTO, MODE_MANUAL, MODE_TUNING } Mode;
typedef enum { ST_R1_G2, ST_R1_A2, ST_G1_R2, ST_A1_R2 } RoadState;

extern Mode mode;
extern RoadState road_state;
extern uint32_t time_red;
extern uint32_t time_green;
extern uint32_t time_amber;

RoadState road_next(RoadState s);
uint32_t road_duration_ms(RoadState s);
char road_color_letter(uint8_t road, RoadState s);

#endif
