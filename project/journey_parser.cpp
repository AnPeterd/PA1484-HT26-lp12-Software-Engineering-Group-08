#include "journey_parser.hpp"

#include <ArduinoJson.h>

// Reads a required text field from a JSON object.
// Returns false if the field is missing or if the field has the wrong type, or contains an empty string.
static bool readRequiredText(JsonObject object, const char* key, String& result) {
    if (!object[key].is<const char*>()) { return false; } // is<const char*>() checks that the JSON value is text.
    result = object[key].as<const char*>(); // as<const char*>() reads the JSON text.
    return !result.isEmpty();
}

// Reads an optional text field from a JSON object, otherwise returns an empty string.
static String readOptionalText(JsonObject object, const char* key) {
    if (!object[key].is<const char*>()) {return "";} 
    return String(object[key].as<const char*>());
}


static bool keepHoursAndMinutes(String& time) {
    if (time.length() < 5 || time.charAt(2) != ':') { // charAt(2) returns the third character, which should be colon. 
                                                      // But can not get the HH:MM format if length is less then 5 or colon is not found. 
        return false;
    }

    time = time.substring(0, 5);  // Fixes new corrected time to HH:MM format. 
    return true;
}

// Parses one journey leg from the JSON response.
// A leg can represent, for example, a walk, bus, train, or ferry ride.
static bool parseJourneyLeg(JsonObject legObject, JourneyLeg& result) 
{
    // Each leg contains its own destination and origin objects. 
    JsonObject origin = legObject["Origin"].as<JsonObject>(); // Fetches value from key "Origin" according to the json format
    JsonObject destination = legObject["Destination"].as<JsonObject>(); // .as<JsonObject>() will treat the value as a json-value. Saves the destination.

    String originName;
    String originTime;
    String destinationName;
    String destinationTime;
    String transportType;

    // readRequiredText was defined above in the code - the functions saves the key at value (second argument) in the third argument. 
    // For example, it will fetch "name" from the json-object 'origin' and store it in 'originName'
    // But here we chech that it worked properly, since the function returns false if for example the key was faulty. 
    if (!readRequiredText(origin, "name", originName) ||
        !readRequiredText(origin, "time", originTime) ||
        !readRequiredText(destination, "name", destinationName) ||
        !readRequiredText(destination, "time", destinationTime) ||
        !readRequiredText(legObject, "type", transportType)) {
        return false;
    }

    if (!keepHoursAndMinutes(originTime) || !keepHoursAndMinutes(destinationTime)) {
        return false;
    }

    // These fields are optional because walking legs may not have a line number or a transport direction.
    String serviceName = readOptionalText(legObject, "name");
    String line = readOptionalText(legObject, "number");
    String direction = readOptionalText(legObject, "direction");

    // Add a readable fallback name if the API does not provide one.
    if (serviceName.isEmpty()) {
        if (transportType.equalsIgnoreCase("WALK")) {  // equalsIgnoreCase() ignores upper/lower case letters and treats it equally for the word "walk" 
            serviceName = "Promenad";
        } else {
            serviceName = "Okänd resa";
        }
    }

    // Creates the Journeyleg object from our JSON data.
    result = JourneyLeg{
        originName,
        originTime,
        destinationName,
        destinationTime,
        transportType,
        serviceName,
        line,
        direction
    };

    return true;  // Returns true if object was successfully created
}

