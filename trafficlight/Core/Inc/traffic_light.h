#ifndef TRAFFIC_LIGHT_H
#define TRAFFIC_LIGHT_H

#include <stdint.h>
#include "global.h"

typedef enum { TL_RED, TL_GREEN, TL_AMBER, TL_OFF } TL_Color;

void traffic_set(uint8_t road, TL_Color color);
TL_Color traffic_get(uint8_t road);
void traffic_set_state(RoadState state);

#endif
