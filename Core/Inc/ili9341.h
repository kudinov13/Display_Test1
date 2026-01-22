#ifndef ILI9341_H
#define ILI9341_H

#include "main.h"
#include "stm32f4xx_hal.h"

// Цвета в формате RGB565
#define ILI9341_BLACK       0x0000
#define ILI9341_WHITE       0xFFFF
#define ILI9341_RED         0xF800
#define ILI9341_GREEN       0x07E0
#define ILI9341_BLUE        0x001F
#define ILI9341_YELLOW      0xFFE0
#define ILI9341_CYAN        0x07FF
#define ILI9341_MAGENTA     0xF81F

// Размеры дисплея
#define ILI9341_WIDTH  240
#define ILI9341_HEIGHT 320

// Функции драйвера
void ILI9341_SendCommand(uint8_t cmd);
void ILI9341_SendData(uint8_t data);
void ILI9341_SendData16(uint16_t data);
void ILI9341_Init(void);
void ILI9341_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void ILI9341_DrawFill(uint16_t color);
void ILI9341_DrawHLine(uint16_t x, uint16_t y, uint16_t length, uint16_t color);
void ILI9341_DrawVLine(uint16_t x, uint16_t y, uint16_t length, uint16_t color);
void ILI9341_DrawRectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color);
void ILI9341_DrawChar(uint16_t x, uint16_t y, char ch, uint16_t color, uint16_t bgcolor);
void ILI9341_DrawString(uint16_t x, uint16_t y, const char* str, uint16_t color, uint16_t bgcolor);

#endif /* ILI9341_H */