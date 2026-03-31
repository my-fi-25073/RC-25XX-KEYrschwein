#pragma once

#include "quantum.h"

#ifndef MY_POINTING_SCROLL_DIVISOR_H
#define MY_POINTING_SCROLL_DIVISOR_H 12.0f
#endif

#ifndef MY_POINTING_SCROLL_DIVISOR_V
#define MY_POINTING_SCROLL_DIVISOR_V 12.0f
#endif

#ifndef MY_POINTING_MOUSE_DIVISOR_X
#define MY_POINTING_MOUSE_DIVISOR_X 0.89f
#endif

#ifndef MY_POINTING_MOUSE_DIVISOR_Y
#define MY_POINTING_MOUSE_DIVISOR_Y 0.89f
#endif

void my_pointing_init(void);
report_mouse_t my_pointing_device_task(report_mouse_t mouse_report);
bool process_my_pointing_keycodes(uint16_t keycode, bool pressed);
bool my_pointing_is_pointer_mode(void);
bool my_pointing_is_wheel_mode(void);
bool my_pointing_is_sniping_mode(void);
