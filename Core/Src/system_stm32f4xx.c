#include "stm32f4xx.h"

uint32_t SystemCoreClock = 16000000;

void SystemInit(void) {
    // Включаем FPU
    #if (__FPU_PRESENT == 1) && (__FPU_USED == 1)
    SCB->CPACR |= ((3UL << 10*2)|(3UL << 11*2));
    #endif
    
    // Сбрасываем настройки тактирования
    RCC->CR |= RCC_CR_HSION;
    while(!(RCC->CR & RCC_CR_HSIRDY));
    
    RCC->CFGR = 0;
    RCC->CR &= ~RCC_CR_PLLON;
    while(RCC->CR & RCC_CR_PLLRDY);
    
    RCC->PLLCFGR = 0x24003010;
    
    // Устанавливаем таблицу векторов во Flash
    SCB->VTOR = FLASH_BASE;
}

void SystemCoreClockUpdate(void) {
    SystemCoreClock = 16000000;
}