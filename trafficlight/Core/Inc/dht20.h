#ifndef DHT20_H
#define DHT20_H

#include <stdint.h>

void dht20_init(void);
void dht20_start(void);
uint8_t dht20_read(void);
int32_t dht20_temperature_x10(void);
uint32_t dht20_humidity_x10(void);

#endif
