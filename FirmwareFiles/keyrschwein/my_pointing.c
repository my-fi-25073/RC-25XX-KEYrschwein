#include "my_pointing.h"

#include "my_config.h"
#include "my_keycode.h"

typedef struct {
    bool hold_wheel;
    bool toggle_wheel;
    bool hold_sniping;
    bool toggle_sniping;
    my_scroll_constraint_t constraint;
    my_pointing_mode_t last_mode;
} my_pointing_runtime_t;

static my_pointing_runtime_t s_runtime;
static float s_scroll_accumulated_h = 0.0f;
static float s_scroll_accumulated_v = 0.0f;
static float s_mouse_accumulated_x = 0.0f;
static float s_mouse_accumulated_y = 0.0f;

static void my_pointing_reset_accumulators(void) {
    s_scroll_accumulated_h = 0.0f;
    s_scroll_accumulated_v = 0.0f;
    s_mouse_accumulated_x  = 0.0f;
    s_mouse_accumulated_y  = 0.0f;
}

static uint8_t my_pointing_active_layer(void) {
    uint8_t layer = (uint8_t)get_highest_layer(layer_state);
    return (layer < MY_CONFIG_LAYER_COUNT) ? layer : 0u;
}

static float my_pointing_divisor_from_slider(uint8_t slider, float reference_divisor) {
    uint8_t clamped = slider;
    if (clamped < MY_CONFIG_DIVISOR_UI_MIN) clamped = MY_CONFIG_DIVISOR_UI_MIN;
    if (clamped > MY_CONFIG_DIVISOR_UI_MAX) clamped = MY_CONFIG_DIVISOR_UI_MAX;
    float legacy_slider = 1.0f + ((float)(clamped - MY_CONFIG_DIVISOR_UI_MIN) * (MY_POINTING_EFFECTIVE_UI_MAX - 1.0f) / (float)(MY_CONFIG_DIVISOR_UI_MAX - MY_CONFIG_DIVISOR_UI_MIN));
    return (reference_divisor * MY_POINTING_REFERENCE_UI) / legacy_slider;
}

static float my_pointing_get_mode_divisor(my_pointing_mode_t mode) {
    uint8_t slider = my_config_get_mode_divisor((uint8_t)mode);
    if (mode == POINTING_MODE_WHEEL) {
        return my_pointing_divisor_from_slider(slider, MY_POINTING_WHEEL_REFERENCE_DIVISOR);
    }
    return my_pointing_divisor_from_slider(slider, MY_POINTING_POINTER_REFERENCE_DIVISOR);
}

void my_pointing_init(void)
{
    s_runtime.hold_wheel     = false;
    s_runtime.toggle_wheel   = false;
    s_runtime.hold_sniping   = false;
    s_runtime.toggle_sniping = false;
    s_runtime.constraint     = SCROLL_CONSTRAINT_NONE;
    s_runtime.last_mode      = POINTING_MODE_POINTER;
    my_pointing_reset_accumulators();
}

my_pointing_mode_t my_pointing_get_effective_mode(void)
{
    if (s_runtime.hold_sniping) return POINTING_MODE_SNIPING;
    if (s_runtime.hold_wheel) return POINTING_MODE_WHEEL;
    if (s_runtime.toggle_sniping) return POINTING_MODE_SNIPING;
    if (s_runtime.toggle_wheel) return POINTING_MODE_WHEEL;
    uint8_t mode = my_config_get_layer_default_mode(my_pointing_active_layer());
    if (mode >= POINTING_MODE_SNIPING + 1) {
        mode = POINTING_MODE_POINTER;
    }
    return (my_pointing_mode_t)mode;
}

my_scroll_constraint_t my_pointing_get_scroll_constraint(void)
{
    return s_runtime.constraint;
}

