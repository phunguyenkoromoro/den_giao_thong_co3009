#include "dht20.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

#define DHT20_ADDR (0x38 << 1)

static int32_t temperature_x10;
static uint32_t humidity_x10;

static uint8_t crc8(const uint8_t *data, uint8_t length)
{
    uint8_t crc = 0xFF;
    for (uint8_t i = 0; i < length; i++) {
        crc ^= data[i];
        for (uint8_t bit = 0; bit < 8; bit++) {
            crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

void dht20_init(void)
{
    uint8_t status = 0;
    HAL_Delay(100);
    HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR, &status, 1, 10);
    if ((status & 0x18) != 0x18) {
        uint8_t cmd[3] = { 0xBE, 0x08, 0x00 };
        HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR, cmd, 3, 10);
        HAL_Delay(10);
    }
}

void dht20_start(void)
{
    uint8_t cmd[3] = { 0xAC, 0x33, 0x00 };
    HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDR, cmd, 3, 10);
}

uint8_t dht20_read(void)
{
    uint8_t d[7];
    if (HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDR, d, 7, 10) != HAL_OK) {
        return 0;
    }
    if ((d[0] & 0x80) || crc8(d, 6) != d[6]) {
        return 0;
    }
    uint32_t humidity_raw = ((uint32_t)d[1] << 12) | ((uint32_t)d[2] << 4) | (d[3] >> 4);
    uint32_t temperature_raw = ((uint32_t)(d[3] & 0x0F) << 16) | ((uint32_t)d[4] << 8) | d[5];
    humidity_x10 = (humidity_raw * 1000 + 524288) / 1048576;
    temperature_x10 = (int32_t)((temperature_raw * 2000 + 524288) / 1048576) - 500;
    return 1;
}

int32_t dht20_temperature_x10(void)
{
    return temperature_x10;
}

uint32_t dht20_humidity_x10(void)
{
    return humidity_x10;
}
