#pragma once

// #define HAL_USE_PWM TRUE
// Match to the data sheet & schematics
#define HAL_USE_SPI TRUE
#define SPI_USE_WAIT TRUE
#define SPI_SELECT_MODE SPI_SELECT_MODE_PAD

#include_next <halconf.h>
