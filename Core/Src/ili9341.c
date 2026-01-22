#include "ili9341.h"
#include "main.h"
#include "spi.h"
#include "gpio.h"

// Простой шрифт 5x7 (встроенный, без отдельного файла)
static const uint8_t font5x7[] = {
    // ASCII 32-127
    0x00, 0x00, 0x00, 0x00, 0x00, // Space
    0x00, 0x00, 0x5F, 0x00, 0x00, // !
    0x00, 0x07, 0x00, 0x07, 0x00, // "
    0x14, 0x7F, 0x14, 0x7F, 0x14, // #
    0x24, 0x2A, 0x7F, 0x2A, 0x12, // $
    0x23, 0x13, 0x08, 0x64, 0x62, // %
    0x36, 0x49, 0x55, 0x22, 0x50, // &
    0x00, 0x05, 0x03, 0x00, 0x00, // '
    0x00, 0x1C, 0x22, 0x41, 0x00, // (
    0x00, 0x41, 0x22, 0x1C, 0x00, // )
    0x08, 0x2A, 0x1C, 0x2A, 0x08, // *
    0x08, 0x08, 0x3E, 0x08, 0x08, // +
    0x00, 0x50, 0x30, 0x00, 0x00, // ,
    0x08, 0x08, 0x08, 0x08, 0x08, // -
    0x00, 0x60, 0x60, 0x00, 0x00, // .
    0x20, 0x10, 0x08, 0x04, 0x02, // /
    0x3E, 0x51, 0x49, 0x45, 0x3E, // 0
    0x00, 0x42, 0x7F, 0x40, 0x00, // 1
    0x42, 0x61, 0x51, 0x49, 0x46, // 2
    0x21, 0x41, 0x45, 0x4B, 0x31, // 3
    0x18, 0x14, 0x12, 0x7F, 0x10, // 4
    0x27, 0x45, 0x45, 0x45, 0x39, // 5
    0x3C, 0x4A, 0x49, 0x49, 0x30, // 6
    0x01, 0x71, 0x09, 0x05, 0x03, // 7
    0x36, 0x49, 0x49, 0x49, 0x36, // 8
    0x06, 0x49, 0x49, 0x29, 0x1E, // 9
    0x00, 0x36, 0x36, 0x00, 0x00, // :
    0x00, 0x56, 0x36, 0x00, 0x00, // ;
    0x00, 0x08, 0x14, 0x22, 0x41, // <
    0x14, 0x14, 0x14, 0x14, 0x14, // =
    0x41, 0x22, 0x14, 0x08, 0x00, // >
    0x02, 0x01, 0x51, 0x09, 0x06, // ?
    0x32, 0x49, 0x79, 0x41, 0x3E, // @
    0x7E, 0x11, 0x11, 0x11, 0x7E, // A
    0x7F, 0x49, 0x49, 0x49, 0x36, // B
    0x3E, 0x41, 0x41, 0x41, 0x22, // C
    0x7F, 0x41, 0x41, 0x22, 0x1C, // D
    0x7F, 0x49, 0x49, 0x49, 0x41, // E
    0x7F, 0x09, 0x09, 0x01, 0x01, // F
    0x3E, 0x41, 0x41, 0x51, 0x32, // G
    0x7F, 0x08, 0x08, 0x08, 0x7F, // H
    0x00, 0x41, 0x7F, 0x41, 0x00, // I
    0x20, 0x40, 0x41, 0x3F, 0x01, // J
    0x7F, 0x08, 0x14, 0x22, 0x41, // K
    0x7F, 0x40, 0x40, 0x40, 0x40, // L
    0x7F, 0x02, 0x04, 0x02, 0x7F, // M
    0x7F, 0x04, 0x08, 0x10, 0x7F, // N
    0x3E, 0x41, 0x41, 0x41, 0x3E, // O
    0x7F, 0x09, 0x09, 0x09, 0x06, // P
    0x3E, 0x41, 0x51, 0x21, 0x5E, // Q
    0x7F, 0x09, 0x19, 0x29, 0x46, // R
    0x46, 0x49, 0x49, 0x49, 0x31, // S
    0x01, 0x01, 0x7F, 0x01, 0x01, // T
    0x3F, 0x40, 0x40, 0x40, 0x3F, // U
    0x1F, 0x20, 0x40, 0x20, 0x1F, // V
    0x7F, 0x20, 0x18, 0x20, 0x7F, // W
    0x63, 0x14, 0x08, 0x14, 0x63, // X
    0x03, 0x04, 0x78, 0x04, 0x03, // Y
    0x61, 0x51, 0x49, 0x45, 0x43, // Z
};

// Отправка команды
void ILI9341_SendCommand(uint8_t cmd) {
    HAL_GPIO_WritePin(DC_GPIO_Port, DC_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);
}

