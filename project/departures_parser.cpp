#include "departure_parser.hpp"

#include <ArduinoJson.h>
#include <algorithm>
#include <vector>

// Function that compares two departures by time, important to use when sorting departures from earliest to latest.
static bool earlierDeparture(const Departure& first, const Departure& second) {
    return first.getTime().compareTo(second.getTime()) < 0;  // Compares the time between 2 departure-objects using the class function getTime() 
} 

// input is JSON data from the API
// result is a StopData object, where the created Departure objects are stored - in a list with type Departure.
// selectedTransport is the transport type
bool parseDepartures(Stream& input, StopData& result, const String& selectedTransport) 
{

    String filter = selectedTransport; // Filter variable helps deciding which transport type the user want to filter by.
    filter.trim();
    filter.toUpperCase();

    // Names used in TrafiklabAPI
    if (filter == "ALL TRANSPORT TYPES")
        filter = "ALL";

    if (filter == "FERRY")
        filter = "BOAT";

    if (filter != "ALL" &&
        filter != "BUS" &&
        filter != "TRAIN" &&
        filter != "BOAT" &&
        filter != "TAXI")
    {
        return false;
    }


    JsonDocument document;     // Read and deserialize the JSON response from the input stream.
    DeserializationError error = deserializeJson(document, input);

    if (error) {return false;}

    if (!document["departures"].is<JsonArray>()) {return false;} // The API response must contain an array named "departures".

    JsonArray departures = document["departures"].as<JsonArray>();

    std::vector<Departure> parsedDepartures; // Store Departure objects temporarily so they can be sorted before saving.

    // Read each departure object from the JSON array.
    for (JsonVariant entry : departures) {
        if (!entry.is<JsonObject>()) {return false;}

        JsonObject departure = entry.as<JsonObject>();   // Makes a new json-object from the list, where entry is a object from the list. 
        JsonObject route = departure["route"].as<JsonObject>(); // Seperately fetches the route from the newly created json-object to seperate it, makes it  -
                                                    // - easier to read from, instead of writing departure["route"]["direction"], we can write route["direction"]
        
        // Verify that all required fields exist and have the expected type.
        if (!route["designation"].is<const char*>() ||
            !route["direction"].is<const char*>() ||
            !route["transport_mode"].is<const char*>() ||
            !departure["scheduled"].is<const char*>() ||
            !departure["canceled"].is<bool>()) {
            return false;
        }

         // Read route information from the current departure.
        String line = route["designation"].as<const char*>();   // Fetches line
        String destination = route["direction"].as<const char*>();   // Fetches destination
        String transportMode = route["transport_mode"].as<const char*>(); // Fetches transport type
        if(filter != "ALL" && !transportMode.equalsIgnoreCase(filter)){ continue; }  // Skip departures that do not match the selected transport filter.

        // Use the scheduled time, unless valid real-time data is available.
        String time = departure["scheduled"].as<const char*>();
        bool canceled = departure["canceled"].as<bool>();

        if (time.isEmpty()) {return false;} // If there is no time, can not sort departure without any time

        bool hasRealtime = departure["is_realtime"] | false;   // If real-time data is available otherwise false.
        bool usingRealtime = false;

        if (hasRealtime && departure["realtime"].is<const char*>()) {  
            String realtime = departure["realtime"].as<const char*>();

            if (!realtime.isEmpty()) {
                time = realtime;
                usingRealtime = true;
            }
        }
            
        // Shorten the API timestamp to hours and minutes for display
        int timeSeparator = time.indexOf('T');  // indexOf('T') searches for the letter T and saves its position - sice we want to cut of the date before T.
        if(timeSeparator < 0 || time.length() < timeSeparator + 6){ return false; } // If the position of T was not found. 
        time = time.substring(timeSeparator+1, timeSeparator+6); // substring(start, end) fetches the numbers from position start to end - so we get correct time.

        String status = "Status unknown";  // Set a status based on cancellation and delay information.

        if (canceled) {
            status = "Canceled";
        } else if (usingRealtime &&
            departure["delay"].is<int>()) {
            int delaySeconds = departure["delay"].as<int>();

            if (delaySeconds > 0) {status = "Delayed";}
            else if (delaySeconds < 0) { status = "Early";} 
            else {status = "On time";}
        }

        Departure item{line,time,destination,status,transportMode,canceled}; // Create a Departure object from the JSON data.

        parsedDepartures.push_back(item); // Saves it to our vector we initiated earlier. 
    }

    // Sort all matching departures by time before selecting the first five.
    std::stable_sort( parsedDepartures.begin(), parsedDepartures.end(), earlierDeparture);

     // Create a new result object to avoid changing result if parsing fails.
    StopData updatedStop{result.getName(), result.getStopId()};

     // Save the earliest departures until the fixed list is full.
    for (const Departure& departure : parsedDepartures) {
        if (!updatedStop.addDeparture(departure)) { break;}
    }

    result = updatedStop; // Replaces the old departure data only after we had a successful parsing.

    return true;
}
