#ifndef BUTTON_H
#define BUTTON_H

#include <stdint.h>

#define NO_OF_BUTTONS 4

void button_init(void);
void button_read(void);
void button_clear_all(void);
uint8_t isButtonPressed(uint8_t index);
uint8_t isButtonHold(uint8_t index);

#endif
