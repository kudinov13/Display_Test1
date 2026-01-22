#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
 extern "C" {
#endif

#include <stdint.h>
#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"

void Error_Handler(void);

// Пины для дисплея
#define LCD_CS_PIN      GPIO_PIN_4
#define LCD_CS_PORT     GPIOA
#define LCD_DC_PIN      GPIO_PIN_3
#define LCD_DC_PORT     GPIOA
#define LCD_RESET_PIN   GPIO_PIN_2
#define LCD_RESET_PORT  GPIOA
#define LCD_LED_PIN     GPIO_PIN_1
#define LCD_LED_PORT    GPIOA
#define BOARD_LED_PIN   GPIO_PIN_5
#define BOARD_LED_PORT  GPIOA

// Цвета для дисплея
#define COLOR_BLACK     0x0000
#define COLOR_WHITE     0xFFFF
#define COLOR_RED       0xF800
#define COLOR_GREEN     0x07E0
#define COLOR_BLUE      0x001F
#define COLOR_YELLOW    0xFFE0
#define COLOR_CYAN      0x07FF
#define COLOR_MAGENTA   0xF81F

// Прототип функции
void SystemClock_Config(void);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */