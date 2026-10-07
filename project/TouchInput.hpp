#pragma once

#include <Arduino.h>
#include <lvgl.h>


// Different input events
enum InputEvent
{
    INPUT_NONE,
    SETTINGS_BUTTON,
    SAVE_BUTTON,
    RESET_BUTTON,
    STOP_DROPDOWN,
    TRANSPORT_DROPDOWN
};


// Start touch input
void touch_input_init();


// Check if there is a new input
bool touch_input_has_event();


// Get latest input
InputEvent touch_input_get_event();


// Get selected stop
const char* touch_input_get_selected_stop();


// Get selected transport type
const char* touch_input_get_selected_transport();