report_mouse_t my_pointing_device_task(report_mouse_t mouse_report)
{
    int16_t raw_x = mouse_report.x;
    int16_t raw_y = mouse_report.y;

    if (my_config_get_sensor_invert_x()) raw_x = (int16_t)-raw_x;
    if (my_config_get_sensor_invert_y()) raw_y = (int16_t)-raw_y;

    my_pointing_mode_t mode = my_pointing_get_effective_mode();
    if (mode != s_runtime.last_mode)
    {
        my_pointing_reset_accumulators();
        s_runtime.last_mode = mode;
    }

    if (mode == POINTING_MODE_WHEEL)
    {
        float divisor = my_pointing_get_mode_divisor(mode);

        if (s_runtime.constraint == SCROLL_CONSTRAINT_X)
        {
            s_scroll_accumulated_h += (float)raw_x / divisor;
            mouse_report.h = (int16_t)s_scroll_accumulated_h;
            mouse_report.v = 0;
            s_scroll_accumulated_h -= (float)mouse_report.h;
            s_scroll_accumulated_v = 0.0f;
        }
        else if (s_runtime.constraint == SCROLL_CONSTRAINT_Y)
        {
            s_scroll_accumulated_v += (float)raw_y / divisor;
            mouse_report.h = 0;
            mouse_report.v = (int16_t)s_scroll_accumulated_v;
            s_scroll_accumulated_v -= (float)mouse_report.v;
            s_scroll_accumulated_h = 0.0f;
        }
        else
        {
            s_scroll_accumulated_h += (float)raw_x / divisor;
            s_scroll_accumulated_v += (float)raw_y / divisor;

            mouse_report.h = (int16_t)s_scroll_accumulated_h;
            mouse_report.v = (int16_t)s_scroll_accumulated_v;

            s_scroll_accumulated_h -= (float)mouse_report.h;
            s_scroll_accumulated_v -= (float)mouse_report.v;
        }

        if (my_config_get_wheel_natural_scroll())
        {
            mouse_report.h = (int16_t)-mouse_report.h;
            mouse_report.v = (int16_t)-mouse_report.v;
        }

        mouse_report.x = 0;
        mouse_report.y = 0;
    }
    else
    {
        float divisor = my_pointing_get_mode_divisor(mode);

        s_mouse_accumulated_x += (float)raw_x / divisor;
        s_mouse_accumulated_y += (float)raw_y / divisor;

        mouse_report.x = (int16_t)s_mouse_accumulated_x;
        mouse_report.y = (int16_t)s_mouse_accumulated_y;

        s_mouse_accumulated_x -= (float)mouse_report.x;
        s_mouse_accumulated_y -= (float)mouse_report.y;

        mouse_report.h = 0;
        mouse_report.v = 0;
    }

    return mouse_report;
}

bool process_my_pointing_keycodes(uint16_t keycode, bool pressed)
{
    switch (keycode)
    {
        case HLD_WHL:
            s_runtime.hold_wheel = pressed;
            return false;
        case HLD_SNI:
            s_runtime.hold_sniping = pressed;
            return false;
        case TOG_WHL:
            if (pressed)
            {
                s_runtime.toggle_wheel = !s_runtime.toggle_wheel;
                if (s_runtime.toggle_wheel)
                {
                    s_runtime.toggle_sniping = false;
                }
            }
            return false;
        case TOG_SNI:
            if (pressed)
            {
                s_runtime.toggle_sniping = !s_runtime.toggle_sniping;
                if (s_runtime.toggle_sniping)
                {
                    s_runtime.toggle_wheel = false;
                }
            }
            return false;
        case SET_PTR:
            if (pressed)
            {
                s_runtime.hold_wheel = false;
                s_runtime.toggle_wheel = false;
                s_runtime.hold_sniping = false;
                s_runtime.toggle_sniping = false;
                my_pointing_reset_accumulators();
            }
            return false;
        case DPI_UP:
            if (pressed)
            {
                my_pointing_mode_t mode = my_pointing_get_effective_mode();
                uint8_t divisor_ui = my_config_get_mode_divisor((uint8_t)mode);
                uint16_t next = (uint16_t)divisor_ui + MY_CONFIG_DIVISOR_UI_STEP;
                if (next > MY_CONFIG_DIVISOR_UI_MAX) next = MY_CONFIG_DIVISOR_UI_MAX;
                my_config_set_mode_divisor((uint8_t)mode, (uint8_t)next);
                my_config_save();
            }
            return false;
        case DPI_DN:
            if (pressed)
            {
                my_pointing_mode_t mode = my_pointing_get_effective_mode();
                uint8_t divisor_ui = my_config_get_mode_divisor((uint8_t)mode);
                int16_t next = (int16_t)divisor_ui - (int16_t)MY_CONFIG_DIVISOR_UI_STEP;
                if (next < MY_CONFIG_DIVISOR_UI_MIN) next = MY_CONFIG_DIVISOR_UI_MIN;
                my_config_set_mode_divisor((uint8_t)mode, (uint8_t)next);
                my_config_save();
            }
            return false;
        case CON_SCX:
            if (pressed)
            {
                s_runtime.constraint = (s_runtime.constraint == SCROLL_CONSTRAINT_X) ? SCROLL_CONSTRAINT_NONE : SCROLL_CONSTRAINT_X;
                my_pointing_reset_accumulators();
            }
            return false;
        case CON_SCY:
            if (pressed)
            {
                s_runtime.constraint = (s_runtime.constraint == SCROLL_CONSTRAINT_Y) ? SCROLL_CONSTRAINT_NONE : SCROLL_CONSTRAINT_Y;
                my_pointing_reset_accumulators();
            }
            return false;
        default:
            return true;
    }
}

bool my_pointing_is_pointer_mode(void)
{
    return my_pointing_get_effective_mode() == POINTING_MODE_POINTER;
}

bool my_pointing_is_wheel_mode(void)
{
    return my_pointing_get_effective_mode() == POINTING_MODE_WHEEL;
}

bool my_pointing_is_sniping_mode(void)
{
    return my_pointing_get_effective_mode() == POINTING_MODE_SNIPING;
}
