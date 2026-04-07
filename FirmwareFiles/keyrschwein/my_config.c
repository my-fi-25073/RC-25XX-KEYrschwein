// myfi: VIA/QMK 제어용 설정 저장/로드/제공
#include "my_config.h"

#include <string.h>

#include "eeprom.h"

#ifdef VIA_ENABLE
#    include "via.h"
#endif

#ifndef BIT
#    define BIT(n) (1u << (n))
#endif

my_config_t g_my_config;

static bool s_my_config_dirty = false;

static uint8_t clamp_idx(uint8_t idx) {
    return (idx < MY_CONFIG_LED_COUNT) ? idx : (MY_CONFIG_LED_COUNT - 1u);
}

static uint8_t clamp_layer(uint8_t layer) {
    return (layer < MY_CONFIG_LAYER_COUNT) ? layer : 0u;
}

static uint8_t clamp_mode(uint8_t mode) {
    return (mode < MY_CONFIG_POINTING_MODE_COUNT) ? mode : 0u;
}

static uint8_t clamp_divisor_ui(uint8_t value) {
    if (value < MY_CONFIG_DIVISOR_UI_MIN) return MY_CONFIG_DIVISOR_UI_MIN;
    if (value > MY_CONFIG_DIVISOR_UI_MAX) return MY_CONFIG_DIVISOR_UI_MAX;
    return value;
}

static uint32_t read_my_config_from_storage(my_config_t *config) {
#if defined(VIA_ENABLE) && (VIA_EEPROM_CUSTOM_CONFIG_SIZE > 0)
    return via_read_custom_config(config, 0, sizeof(*config));
#elif defined(EECONFIG_KB_DATA_SIZE) && (EECONFIG_KB_DATA_SIZE > 0)
    return eeconfig_read_kb_datablock(config, 0, sizeof(*config));
#else
    (void)config;
    return 0;
#endif
}

static uint32_t write_my_config_to_storage(const my_config_t *config) {
#if defined(VIA_ENABLE) && (VIA_EEPROM_CUSTOM_CONFIG_SIZE > 0)
    return via_update_custom_config(config, 0, sizeof(*config));
#elif defined(EECONFIG_KB_DATA_SIZE) && (EECONFIG_KB_DATA_SIZE > 0)
    return eeconfig_update_kb_datablock(config, 0, sizeof(*config));
#else
    (void)config;
    return 0;
#endif
}

static bool my_config_is_valid(const my_config_t *config) {
    return config->version == MY_CONFIG_VERSION;
}

static void my_config_apply_defaults(my_config_t *config) {
    memset(config, 0, sizeof(*config));

    config->version = MY_CONFIG_VERSION;

    // keymap.c 기본 효과: LED0: Edge+Invert(12), LED1: Edge(4), LED2: Hold+Invert(9)
    config->led_flags[0] = (uint8_t)(BIT(2) | BIT(3));
    config->led_flags[1] = (uint8_t)(BIT(2));
    config->led_flags[2] = (uint8_t)(BIT(0) | BIT(3));

    // 인디케이터 기본: LED0:none(effect only), LED1:caps, LED2:num
    config->indicator_source[0] = IND_NONE;
    config->indicator_source[1] = IND_CAPS;
    config->indicator_source[2] = IND_NUM;

    for (uint8_t layer = 0; layer < MY_CONFIG_LAYER_COUNT; layer++) {
        config->layer_default_mode[layer] = 0u;
    }

    // UI slider defaults: pointer/wheel baseline is now anchored at 78.
    config->mode_divisor[0] = 78u; // POINTER
    config->mode_divisor[1] = 78u; // WHEEL
    config->mode_divisor[2] = 45u; // SNIPING

    config->sensor_flags = 0u;
    config->reserved     = 0u;
}

static void my_config_mark_dirty_if_changed(const my_config_t *before) {
    if (memcmp(before, &g_my_config, sizeof(g_my_config)) != 0) {
        s_my_config_dirty = true;
    }
}

void my_config_save(void) {
    if (!s_my_config_dirty) {
        return;
    }

    write_my_config_to_storage(&g_my_config);
    s_my_config_dirty = false;
}

void eeconfig_init_kb(void) {
    my_config_apply_defaults(&g_my_config);
    write_my_config_to_storage(&g_my_config);
    s_my_config_dirty = false;
    eeconfig_init_user();
}

void matrix_init_kb(void) {
    read_my_config_from_storage(&g_my_config);
    if (!my_config_is_valid(&g_my_config)) {
        my_config_apply_defaults(&g_my_config);
        write_my_config_to_storage(&g_my_config);
    }
    s_my_config_dirty = false;
    matrix_init_user();
}

