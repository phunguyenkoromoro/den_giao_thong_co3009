#include "global.h"

Mode mode = MODE_AUTO;
RoadState road_state = ST_R1_G2;
uint32_t time_red = 5;
uint32_t time_green = 3;
uint32_t time_amber = 2;

RoadState road_next(RoadState s)
{
    return (RoadState)((s + 1) % 4);
}

uint32_t road_duration_ms(RoadState s)
{
    uint32_t seconds = (s == ST_R1_A2 || s == ST_A1_R2) ? time_amber : time_green;
    return seconds * 1000;
}

char road_color_letter(uint8_t road, RoadState s)
{
    static const char letter[4][2] = {
        [ST_R1_G2] = {'R', 'G'},
        [ST_R1_A2] = {'R', 'A'},
        [ST_G1_R2] = {'G', 'R'},
        [ST_A1_R2] = {'A', 'R'},
    };
    return letter[s][road - 1];
}
