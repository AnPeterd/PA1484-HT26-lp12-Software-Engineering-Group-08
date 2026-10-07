#include "TouchInput.hpp"

#include <Arduino.h>
#include <string.h>


static InputEvent current_event = INPUT_NONE;

static char selected_stop[64] = "";
static char selected_transport[32] = "";


// Reads text from a button
static const char* get_button_text(lv_obj_t *button)
{
    uint32_t child_count = lv_obj_get_child_cnt(button);

    for (uint32_t i = 0; i < child_count; i++)
    {
        lv_obj_t *child = lv_obj_get_child(button, i);

        if (lv_obj_check_type(child, &lv_label_class))
        {
            return lv_label_get_text(child);
        }
    }

    return NULL;
}


// Finds which input an UI object belongs to
static InputEvent get_input_event(lv_obj_t *object)
{
    if (lv_obj_check_type(object, &lv_btn_class))
    {
        const char *text = get_button_text(object);

        if (text != NULL)
        {
            if (strcmp(text, "Settings") == 0)
            {
                return SETTINGS_BUTTON;
            }

            if (strcmp(text, "Save") == 0)
            {
                return SAVE_BUTTON;
            }

            if (strcmp(text, "Reset") == 0)
            {
                return RESET_BUTTON;
            }
        }
    }


    if (lv_obj_check_type(object, &lv_dropdown_class))
    {
        const char *options = lv_dropdown_get_options(object);

        if (options != NULL)
        {
            if (strstr(options, "Campus Grasvik") != NULL)
            {
                return STOP_DROPDOWN;
            }

            if (strstr(options, "Bus") != NULL &&
                strstr(options, "Train") != NULL &&
                strstr(options, "Ferry") != NULL)
            {
                return TRANSPORT_DROPDOWN;
            }
        }
    }

    return INPUT_NONE;
}


// Returns the name of an input event
static const char* get_event_name(InputEvent event)
{
    switch (event)
    {
        case SETTINGS_BUTTON:
            return "SETTINGS_BUTTON";

        case SAVE_BUTTON:
            return "SAVE_BUTTON";

        case RESET_BUTTON:
            return "RESET_BUTTON";

        case STOP_DROPDOWN:
            return "STOP_DROPDOWN";

        case TRANSPORT_DROPDOWN:
            return "TRANSPORT_DROPDOWN";

        default:
            return "INPUT_NONE";
    }
}


// Reads touch coordinates and compares with UI
static void check_touch(lv_event_t *e)
{
    lv_obj_t *object = lv_event_get_target(e);

    lv_indev_t *touch = lv_indev_get_act();

    if (touch == NULL)
    {
        return;
    }

    lv_point_t point;
    lv_indev_get_point(touch, &point);

    lv_area_t area;
    lv_obj_get_coords(object, &area);


    // Check if touch is inside the UI object
    if (point.x >= area.x1 &&
        point.x <= area.x2 &&
        point.y >= area.y1 &&
        point.y <= area.y2)
    {
        current_event = get_input_event(object);

        Serial.print("Touch X: ");
        Serial.print(point.x);

        Serial.print(" Y: ");
        Serial.print(point.y);

        Serial.print(" Input: ");
        Serial.println(get_event_name(current_event));
    }
}


// Handles dropdown changes
static void dropdown_changed(lv_event_t *e)
{
    lv_obj_t *object = lv_event_get_target(e);

    current_event = get_input_event(object);

    char selected[64];
    lv_dropdown_get_selected_str(object, selected, sizeof(selected));

    if (current_event == STOP_DROPDOWN)
    {
        strncpy(selected_stop, selected, sizeof(selected_stop));
        selected_stop[sizeof(selected_stop) - 1] = '\0';

        Serial.print("Input: ");
        Serial.print(get_event_name(current_event));
        Serial.print(" | Selected: ");
        Serial.println(selected_stop);
    }

    else if (current_event == TRANSPORT_DROPDOWN)
    {
        strncpy(selected_transport, selected, sizeof(selected_transport));
        selected_transport[sizeof(selected_transport) - 1] = '\0';

        Serial.print("Input: ");
        Serial.print(get_event_name(current_event));
        Serial.print(" | Selected: ");
        Serial.println(selected_transport);
    }
}


// Finds existing buttons and dropdown menus
static void find_inputs(lv_obj_t *object)
{
    InputEvent event = get_input_event(object);

    if (event != INPUT_NONE)
    {
        if (lv_obj_check_type(object, &lv_btn_class))
        {
            lv_obj_add_event_cb(
                object,
                check_touch,
                LV_EVENT_PRESSED,
                NULL
            );
        }

        else if (lv_obj_check_type(object, &lv_dropdown_class))
        {
            lv_obj_add_event_cb(
                object,
                dropdown_changed,
                LV_EVENT_VALUE_CHANGED,
                NULL
            );
        }
    }


    uint32_t child_count = lv_obj_get_child_cnt(object);

    for (uint32_t i = 0; i < child_count; i++)
    {
        find_inputs(lv_obj_get_child(object, i));
    }
}


// Start Touch/Input
void touch_input_init()
{
    current_event = INPUT_NONE;

    find_inputs(lv_scr_act());

    Serial.println("Touch input ready");
}


// Check if new input exists
bool touch_input_has_event()
{
    return current_event != INPUT_NONE;
}


// Return input and reset it
InputEvent touch_input_get_event()
{
    InputEvent event = current_event;

    current_event = INPUT_NONE;

    return event;
}


// Get selected stop
const char* touch_input_get_selected_stop()
{
    return selected_stop;
}


// Get selected transport type
const char* touch_input_get_selected_transport()
{
    return selected_transport;
}