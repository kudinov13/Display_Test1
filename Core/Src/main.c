#include "main.h"

// Простейшие inline функции для GPIO
static inline void gpio_set(GPIO_TypeDef* port, uint16_t pin) {
    port->BSRR = pin;
}

static inline void gpio_reset(GPIO_TypeDef* port, uint16_t pin) {
    port->BSRR = (pin << 16);
}

static inline void gpio_toggle(GPIO_TypeDef* port, uint16_t pin) {
    port->ODR ^= pin;
}

// Простая задержка
void delay_ms(uint32_t ms) {
    for(uint32_t i = 0; i < ms * 1000; i++) {
        __asm__("nop");
    }
}

// Простая инициализация SPI
void spi_init(void) {
    // Включаем тактирование
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    
    // Настраиваем пины PA5, PA7 как альтернативную функцию (SPI)
    GPIOA->MODER &= ~(GPIO_MODER_MODER5 | GPIO_MODER_MODER7);
    GPIOA->MODER |= (2 << GPIO_MODER_MODER5_Pos) | (2 << GPIO_MODER_MODER7_Pos);
    GPIOA->AFR[0] |= (5 << GPIO_AFRL_AFSEL5_Pos) | (5 << GPIO_AFRL_AFSEL7_Pos);
    GPIOA->OSPEEDR |= GPIO_OSPEEDER_OSPEEDR5 | GPIO_OSPEEDER_OSPEEDR7;
    
    // Настраиваем SPI1
    SPI1->CR1 = 0;
    SPI1->CR1 |= SPI_CR1_MSTR;  // Master mode
    SPI1->CR1 |= SPI_CR1_SSM | SPI_CR1_SSI; // Software NSS
    SPI1->CR1 |= SPI_CR1_BR_2; // Baud rate prescaler 64
    
    // Включаем SPI
    SPI1->CR1 |= SPI_CR1_SPE;
}

// Отправка байта через SPI
uint8_t spi_transfer(uint8_t data) {
    while(!(SPI1->SR & SPI_SR_TXE));
    SPI1->DR = data;
    while(!(SPI1->SR & SPI_SR_RXNE));
    return SPI1->DR;
}

// Функции для дисплея
void lcd_command(uint8_t cmd) {
    gpio_reset(LCD_DC_PORT, LCD_DC_PIN); // DC = 0 (command)
    gpio_reset(LCD_CS_PORT, LCD_CS_PIN); // CS = 0 (active)
    spi_transfer(cmd);
    gpio_set(LCD_CS_PORT, LCD_CS_PIN);   // CS = 1 (inactive)
}

void lcd_data(uint8_t data) {
    gpio_set(LCD_DC_PORT, LCD_DC_PIN);   // DC = 1 (data)
    gpio_reset(LCD_CS_PORT, LCD_CS_PIN); // CS = 0 (active)
    spi_transfer(data);
    gpio_set(LCD_CS_PORT, LCD_CS_PIN);   // CS = 1 (inactive)
}

void lcd_init(void) {
    // Настраиваем пины управления
    gpio_set(LCD_RESET_PORT, LCD_RESET_PIN);
    delay_ms(10);
    gpio_reset(LCD_RESET_PORT, LCD_RESET_PIN);
    delay_ms(100);
    gpio_set(LCD_RESET_PORT, LCD_RESET_PIN);
    delay_ms(100);
    
    // Включаем подсветку
    gpio_set(LCD_LED_PORT, LCD_LED_PIN);
    delay_ms(100);
    
    // Базовая инициализация дисплея
    lcd_command(0x01); // Software reset
    delay_ms(120);
    
    lcd_command(0x11); // Sleep out
    delay_ms(120);
    
    lcd_command(0x29); // Display on
    delay_ms(100);
}

int main(void) {
    // Включаем тактирование GPIOA
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    
    // Настраиваем пины как выходы
    GPIOA->MODER &= ~(GPIO_MODER_MODER1 | GPIO_MODER_MODER2 | 
                      GPIO_MODER_MODER3 | GPIO_MODER_MODER4 | 
                      GPIO_MODER_MODER5);
    GPIOA->MODER |= (1 << GPIO_MODER_MODER1_Pos) |  // PA1 - LED
                    (1 << GPIO_MODER_MODER2_Pos) |  // PA2 - RESET
                    (1 << GPIO_MODER_MODER3_Pos) |  // PA3 - DC
                    (1 << GPIO_MODER_MODER4_Pos) |  // PA4 - CS
                    (1 << GPIO_MODER_MODER5_Pos);   // PA5 - Board LED
    
    // Инициализация SPI
    spi_init();
    
    // Тест светодиода
    for(int i = 0; i < 10; i++) {
        gpio_toggle(BOARD_LED_PORT, BOARD_LED_PIN);
        delay_ms(100);
    }
    
    // Инициализация дисплея
    lcd_init();
    
    // Простой тест - отправляем команду
    lcd_command(0x2A); // Column address set
    lcd_data(0);
    lcd_data(0);
    lcd_data(0);
    lcd_data(239);
    
    lcd_command(0x2B); // Row address set
    lcd_data(0);
    lcd_data(0);
    lcd_data(1);
    lcd_data(63); // 319 = 0x13F
    
    lcd_command(0x2C); // Memory write
    
    // Заполняем красным
    gpio_set(LCD_DC_PORT, LCD_DC_PIN);
    gpio_reset(LCD_CS_PORT, LCD_CS_PIN);
    for(int i = 0; i < 1000; i++) {
        spi_transfer(0xF8); // Красный цвет (RGB565)
        spi_transfer(0x00);
    }
    gpio_set(LCD_CS_PORT, LCD_CS_PIN);
    
    while(1) {
        // Мигаем светодиодом
        gpio_toggle(BOARD_LED_PORT, BOARD_LED_PIN);
        delay_ms(500);
    }
}

void Error_Handler(void) {
    while(1) {
        gpio_toggle(BOARD_LED_PORT, BOARD_LED_PIN);
        delay_ms(100);
    }
}