# Public Transport Information and Interaction on ESP32

Software Engineering project developed by Group 08 at Blekinge Institute of Technology.



## Overview

The system does... [describe what the system does]

The system shows available live departures for five stops in Karlskrona (Campus Gräsvik, Karlskrona Centralstation, Karlskrona Centrum, Kungsplan and Bergåsa Station). The transport modes for the stops are (All Transport Types, Bus, Train, Ferry and Taxi). Current stop and transport mode are able to be changed in the settings screen to view different timetables for different stops.

## Requirements

The system requires an available Wi-Fi connection as well as 2 Trafiklab API keys:

- ResRobot v2.1 API key
- Trafiklab Realtime API key

Platform-IO is needed to compile and upload this software. 

## Dependencies

The project uses PlatformIO with the Arduino framework and Espressif32 platform version 6.7.0.

| Library | Configured Version |
|---|---|
| LVGL | 8.4.0 |
| ArduinoJson | 7.2.1 |
| TFT_eSPI | 2.5.0 |
| XPowersLib | 0.2.7 |
| SensorLib | 0.2.4 |
| AceButton | 1.10.1 |
| TinyGPSPlus | 1.0.3 |
| Adafruit NeoPixel | 1.11.0 |
| SparkFun MAX3010x | ^1.1.2 |
| OneWire | ^2.3.8 |

All dependencies are managed automatically by PlatformIO
according to `platformio.ini`.



## 	Installation and Setup

To run the program an ESP32-T4-S3 LilyGO is required. 
Additionally a secrets.h file with following code must be placed in the "project/" folder. 
```cpp
static const char* WIFI_SSID = "";
static const char* WIFI_PASSWORD = "";
static const char* API_KEY = "";
static const char* RESROBOT_API_KEY = "";
```
First two variables should contain Wi-Fi network name (SSID) and password, the last two corresponding API keys.

### Build

```bash
pio run
```

### Upload

Connect the device via USB, turn on the Upploading mode and run:

```bash
pio run -t upload
```

### Serial Monitor

```bash
pio device monitor
```



## Features