uint8_t my_config_get_led_flags(uint8_t idx) {
    return g_my_config.led_flags[clamp_idx(idx)];
}

void my_config_set_led_flags(uint8_t idx, uint8_t flags) {
    my_config_t before              = g_my_config;
    g_my_config.led_flags[clamp_idx(idx)] = flags;
    my_config_mark_dirty_if_changed(&before);
}

uint8_t my_config_get_indicator(uint8_t idx) {
    return g_my_config.indicator_source[clamp_idx(idx)];
}

void my_config_set_indicator(uint8_t idx, uint8_t indicator) {
    my_config_t before                     = g_my_config;
    if (indicator > MY_CONFIG_INDICATOR_SOURCE_MAX) {
        indicator = IND_NONE;
    }
    g_my_config.indicator_source[clamp_idx(idx)] = indicator;
    my_config_mark_dirty_if_changed(&before);
}

uint8_t my_config_get_layer_default_mode(uint8_t layer) {
    return g_my_config.layer_default_mode[clamp_layer(layer)];
}

void my_config_set_layer_default_mode(uint8_t layer, uint8_t mode) {
    my_config_t before = g_my_config;
    g_my_config.layer_default_mode[clamp_layer(layer)] = clamp_mode(mode);
    my_config_mark_dirty_if_changed(&before);
}

uint8_t my_config_get_mode_divisor(uint8_t mode) {
    return g_my_config.mode_divisor[clamp_mode(mode)];
}

void my_config_set_mode_divisor(uint8_t mode, uint8_t value) {
    my_config_t before = g_my_config;
    g_my_config.mode_divisor[clamp_mode(mode)] = clamp_divisor_ui(value);
    my_config_mark_dirty_if_changed(&before);
}

bool my_config_get_sensor_invert_x(void) {
    return (g_my_config.sensor_flags & MY_CONFIG_SENSOR_INVERT_X) != 0u;
}

bool my_config_get_sensor_invert_y(void) {
    return (g_my_config.sensor_flags & MY_CONFIG_SENSOR_INVERT_Y) != 0u;
}

bool my_config_get_wheel_natural_scroll_x(void) {
    return (g_my_config.sensor_flags & MY_CONFIG_WHEEL_NATURAL_SCROLL_X) != 0u;
}

bool my_config_get_wheel_natural_scroll_y(void) {
    return (g_my_config.sensor_flags & MY_CONFIG_WHEEL_NATURAL_SCROLL_Y) != 0u;
}

void my_config_set_sensor_invert_x(bool enabled) {
    my_config_t before = g_my_config;
    if (enabled) {
        g_my_config.sensor_flags |= MY_CONFIG_SENSOR_INVERT_X;
    } else {
        g_my_config.sensor_flags &= (uint8_t)~MY_CONFIG_SENSOR_INVERT_X;
    }
    my_config_mark_dirty_if_changed(&before);
}

void my_config_set_sensor_invert_y(bool enabled) {
    my_config_t before = g_my_config;
    if (enabled) {
        g_my_config.sensor_flags |= MY_CONFIG_SENSOR_INVERT_Y;
    } else {
        g_my_config.sensor_flags &= (uint8_t)~MY_CONFIG_SENSOR_INVERT_Y;
    }
    my_config_mark_dirty_if_changed(&before);
}

void my_config_set_wheel_natural_scroll_x(bool enabled) {
    my_config_t before = g_my_config;
    if (enabled) {
        g_my_config.sensor_flags |= MY_CONFIG_WHEEL_NATURAL_SCROLL_X;
    } else {
        g_my_config.sensor_flags &= (uint8_t)~MY_CONFIG_WHEEL_NATURAL_SCROLL_X;
    }
    my_config_mark_dirty_if_changed(&before);
}

void my_config_set_wheel_natural_scroll_y(bool enabled) {
    my_config_t before = g_my_config;
    if (enabled) {
        g_my_config.sensor_flags |= MY_CONFIG_WHEEL_NATURAL_SCROLL_Y;
    } else {
        g_my_config.sensor_flags &= (uint8_t)~MY_CONFIG_WHEEL_NATURAL_SCROLL_Y;
    }
    my_config_mark_dirty_if_changed(&before);
}