// Отправка данных (8-bit)
void ILI9341_SendData(uint8_t data) {
    HAL_GPIO_WritePin(DC_GPIO_Port, DC_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, &data, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);
}

// Отправка данных (16-bit)
void ILI9341_SendData16(uint16_t data) {
    uint8_t buffer[2];
    buffer[0] = data >> 8;
    buffer[1] = data & 0xFF;
    
    HAL_GPIO_WritePin(DC_GPIO_Port, DC_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, buffer, 2, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);
}

// Инициализация дисплея
void ILI9341_Init(void) {
    // Сброс дисплея
    HAL_GPIO_WritePin(RESET_GPIO_Port, RESET_Pin, GPIO_PIN_SET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(RESET_GPIO_Port, RESET_Pin, GPIO_PIN_RESET);
    HAL_Delay(100);
    HAL_GPIO_WritePin(RESET_GPIO_Port, RESET_Pin, GPIO_PIN_SET);
    HAL_Delay(100);
    
    // Последовательность инициализации ILI9341
    ILI9341_SendCommand(0x01); // Software reset
    HAL_Delay(120);
    
    ILI9341_SendCommand(0xCF);
    ILI9341_SendData(0x00);
    ILI9341_SendData(0xC1);
    ILI9341_SendData(0x30);
    
    ILI9341_SendCommand(0xED);
    ILI9341_SendData(0x64);
    ILI9341_SendData(0x03);
    ILI9341_SendData(0x12);
    ILI9341_SendData(0x81);
    
    ILI9341_SendCommand(0xE8);
    ILI9341_SendData(0x85);
    ILI9341_SendData(0x00);
    ILI9341_SendData(0x78);
    
    ILI9341_SendCommand(0xCB);
    ILI9341_SendData(0x39);
    ILI9341_SendData(0x2C);
    ILI9341_SendData(0x00);
    ILI9341_SendData(0x34);
    ILI9341_SendData(0x02);
    
    ILI9341_SendCommand(0xF7);
    ILI9341_SendData(0x20);
    
    ILI9341_SendCommand(0xEA);
    ILI9341_SendData(0x00);
    ILI9341_SendData(0x00);
    
    ILI9341_SendCommand(0xC0);
    ILI9341_SendData(0x1B);
    
    ILI9341_SendCommand(0xC1);
    ILI9341_SendData(0x01);
    
    ILI9341_SendCommand(0xC5);
    ILI9341_SendData(0x30);
    ILI9341_SendData(0x30);
    
    ILI9341_SendCommand(0xC7);
    ILI9341_SendData(0xB7);
    
    ILI9341_SendCommand(0x36);
    ILI9341_SendData(0x48);
    
    ILI9341_SendCommand(0x3A);
    ILI9341_SendData(0x55);
    
    ILI9341_SendCommand(0xB1);
    ILI9341_SendData(0x00);
    ILI9341_SendData(0x1B);
    
    ILI9341_SendCommand(0xB6);
    ILI9341_SendData(0x0A);
    ILI9341_SendData(0xA2);
    
    ILI9341_SendCommand(0xF6);
    ILI9341_SendData(0x01);
    ILI9341_SendData(0x30);
    
    ILI9341_SendCommand(0xF2);
    ILI9341_SendData(0x00);
    
    ILI9341_SendCommand(0x26);
    ILI9341_SendData(0x01);
    
    // Positive gamma correction
    ILI9341_SendCommand(0xE0);
    ILI9341_SendData(0x0F);
    ILI9341_SendData(0x31);
    ILI9341_SendData(0x2B);
    ILI9341_SendData(0x0C);
    ILI9341_SendData(0x0E);
    ILI9341_SendData(0x08);
    ILI9341_SendData(0x4E);
    ILI9341_SendData(0xF1);
    ILI9341_SendData(0x37);
    ILI9341_SendData(0x07);
    ILI9341_SendData(0x10);
    ILI9341_SendData(0x03);
    ILI9341_SendData(0x0E);
    ILI9341_SendData(0x09);
    ILI9341_SendData(0x00);
    
    // Negative gamma correction
    ILI9341_SendCommand(0xE1);
    ILI9341_SendData(0x00);
    ILI9341_SendData(0x0E);
    ILI9341_SendData(0x14);
    ILI9341_SendData(0x03);
    ILI9341_SendData(0x11);
    ILI9341_SendData(0x07);
    ILI9341_SendData(0x31);
    ILI9341_SendData(0xC1);
    ILI9341_SendData(0x48);
    ILI9341_SendData(0x08);
    ILI9341_SendData(0x0F);
    ILI9341_SendData(0x0C);
    ILI9341_SendData(0x31);
    ILI9341_SendData(0x36);
    ILI9341_SendData(0x0F);
    
    ILI9341_SendCommand(0x11);
    HAL_Delay(120);
    
    ILI9341_SendCommand(0x29);
    HAL_Delay(100);
}

// Установка окна для рисования
static void ILI9341_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
    ILI9341_SendCommand(0x2A);
    ILI9341_SendData16(x0);
    ILI9341_SendData16(x1);
    
    ILI9341_SendCommand(0x2B);
    ILI9341_SendData16(y0);
    ILI9341_SendData16(y1);
    
    ILI9341_SendCommand(0x2C);
}

