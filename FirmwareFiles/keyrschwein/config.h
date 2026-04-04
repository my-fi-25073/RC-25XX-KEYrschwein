#pragma once

// LED Pins: A6, A7, B0
// A6 = ESC, A7 = SCROLL, B0 = CAPS
// TIM3 타이머 사용: A6 = TIM3_CH1, A7 = TIM3_CH2, B0 = TIM3_CH3

// // LED Indicators 설정
// #define LED_KANA_PIN A6
// #define LED_SCROLL_LOCK_PIN A7
// #define LED_CAPS_LOCK_PIN B0

// // LED가 켜질 때의 핀 상태 (1: HIGH, 0: LOW)
// #define LED_PIN_ON_STATE 1

/* 백라이트 설정 - 현재 비활성화 */
// #define BACKLIGHT_PIN A6
// #define BACKLIGHT_LEVELS 1

#define SPI_SCK_PAL_MODE 0
#define SPI_MISO_PAL_MODE 0
#define SPI_MOSI_PAL_MODE 0

#define PMW33XX_CS_PIN A4 // SPI CS pin.
#define SPI_SCK_PIN A5
#define SPI_MISO_PIN A6
#define SPI_MOSI_PIN A7

#define DYNAMIC_KEYMAP_LAYER_COUNT 4
#define VIA_EEPROM_CUSTOM_CONFIG_SIZE 32
#define EECONFIG_KB_DATA_SIZE VIA_EEPROM_CUSTOM_CONFIG_SIZE
#define VIA_FIRMWARE_VERSION 0x00000001


/* Optional. */
#define PMW33XX_CPI 800             // The CPI range is 100-12000, in increments of 100.
#define PMW33XX_CLOCK_SPEED 2000000 // Sets the clock speed that the sensor runs at. Defaults to 2000000
#define MOUSE_EXTENDED_REPORT       // Use -32767 to 32767, instead of just -127 to 127.
#define WHEEL_EXTENDED_REPORT       // Use -32767 to 32767, instead of just -127 to 127.

#define USB_POLLING_INTERVAL_MS 1

#define PMW33XX_SPI_DIVISOR 64
#define POINTING_DEVICE_TASK_THROTTLE_MS 2
#define POINTING_DEVICE_INVERT_Y
