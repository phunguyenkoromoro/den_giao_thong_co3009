#include "lcd.h"
#include "main.h"
#include "global.h"

extern I2C_HandleTypeDef hi2c1;

#define LCD_ADDR      (0x21 << 1)
#define LCD_BACKLIGHT 0x08
#define LCD_EN        0x04
#define LCD_RS        0x01
#define LCD_COLUMNS   16

static void lcd_nibble(uint8_t nibble)
{
    uint8_t data = (uint8_t)(nibble << 4) | LCD_BACKLIGHT;
    uint8_t buf[2] = { data | LCD_EN, data };
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, buf, 2, 10);
}

static void lcd_byte(uint8_t value, uint8_t rs)
{
    uint8_t hi = (value & 0xF0) | LCD_BACKLIGHT | rs;
    uint8_t lo = (uint8_t)(value << 4) | LCD_BACKLIGHT | rs;
    uint8_t buf[4] = { hi | LCD_EN, hi, lo | LCD_EN, lo };
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, buf, 4, 10);
}

void lcd_init(void)
{
#if !USE_LCD
    return;
#endif
    HAL_Delay(50);
    lcd_nibble(0x03);
    HAL_Delay(5);
    lcd_nibble(0x03);
    HAL_Delay(1);
    lcd_nibble(0x03);
    HAL_Delay(1);
    lcd_nibble(0x02);
    HAL_Delay(1);
    lcd_byte(0x28, 0);
    lcd_byte(0x0C, 0);
    lcd_byte(0x06, 0);
    lcd_clear();
}

void lcd_clear(void)
{
#if !USE_LCD
    return;
#endif
    lcd_byte(0x01, 0);
    HAL_Delay(2);
}

void lcd_show_line(uint8_t row, const char *text)
{
#if !USE_LCD
    (void)row;
    (void)text;
    return;
#endif
    lcd_byte(row == 0 ? 0x80 : 0xC0, 0);
    uint8_t i = 0;
    for (; i < LCD_COLUMNS && text[i] != '\0'; i++) {
        lcd_byte((uint8_t)text[i], LCD_RS);
    }
    for (; i < LCD_COLUMNS; i++) {
        lcd_byte(' ', LCD_RS);
    }
}
