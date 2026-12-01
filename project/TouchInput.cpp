
#include "TouchInput.hpp"
#include <Arduino.h>

// Stores the latest user input event
static InputEvent current_event = INPUT_NONE;

// Stores the user's selected values
static char selected_stop[64] = "";
static char selected_transport[32] = "";
static char selected_destination[128] = "";


// Registers which button was pressed
static void button_pressed(
    lv_event_t *e,
    InputEvent event,
    const char *event_name
)
{
    {
        current_event = event;

        Serial.print("Input: ");
        Serial.println(event_name);
    }
}


// Button events
// Each function identifies which button was pressed
static void settings_pressed(lv_event_t *e)
{
    button_pressed(e, SETTINGS_BUTTON, "SETTINGS_BUTTON");
}

static void save_pressed(lv_event_t *e)
{
    button_pressed(e, SAVE_BUTTON, "SAVE_BUTTON");
}

static void reset_pressed(lv_event_t *e)
{
    button_pressed(e, RESET_BUTTON, "RESET_BUTTON");
}

static void refresh_pressed(lv_event_t *e)
{
    button_pressed(e, REFRESH_BUTTON, "REFRESH_BUTTON");
}


// Stop dropdown
// Reads and stores the selected stop
static void stop_changed(lv_event_t *e)
{
    lv_obj_t *object = lv_event_get_target(e);

    current_event = STOP_DROPDOWN;

    lv_dropdown_get_selected_str(
        object,
        selected_stop,
        sizeof(selected_stop)
    );

    Serial.print("Input: STOP_DROPDOWN | Selected: ");
    Serial.println(selected_stop);
}


// Transport dropdown
static void transport_changed(lv_event_t *e)
{
    lv_obj_t *object = lv_event_get_target(e);

    current_event = TRANSPORT_DROPDOWN;

    lv_dropdown_get_selected_str(
        object,
        selected_transport,
        sizeof(selected_transport)
    );

    Serial.print("Input: TRANSPORT_DROPDOWN | Selected: ");
    Serial.println(selected_transport);
}

// Departure table
static void departure_selected(lv_event_t *e)
{
    lv_obj_t *table = lv_event_get_target(e);

    uint16_t row = LV_TABLE_CELL_NONE;
    uint16_t col = LV_TABLE_CELL_NONE;

    lv_table_get_selected_cell(table, &row, &col);

    // Ignore header and invalid rows
    if (row == LV_TABLE_CELL_NONE ||
        row == 0 ||
        row >= lv_table_get_row_cnt(table))
    {
        return;
    }

    // Get selected destination
    const char *destination =
        lv_table_get_cell_value(table, row, 2);

    // Ignore empty departures
    if (destination == NULL ||
        destination[0] == '\0' ||
        strcmp(destination, "No departures") == 0)
    {
        return;
    }

    // Store selected destination
    snprintf(selected_destination,
             sizeof(selected_destination),
             "%s", destination);

    current_event = DEPARTURE_SELECTED;

    Serial.print("Input: DEPARTURE_SELECTED | Destination: ");
    Serial.println(selected_destination);
}


// Connect Touch/Input to existing UI objects
// Registers event callbacks for buttons, dropdowns and the departure table
void touch_input_init(
    //Register 
    lv_obj_t *btn_set,
    lv_obj_t *btn_save,
    lv_obj_t *btn_reset,
    lv_obj_t *btn_refresh,
    lv_obj_t *dropdown_stops,
    lv_obj_t *dropdown_transport,
    lv_obj_t *dep_table

)
{
    current_event = INPUT_NONE;

    if (btn_set != NULL)
    {
        lv_obj_add_event_cb(
            btn_set,
            settings_pressed,
            LV_EVENT_PRESSED,
            NULL
        );
    }

    if (btn_save != NULL)
    {
        lv_obj_add_event_cb(
            btn_save,
            save_pressed,
            LV_EVENT_PRESSED,
            NULL
        );
    }

    if (btn_reset != NULL)
    {
        lv_obj_add_event_cb(
            btn_reset,
            reset_pressed,
            LV_EVENT_PRESSED,
            NULL
        );
    }

    if (btn_refresh != NULL)
    {
        lv_obj_add_event_cb(
            btn_refresh,
            refresh_pressed,
            LV_EVENT_PRESSED,
            NULL
        );
    }

    if (dropdown_stops != NULL)
    {
        lv_obj_add_event_cb(
            dropdown_stops,
            stop_changed,
            LV_EVENT_VALUE_CHANGED,
            NULL
        );

        lv_dropdown_get_selected_str(
            dropdown_stops,
            selected_stop,
            sizeof(selected_stop)
        );
    }

    if (dropdown_transport != NULL)
    {
        lv_obj_add_event_cb(
            dropdown_transport,
            transport_changed,
            LV_EVENT_VALUE_CHANGED,
            NULL
        );

        lv_dropdown_get_selected_str(
            dropdown_transport,
            selected_transport,
            sizeof(selected_transport)
        );
    }
    
    if (dep_table != NULL)
    {
    lv_obj_add_flag(dep_table, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_add_event_cb(
        dep_table,
        departure_selected,
        LV_EVENT_VALUE_CHANGED,
        NULL
    );
    }

    Serial.println("Touch input ready");
}


// Check if there is a new input
bool touch_input_has_event()
{
    return current_event != INPUT_NONE;
}


// Get latest input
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

// Get the selected destination
const char* touch_input_get_selected_destination()
{
    return selected_destination;
}
