#ifndef HW_TEST_H
#define HW_TEST_H

#include <stdint.h>

extern volatile uint8_t hw_i2c_found[8];
extern volatile uint8_t hw_i2c_count;
extern volatile uint8_t hw_btn[5];
extern volatile uint8_t hw_btn_idle[5];
extern volatile char hw_msg[48];
extern volatile uint32_t hw_step;
extern volatile uint8_t hw_i2c_ok_cnt;
extern volatile uint8_t hw_i2c_busy_cnt;
extern volatile uint8_t hw_i2c_err_cnt;
extern volatile uint32_t hw_i2c_errcode;
extern volatile uint32_t hw_i2c_state;
extern volatile uint8_t hw_scl;
extern volatile uint8_t hw_sda;

extern volatile uint8_t hw_alt_found[8];
extern volatile uint8_t hw_alt_count;

extern volatile char hw_hit[8][24];
extern volatile char hw_idle[24][12];
extern volatile uint8_t hw_idle_count;
extern volatile uint8_t hw_hit_count;
extern volatile uint8_t hw_bb_pairs_done;

void hw_test_run(void);

#endif
