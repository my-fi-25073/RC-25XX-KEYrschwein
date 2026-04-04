#pragma once

#include "quantum.h"

#define MY_POINTING_REFERENCE_UI 35.0f
#define MY_POINTING_EFFECTIVE_UI_MAX 45.0f
#define MY_POINTING_POINTER_REFERENCE_DIVISOR 0.445f
#define MY_POINTING_WHEEL_REFERENCE_DIVISOR 12.0f

typedef enum {
    POINTING_MODE_POINTER = 0,
    POINTING_MODE_WHEEL,
    POINTING_MODE_SNIPING,
} my_pointing_mode_t;

typedef enum {
    SCROLL_CONSTRAINT_NONE = 0,
    SCROLL_CONSTRAINT_X,
    SCROLL_CONSTRAINT_Y,
} my_scroll_constraint_t;

void my_pointing_init(void);
report_mouse_t my_pointing_device_task(report_mouse_t mouse_report);
bool process_my_pointing_keycodes(uint16_t keycode, bool pressed);

my_pointing_mode_t my_pointing_get_effective_mode(void);
bool my_pointing_is_pointer_mode(void);
bool my_pointing_is_wheel_mode(void);
bool my_pointing_is_sniping_mode(void);
my_scroll_constraint_t my_pointing_get_scroll_constraint(void);
