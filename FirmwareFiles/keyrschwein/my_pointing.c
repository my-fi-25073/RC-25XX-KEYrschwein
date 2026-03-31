#include "my_pointing.h"

#include "my_keycode.h"

static bool s_scrolling = false;
static bool s_sniping = false;

static float s_scroll_accumulated_h = 0.0f;
static float s_scroll_accumulated_v = 0.0f;
static float s_mouse_accumulated_x = 0.0f;
static float s_mouse_accumulated_y = 0.0f;

void my_pointing_init(void)
{
    s_scrolling = false;
    s_sniping = false;
    s_scroll_accumulated_h = 0.0f;
    s_scroll_accumulated_v = 0.0f;
    s_mouse_accumulated_x = 0.0f;
    s_mouse_accumulated_y = 0.0f;
}

report_mouse_t my_pointing_device_task(report_mouse_t mouse_report)
{
    if (s_scrolling)
    {
        s_scroll_accumulated_h += (float)mouse_report.x / MY_POINTING_SCROLL_DIVISOR_H;
        s_scroll_accumulated_v += (float)mouse_report.y / MY_POINTING_SCROLL_DIVISOR_V;

        mouse_report.h = (int16_t)s_scroll_accumulated_h;
        mouse_report.v = (int16_t)s_scroll_accumulated_v;

        s_scroll_accumulated_h -= (float)mouse_report.h;
        s_scroll_accumulated_v -= (float)mouse_report.v;

        mouse_report.x = 0;
        mouse_report.y = 0;
    }
    else
    {
        s_mouse_accumulated_x += (float)mouse_report.x / MY_POINTING_MOUSE_DIVISOR_X;
        s_mouse_accumulated_y += (float)mouse_report.y / MY_POINTING_MOUSE_DIVISOR_Y;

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
        case DRG_SCR:
            s_scrolling = pressed;
            return false;
        case TOG_SCR:
            if (pressed)
            {
                s_scrolling = !s_scrolling;
            }
            return false;
        default:
            return true;
    }
}

bool my_pointing_is_pointer_mode(void)
{
    return !s_scrolling && !s_sniping;
}

bool my_pointing_is_wheel_mode(void)
{
    return s_scrolling;
}

bool my_pointing_is_sniping_mode(void)
{
    return s_sniping;
}
