#pragma once
#include <Arduino.h>

class Departure {     // Class to create a departure object
private:
    String line;   
    String time;
    String destination;
    String status;
    String transportMode;
    bool canceled;

// Default constructor for the object: 
// Some default initiations for each variable - of an empty string.
// Variable of Arduinos own String type, and all variables used as references rather than copies (String&) 
public:
    Departure(     
        const String& lineValue = "",
        const String& timeValue = "",
        const String& destinationValue = "",
        const String& statusValue = "",
        const String& transportModeValue = "",
        bool canceledValue = false
    ) : line{lineValue}, time{timeValue}, destination{destinationValue}, status{statusValue}, transportMode{transportModeValue}, canceled{canceledValue}{}

    // Class functions - returning a specific variable from the object. Pretty straight forward what each function does.

    const String& getLine() const { return line; }

    const String& getTime() const { return time; }

    const String& getDestination() const { return destination; }

    const String& getStatus() const { return status; }

    const String& getTransportMode() const { return transportMode;}

    bool isCanceled() const { return canceled; }
};


class StopData { // StopData class that represents a departure-screen containing a list of departure-objects from a specific stop.
private:
    String name;   // Stop name
    String stopId; // Stop id
    Departure departures[5] = {};  // List of departure objects, default array size is 5. 
    int count = 0;            // Keeping count of the size (number of objects) of the departures array. 

public:
    StopData(const String& stopName, const String& stopIdV) : name{stopName}, stopId{stopIdV} {}

    const String& getName() const { return name; }

    const String& getStopId() const { return stopId; }

    int getCount() const { return count; }

// Adding a departure object to the specific stop, also keeping an eye on the list size, so it does not append outside of memory. 
    bool addDeparture(const Departure& departure) {
        if (count >= 5) { return false; }

        departures[count] = departure;
        ++count;

        return true;
    }

// Returns a pointer to the departure at the given index.
    const Departure* getDeparture(int index) const {
        if (index < 0 || index >= count) { return nullptr; } // Returns nullptr if the index is outside the stored departures.

        return &departures[index];
    }
};
