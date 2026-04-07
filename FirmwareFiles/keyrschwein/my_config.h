#pragma once

#include <stdbool.h>

#include "quantum.h"

#define MY_CONFIG_VERSION 2u
#define MY_CONFIG_LED_COUNT 3u
#define MY_CONFIG_LAYER_COUNT 4u
#define MY_CONFIG_POINTING_MODE_COUNT 3u
#define MY_CONFIG_DIVISOR_UI_MIN 1u
#define MY_CONFIG_DIVISOR_UI_MAX 100u
#define MY_CONFIG_DIVISOR_UI_STEP 10u
#define MY_CONFIG_INDICATOR_SOURCE_MAX IND_SNIPING_MODE

typedef enum {
    IND_NONE = 0,
    IND_SCROLL = 1,
    IND_CAPS = 2,
    IND_NUM = 3,
    IND_KANA = 4,
    IND_LAYER0 = 5,
    IND_LAYER1,
    IND_LAYER2,
    IND_LAYER3,
    IND_POINTER_MODE,
    IND_WHEEL_MODE,
    IND_SNIPING_MODE,
} my_indicator_source_t;

enum my_config_sensor_flags {
    MY_CONFIG_SENSOR_INVERT_X = 1u << 0,
    MY_CONFIG_SENSOR_INVERT_Y = 1u << 1,
    MY_CONFIG_WHEEL_NATURAL_SCROLL_X = 1u << 2,
    MY_CONFIG_WHEEL_NATURAL_SCROLL_Y = 1u << 3,
};

typedef struct __attribute__((packed)) {
    uint8_t version;
    uint8_t led_flags[MY_CONFIG_LED_COUNT];
    uint8_t indicator_source[MY_CONFIG_LED_COUNT];
    uint8_t layer_default_mode[MY_CONFIG_LAYER_COUNT];
    uint8_t mode_divisor[MY_CONFIG_POINTING_MODE_COUNT];
    uint8_t sensor_flags;
    uint8_t reserved;
} my_config_t;

extern my_config_t g_my_config;

void my_config_save(void);

#ifdef VIA_ENABLE
enum custom_value_id {
    // VIA 커스텀 값: LED 0/1/2 이펙트
    id_custom_led_flags_0 = 1,
    id_custom_led_flags_1 = 2,
    id_custom_led_flags_2 = 3,
    // VIA 커스텀 값: LED 0/1/2 인디케이터 선택
    id_custom_indicator_0 = 4,
    id_custom_indicator_1 = 5,
    id_custom_indicator_2 = 6,
    // VIA 커스텀 값: 레이어별 기본 트랙볼 모드
    id_custom_layer_mode_0 = 7,
    id_custom_layer_mode_1 = 8,
    id_custom_layer_mode_2 = 9,
    id_custom_layer_mode_3 = 10,
    // VIA 커스텀 값: 모드별 divisor UI 값
    id_custom_mode_divisor_pointer = 11,
    id_custom_mode_divisor_wheel = 12,
    id_custom_mode_divisor_sniping = 13,
    // VIA 커스텀 값: 센서 축 반전
    id_custom_sensor_invert_x = 14,
    id_custom_sensor_invert_y = 15,
    id_custom_wheel_natural_scroll_x = 16,
    id_custom_wheel_natural_scroll_y = 17,
};
#endif

// LED 인덱스 순서 사용: 0:B5, 1:B0, 2:B1
uint8_t my_config_get_led_flags(uint8_t idx);
void my_config_set_led_flags(uint8_t idx, uint8_t flags);

// 인디케이터 get/set
uint8_t my_config_get_indicator(uint8_t idx);
void my_config_set_indicator(uint8_t idx, uint8_t indicator);

uint8_t my_config_get_layer_default_mode(uint8_t layer);
void my_config_set_layer_default_mode(uint8_t layer, uint8_t mode);

uint8_t my_config_get_mode_divisor(uint8_t mode);
void my_config_set_mode_divisor(uint8_t mode, uint8_t value);

bool my_config_get_sensor_invert_x(void);
bool my_config_get_sensor_invert_y(void);
void my_config_set_sensor_invert_x(bool enabled);
void my_config_set_sensor_invert_y(bool enabled);
bool my_config_get_wheel_natural_scroll_x(void);
bool my_config_get_wheel_natural_scroll_y(void);
void my_config_set_wheel_natural_scroll_x(bool enabled);
void my_config_set_wheel_natural_scroll_y(bool enabled);
