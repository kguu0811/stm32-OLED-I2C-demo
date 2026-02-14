#ifndef __SSD1306_H
#define __SSD1306_H

#include "stm32f4xx_hal.h"

void SSD1306_Init(I2C_HandleTypeDef *hi2c);
void SSD1306_Clear(void);
void SSD1306_UpdateScreen(void);
void SSD1306_DrawTriangle(void);

#endif
