#pragma once
#include_next <mcuconf.h>
// #undef STM32_PWM_USE_TIM3
// #define STM32_PWM_USE_TIM3 TRUE

// Match to the data sheet & schematics
#undef SPI_DRIVER
#define SPI_DRIVER SPID1

#undef STM32_SPI_USE_SPI1
#define STM32_SPI_USE_SPI1 TRUE

#undef STM32_SPI_USE_SPI2
#define STM32_SPI_USE_SPI2 FALSE