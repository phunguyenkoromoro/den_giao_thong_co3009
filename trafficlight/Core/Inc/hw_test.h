#ifndef HW_TEST_H
#define HW_TEST_H

#include <stdint.h>

extern volatile uint8_t hw_i2c_found[8];
extern volatile uint8_t hw_i2c_count;
extern volatile uint8_t hw_btn[5];

void hw_test_run(void);

#endif