- [x] US1.1: As a user, I want to see a starting screen displaying the project name, current program version, group number, and members' names. [3 pt]
- [x] US 1.2A: As a user, I want to see the departure screen showing demo departure data: departure time, line, destination, and departure status for five destinations in Karlskrona, including Campus Gräsvik and Karlskrona Centralstation.[5 pt]
- [x] US1.2B: As a user, I want to see the departure screen showing departure data: departure time, line, destination, and departure status for any destinations in Karlskrona using live data from Trafiklab (https://www.trafikla b.se/sv/api/our-apis/trafiklab-realtime-apis/) .[13 pt]
- [x] US2.1: As a user, I want to navigate between different screens by sliding a finger over the touchscreen [13 pt]
- [x] US3.1: As a user, I want to access a settings screen. [3 pt]
- [x] US3.2A: As a user, I want to select different stops from US1.2A. [3 pt]
- [x] US3.3: As a user, I want to select a transport type (bus, train, ferry, and all) using a dropdown. [2 pt]
- [x] US3.4: As a user, I want to save my current settings as the default and have them restored when the device restarts. [8 pt]
- [x] US3.5: As a user, I want to reset my current settings to the stored default settings. [5 pt]
- [x] US4.1: As a user, I want the live departure data to update automatically in 60 seconds [3 pt]
- [x] US4.2: As a user, I want to manually refresh the departure data. [5 pt]
- [x] US4.3: As a user, I want to see the current Wi-Fi connection and live data status on the settings screen. [5 pt]
- [x] US5.1: As a user, I want to access a journey selection screen. [5 sp]
- [ ] US5.2: As a user, I want to select a starting stop and a final destination stop [2 sp]
- [ ] US5.3: As a user, I want to see the top 5 matching journeys that show the departure time for each intermediate stop where I must change transportation. [12 sp]


## Hardware

The project runs on:

- **Microcontroller:** ESP32-T4-S3 LilyGO

## Technologies

- **Language:** C++ and C
- **Platform:** Espressif32 6.7.0
- **Framework:** Arduino
- **Build system:** PlatformIO
- **External APIs:** Trafiklab API
- **Version control:** Git and GitHub

## System Architecture

[Short explanation of the architecture.]
The system is built as a modular architecture, where the different modules are UI, Touch input, Data analyzer, API and Network handler, and App state (DevOps).

### The UI module:
This module is built in itself on a modular architecture. Nearly all of the different buttons and operations in the code have their own functions for the reason to be reusable and DRY (Don't Repeat Yourself). To avoid memory fragmentation in the heap snprintf() was used in places of the code where the label was prone to changes. This module also tries to make the code easier to read and faster to search, by adding explanatory comments above the function declaration and sometimes in the function as well. It is done for the reason of understanding the codes/functions objective of how it should/can be used after it has been created.

### The Network module:
The Network module is divided into 2 submodules - WiFi module and HTTP module. The WiFi module handles establishing and 	maintaining a connection to a given WiFi network using WiFi.h library. Additionally the WiFi module is capable of automatic troubleshooting. Available recovery measures are: Timeouts, rebooting of the WiFi module, reconnecting and searching for and connecting to open WiFi networks nearby. 
The HTTP module is responsible for communicating with external APIs and forwards the incoming data to Data Parsing module. A link to relevant API is generated in real time and using HTTPClient.h library a connection to the API is established. The resulting data stream is sent to the Data Parsing module. Additionally the HTTP module has some automated troubleshooting measures, including different scenarios for specific HTTP codes, initiating WiFi troubleshooting, timeouts and 	request retries.  

### The Input module:
The Input module handles user interactions with the touchscreen using the LVGL library. It detects when the user presses the Settings, Save, Reset and Refresh buttons, changes the selected stop or transport type, or selects a departure from the table. The module uses LVGL event callbacks to handle these interactions. Each button has its own function to identify which button was pressed, while the dropdown functions read and store the selected stop or transport type.
When a departure is selected, the module reads the destination from the table and ignores the header and empty rows. The latest input event is stored until the main program reads it. After reading, the event is cleared so it is not processed again. The selected stop, transport type and destination are also stored so the main program can access them when needed.

### The Data Parsing module:
This module handles JSON data recieved from the Trafiklab API and stores the nessecary information in C++ objects, these objects are then used by the application to access the Trafiklab API data in a simple and effective way. 
It handles the incoming data by reading API streams with Arduino-Json, and later it creates a Departure or a Journey object - which holds that API data in the object variables, which are accessed through functions. The departure-parser validates required JSON fields, applies the selected transport filter, uses real-time departure information when available and sorts the departures by time. For the journey specific objects, those contain one or more JourneyLeg object representing parts of the trip, such as a walk, bus, train, or ferry ride. Each leg stores its origin, destination, departure time, arrival time, transport type, line number and direction - which allows the UI to easily display transfers and the complete route between two selected stops, by calling the journey objects. 


### The Settings storage module:
The Settings storage module handles saving and loading user settings which they have selected before (stops and transport types).
The built-in Preferences.h library is used as a base to store data, it provides access to the ESP32 board's non-volatile memory (NVS), so the settings can be restored after powering off or/and rebooting the board.
Also was created a custom class MemorySaver. Its purpose is to make convenient interaction between the storage and other modules. It has easily extensible methods for saving and reading different values using the key-value principle (working almost like a familiar dictionary or map).
So when the device starts up, this module is responsible for loading the saved values of stops and transport types from NVS. These values are used for restoring the previous app state and are displayed in the interface of settings after restoring. In addition, user can use the restore settings button to return the last saved values, without having to select them again by hand.


## Supported Locations / Data

The following stops are currently supported:

| Name | Identifier |
|---|---|
| Campus Gräsvik | 740032188 |
| Karlskrona Centralstation | 740000230 |
| Karlskrona centrum | 740023372 |
| Kungsplan | 740020510 |
| Bergåsa station | 740001537 |
| Karlskrona Amiralen | 740031800 |
| Torskors | 740011646 |
| NKT Arena Karlskrona | 740032192 |
| Lyckeby centrum | 740000663 |
| Ronneby resecentrum | 740000069 |


## Development Workflow

[Something here if needed]

## Testing

The project was tested using: 

## Team

| Member | Main Responsibility |
|---|---|
| Andrej | Network, API and partial integration |
| Loke | Parsing API data |
| Baqir | UI and partial integration |
| Samer | Input handling and event processing |
| Maksym | Settings storage and partial integration |