#ifdef VIA_ENABLE
static void custom_config_get_value(uint8_t *data) {
    uint8_t *value_id   = &(data[0]);
    uint8_t *value_data = &(data[1]);

    switch (*value_id) {
        case id_custom_led_flags_0:
            value_data[0] = my_config_get_led_flags(0);
            break;
        case id_custom_led_flags_1:
            value_data[0] = my_config_get_led_flags(1);
            break;
        case id_custom_led_flags_2:
            value_data[0] = my_config_get_led_flags(2);
            break;
        case id_custom_indicator_0:
            value_data[0] = my_config_get_indicator(0);
            break;
        case id_custom_indicator_1:
            value_data[0] = my_config_get_indicator(1);
            break;
        case id_custom_indicator_2:
            value_data[0] = my_config_get_indicator(2);
            break;
        case id_custom_layer_mode_0:
            value_data[0] = my_config_get_layer_default_mode(0);
            break;
        case id_custom_layer_mode_1:
            value_data[0] = my_config_get_layer_default_mode(1);
            break;
        case id_custom_layer_mode_2:
            value_data[0] = my_config_get_layer_default_mode(2);
            break;
        case id_custom_layer_mode_3:
            value_data[0] = my_config_get_layer_default_mode(3);
            break;
        case id_custom_mode_divisor_pointer:
            value_data[0] = my_config_get_mode_divisor(0);
            break;
        case id_custom_mode_divisor_wheel:
            value_data[0] = my_config_get_mode_divisor(1);
            break;
        case id_custom_mode_divisor_sniping:
            value_data[0] = my_config_get_mode_divisor(2);
            break;
        case id_custom_sensor_invert_x:
            value_data[0] = my_config_get_sensor_invert_x() ? 1u : 0u;
            break;
        case id_custom_sensor_invert_y:
            value_data[0] = my_config_get_sensor_invert_y() ? 1u : 0u;
            break;
        case id_custom_wheel_natural_scroll_x:
            value_data[0] = my_config_get_wheel_natural_scroll_x() ? 1u : 0u;
            break;
        case id_custom_wheel_natural_scroll_y:
            value_data[0] = my_config_get_wheel_natural_scroll_y() ? 1u : 0u;
            break;
        default:
            break;
    }
}

static void custom_config_set_value(uint8_t *data) {
    uint8_t *value_id   = &(data[0]);
    uint8_t *value_data = &(data[1]);

    switch (*value_id) {
        case id_custom_led_flags_0:
            my_config_set_led_flags(0, value_data[0]);
            break;
        case id_custom_led_flags_1:
            my_config_set_led_flags(1, value_data[0]);
            break;
        case id_custom_led_flags_2:
            my_config_set_led_flags(2, value_data[0]);
            break;
        case id_custom_indicator_0:
            my_config_set_indicator(0, value_data[0]);
            break;
        case id_custom_indicator_1:
            my_config_set_indicator(1, value_data[0]);
            break;
        case id_custom_indicator_2:
            my_config_set_indicator(2, value_data[0]);
            break;
        case id_custom_layer_mode_0:
            my_config_set_layer_default_mode(0, value_data[0]);
            break;
        case id_custom_layer_mode_1:
            my_config_set_layer_default_mode(1, value_data[0]);
            break;
        case id_custom_layer_mode_2:
            my_config_set_layer_default_mode(2, value_data[0]);
            break;
        case id_custom_layer_mode_3:
            my_config_set_layer_default_mode(3, value_data[0]);
            break;
        case id_custom_mode_divisor_pointer:
            my_config_set_mode_divisor(0, value_data[0]);
            break;
        case id_custom_mode_divisor_wheel:
            my_config_set_mode_divisor(1, value_data[0]);
            break;
        case id_custom_mode_divisor_sniping:
            my_config_set_mode_divisor(2, value_data[0]);
            break;
        case id_custom_sensor_invert_x:
            my_config_set_sensor_invert_x(value_data[0] != 0u);
            break;
        case id_custom_sensor_invert_y:
            my_config_set_sensor_invert_y(value_data[0] != 0u);
            break;
        case id_custom_wheel_natural_scroll_x:
            my_config_set_wheel_natural_scroll_x(value_data[0] != 0u);
            break;
        case id_custom_wheel_natural_scroll_y:
            my_config_set_wheel_natural_scroll_y(value_data[0] != 0u);
            break;
        default:
            break;
    }
}

void via_custom_value_command_kb(uint8_t *data, uint8_t length) {
    uint8_t *command_id        = &(data[0]);
    uint8_t *channel_id        = &(data[1]);
    uint8_t *value_id_and_data = &(data[2]);

    if (*channel_id != id_custom_channel) {
        *command_id = id_unhandled;
        return;
    }

    switch (*command_id) {
        case id_custom_set_value:
            custom_config_set_value(value_id_and_data);
            break;
        case id_custom_get_value:
            custom_config_get_value(value_id_and_data);
            break;
        case id_custom_save:
            my_config_save();
            break;
        default:
            *command_id = id_unhandled;
            break;
    }

    (void)length;
}
#endif
