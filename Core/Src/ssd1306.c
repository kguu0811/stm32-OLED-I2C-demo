#include "ssd1306.h"
#include <string.h>

#define SSD1306_ADDR (0x3C << 1)

static I2C_HandleTypeDef *ssd1306_i2c;
static uint8_t buffer[1024]; // 128 x 64 / 8

static void SSD1306_WriteCommand(uint8_t cmd)
{
    uint8_t data[2];
    data[0] = 0x00;
    data[1] = cmd;
    HAL_I2C_Master_Transmit(ssd1306_i2c, SSD1306_ADDR, data, 2, 100);
}

static void SSD1306_WriteData(uint8_t *data, uint16_t size)
{
    uint8_t temp[129];
    temp[0] = 0x40;

    for(uint8_t page = 0; page < 8; page++)
    {
        SSD1306_WriteCommand(0xB0 + page);
        SSD1306_WriteCommand(0x00);
        SSD1306_WriteCommand(0x10);

        memcpy(&temp[1], &buffer[page * 128], 128);
        HAL_I2C_Master_Transmit(ssd1306_i2c, SSD1306_ADDR, temp, 129, 100);
    }
}

void SSD1306_Init(I2C_HandleTypeDef *hi2c)
{
    ssd1306_i2c = hi2c;
    HAL_Delay(100);

    SSD1306_WriteCommand(0xAE);
    SSD1306_WriteCommand(0x20);
    SSD1306_WriteCommand(0x00);
    SSD1306_WriteCommand(0xB0);
    SSD1306_WriteCommand(0xC8);
    SSD1306_WriteCommand(0x00);
    SSD1306_WriteCommand(0x10);
    SSD1306_WriteCommand(0x40);
    SSD1306_WriteCommand(0x81);
    SSD1306_WriteCommand(0xFF);
    SSD1306_WriteCommand(0xA1);
    SSD1306_WriteCommand(0xA6);
    SSD1306_WriteCommand(0xA8);
    SSD1306_WriteCommand(0x3F);
    SSD1306_WriteCommand(0xD3);
    SSD1306_WriteCommand(0x00);
    SSD1306_WriteCommand(0xD5);
    SSD1306_WriteCommand(0xF0);
    SSD1306_WriteCommand(0xD9);
    SSD1306_WriteCommand(0x22);
    SSD1306_WriteCommand(0xDA);
    SSD1306_WriteCommand(0x12);
    SSD1306_WriteCommand(0xDB);
    SSD1306_WriteCommand(0x20);
    SSD1306_WriteCommand(0x8D);
    SSD1306_WriteCommand(0x14);
    SSD1306_WriteCommand(0xAF);
}

void SSD1306_Clear(void)
{
    memset(buffer, 0x00, sizeof(buffer));
}

void SSD1306_DrawPixel(uint8_t x, uint8_t y)
{
    if(x >= 128 || y >= 64) return;

    buffer[x + (y / 8) * 128] |= (1 << (y % 8));
}

void SSD1306_UpdateScreen(void)
{
    SSD1306_WriteData(buffer, 1024);
}

void SSD1306_DrawTriangle(void)
{
    SSD1306_Clear();

    int centerX = 64;
    int topY = 20;
    int bottomY = 44;

    // Filled triangle
    for(int y = topY; y <= bottomY; y++)
    {
        int halfWidth = (y - topY);
        for(int x = centerX - halfWidth; x <= centerX + halfWidth; x++)
        {
            SSD1306_DrawPixel(x, y);
        }
    }

    SSD1306_UpdateScreen();
}