// Parses one complete journey from the JSON response.
// A journey contains a start stop, final destination, and a list containing journeyLeg objects.
static bool parseJourney(JsonObject tripObject, Journey& result) { // tripObject is the json-object and result is where we store the completed journey - as a reference.
    JsonObject origin = tripObject["Origin"].as<JsonObject>(); // Fetches origin from the tripObject, makes sure it is a JsonObject. 
    JsonObject destination = tripObject["Destination"].as<JsonObject>();  // Fetches destination from tripObject.

    String originName;
    String originTime;
    String destinationName;
    String destinationTime;

    // Same as before....
    if (!readRequiredText(origin, "name", originName) ||
        !readRequiredText(origin, "time", originTime) ||
        !readRequiredText(destination, "name", destinationName) ||
        !readRequiredText(destination, "time", destinationTime)) {
        return false;
    }

    if (!keepHoursAndMinutes(originTime) ||
        !keepHoursAndMinutes(destinationTime)) {
        return false;
    }

    JsonArray legs = tripObject["LegList"]["Leg"].as<JsonArray>(); // LegList contains the list of individual journey legs.

    if (legs.isNull()) {return false;}

    Journey parsedJourney{ originName, originTime, destinationName, destinationTime }; // Here we create a temporary journey before changing our result object.

    for (JsonVariant legValue : legs) { // Looping through all the legs in the journey.
        if (!legValue.is<JsonObject>()) {return false;} // Verify that the current value is actually an object.

        JourneyLeg parsedLeg;

        if (!parseJourneyLeg(legValue.as<JsonObject>(),parsedLeg)) {return false;}
        
        if (!parsedJourney.addLeg(parsedLeg)) {return false;} // addLeg() returns false if the Journey leg list is full.
    }

    if (parsedJourney.getLegCount() == 0) {return false;} // A valid journey must contain at least one leg. So getLegCount has to be large than 0.
    
    result = parsedJourney;  // Now saving the temporary journey to our result object. 
    return true;
}

// Parses a ResRobot journey JSON response from an input stream.
// Stores up to five journeys in result.
bool parseJourneys(Stream& input, JourneyResults& result) {
    JsonDocument filter;

    // The filter tells ArduinoJson which fields should be kept, which saves memory - since our API response contains some unnecessary data.

    // [0] describes the fields to keep for every object in an array.
    // = true, means we want to save this particular field when deserializeJson() reads from the API. 
    filter["Trip"][0]["Origin"]["name"] = true;
    filter["Trip"][0]["Origin"]["time"] = true;

    filter["Trip"][0]["Destination"]["name"] = true;
    filter["Trip"][0]["Destination"]["time"] = true;

    filter["Trip"][0]["LegList"]["Leg"][0]["Origin"]["name"] = true;
    filter["Trip"][0]["LegList"]["Leg"][0]["Origin"]["time"] = true;

    filter["Trip"][0]["LegList"]["Leg"][0]["Destination"]["name"] = true;
    filter["Trip"][0]["LegList"]["Leg"][0]["Destination"]["time"] = true;

    filter["Trip"][0]["LegList"]["Leg"][0]["type"] = true;
    filter["Trip"][0]["LegList"]["Leg"][0]["name"] = true;
    filter["Trip"][0]["LegList"]["Leg"][0]["number"] = true;
    filter["Trip"][0]["LegList"]["Leg"][0]["direction"] = true;

    JsonDocument document;

    // deserializeJson() reads JSON directly from the Stream.
    // DeserializationOption::Filter() makes sure to only keep the fields in the filter JsonDocument.
    DeserializationError error = deserializeJson(document,input, DeserializationOption::Filter(filter));

    if (error) {return false;}

    if (!document["Trip"].is<JsonArray>()) {return false;} // The API response must contain a Trip array.

    JsonArray trips = document["Trip"].as<JsonArray>();

    // Use a temporary result object so the old result remains unchanged if our parsing fails.
    JourneyResults updatedResults;

    // The API already returns matching journeys in its preferred order.
    for (JsonVariant tripValue : trips) {
        if (updatedResults.getCount() >= 5) {  // Only stores the first 5 journeys - since that is the size of our array.
            break;
        }

        if (!tripValue.is<JsonObject>()) {return false;}

        Journey parsedJourney;

        if (!parseJourney(
                tripValue.as<JsonObject>(),
                parsedJourney
            )) {
            return false;
        }

        if (!updatedResults.addJourney(parsedJourney)) {
            return false;
        }
    }
    
    result = updatedResults; // Replace the old result only after successful parsing.
    return true;
}