// Заливка экрана цветом
void ILI9341_DrawFill(uint16_t color) {
    uint8_t buffer[2];
    buffer[0] = color >> 8;
    buffer[1] = color & 0xFF;
    
    ILI9341_SetWindow(0, 0, ILI9341_WIDTH - 1, ILI9341_HEIGHT - 1);
    
    HAL_GPIO_WritePin(DC_GPIO_Port, DC_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);
    
    for(uint32_t i = 0; i < ILI9341_WIDTH * ILI9341_HEIGHT; i++) {
        HAL_SPI_Transmit(&hspi1, buffer, 2, HAL_MAX_DELAY);
    }
    
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);
}

// Рисование пикселя
void ILI9341_DrawPixel(uint16_t x, uint16_t y, uint16_t color) {
    if(x >= ILI9341_WIDTH || y >= ILI9341_HEIGHT) return;
    
    ILI9341_SetWindow(x, y, x, y);
    ILI9341_SendData16(color);
}

// Рисование линии по горизонтали
void ILI9341_DrawHLine(uint16_t x, uint16_t y, uint16_t length, uint16_t color) {
    if(y >= ILI9341_HEIGHT || x + length > ILI9341_WIDTH) return;
    
    uint8_t buffer[2];
    buffer[0] = color >> 8;
    buffer[1] = color & 0xFF;
    
    ILI9341_SetWindow(x, y, x + length - 1, y);
    
    HAL_GPIO_WritePin(DC_GPIO_Port, DC_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);
    
    for(uint16_t i = 0; i < length; i++) {
        HAL_SPI_Transmit(&hspi1, buffer, 2, HAL_MAX_DELAY);
    }
    
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);
}

// Рисование линии по вертикали
void ILI9341_DrawVLine(uint16_t x, uint16_t y, uint16_t length, uint16_t color) {
    if(x >= ILI9341_WIDTH || y + length > ILI9341_HEIGHT) return;
    
    uint8_t buffer[2];
    buffer[0] = color >> 8;
    buffer[1] = color & 0xFF;
    
    ILI9341_SetWindow(x, y, x, y + length - 1);
    
    HAL_GPIO_WritePin(DC_GPIO_Port, DC_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_RESET);
    
    for(uint16_t i = 0; i < length; i++) {
        HAL_SPI_Transmit(&hspi1, buffer, 2, HAL_MAX_DELAY);
    }
    
    HAL_GPIO_WritePin(CS_GPIO_Port, CS_Pin, GPIO_PIN_SET);
}

// Рисование прямоугольника
void ILI9341_DrawRectangle(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color) {
    // Верхняя линия
    ILI9341_DrawHLine(x, y, width, color);
    // Нижняя линия
    ILI9341_DrawHLine(x, y + height - 1, width, color);
    // Левая линия
    ILI9341_DrawVLine(x, y, height, color);
    // Правая линия
    ILI9341_DrawVLine(x + width - 1, y, height, color);
}

// Простой вывод символа (базовый вариант)
void ILI9341_DrawChar(uint16_t x, uint16_t y, char ch, uint16_t color, uint16_t bgcolor) {
    // Если символ вне диапазона ASCII, рисуем квадрат
    if(ch < 32 || ch > 127) {
        ILI9341_DrawRectangle(x, y, 8, 16, color);
        return;
    }
    
    // Получаем указатель на символ в шрифте
    const uint8_t* font_ptr = &font5x7[(ch - 32) * 5];
    
    // Рисуем каждый пиксель символа
    for(uint8_t row = 0; row < 7; row++) {
        uint8_t line = font_ptr[0];
        for(uint8_t col = 0; col < 5; col++) {
            if(line & 0x01) {
                ILI9341_DrawPixel(x + col, y + row, color);
            } else if(bgcolor != color) {
                ILI9341_DrawPixel(x + col, y + row, bgcolor);
            }
            line >>= 1;
        }
        x += 5;
    }
}

// Вывод строки
void ILI9341_DrawString(uint16_t x, uint16_t y, const char* str, uint16_t color, uint16_t bgcolor) {
    while(*str) {
        ILI9341_DrawChar(x, y, *str, color, bgcolor);
        x += 6; // Ширина символа + отступ
        str++;
    }
}