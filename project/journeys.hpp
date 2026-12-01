#pragma once

#include <Arduino.h>

// NOTE: These objects have a very similar structure to the departure objects, so if a function or something is not expleined here, 
// it is already described in the departures.cpp - in a similar way, but with a different name.

// Represents one part of a journey, such as a walk, bus, train, or ferry ride.
class JourneyLeg {
private:
    String originName;
    String originTime;
    String destinationName;
    String destinationTime;
    String transportType;
    String serviceName;
    String line;
    String direction;

public:
    JourneyLeg(
        const String& originNameValue = "",
        const String& originTimeValue = "",
        const String& destinationNameValue = "",
        const String& destinationTimeValue = "",
        const String& transportTypeValue = "",
        const String& serviceNameValue = "",
        const String& lineValue = "",
        const String& directionValue = ""
    )
        : originName{originNameValue},
          originTime{originTimeValue},
          destinationName{destinationNameValue},
          destinationTime{destinationTimeValue},
          transportType{transportTypeValue},
          serviceName{serviceNameValue},
          line{lineValue},
          direction{directionValue}{}

// Making simple functions, that return the values in the objects variables. 
    const String& getOriginName() const { return originName; }
    const String& getOriginTime() const { return originTime; }

    const String& getDestinationName() const { return destinationName; }
    const String& getDestinationTime() const { return destinationTime; }

    const String& getTransportType() const { return transportType; }
    const String& getServiceName() const { return serviceName; }
    const String& getLine() const { return line; }
    const String& getDirection() const { return direction; }

    bool isWalking() const { return transportType.equalsIgnoreCase("WALK"); } 
};

// Represents one complete journey between a selected origin and destination.
class Journey {
private:
    static const int MAX_LEGS = 8; // Maximum number of journey legs that can be stored in one journey.

    String originName;
    String originTime;
    String destinationName;
    String destinationTime;

    JourneyLeg legs[MAX_LEGS] = {}; // Stores the individual parts of the journey.
    int legCount = 0;

public:
    Journey(
        const String& originNameValue = "",
        const String& originTimeValue = "",
        const String& destinationNameValue = "",
        const String& destinationTimeValue = ""
    )
        : originName{originNameValue},
          originTime{originTimeValue},
          destinationName{destinationNameValue},
          destinationTime{destinationTimeValue}
    {}

    const String& getOriginName() const { return originName; }
    const String& getOriginTime() const { return originTime; }

    const String& getDestinationName() const { return destinationName; }
    const String& getDestinationTime() const { return destinationTime; }

    int getLegCount() const { return legCount; }

    // Adds a journey leg if there is available space. Returns false if the leg list is full.
    bool addLeg(const JourneyLeg& leg) {
        if (legCount >= MAX_LEGS) { return false; }

        legs[legCount] = leg;
        ++legCount;
        return true;
    }
    // Returns a pointer to the journey leg at the given index, else returning nullptr
    const JourneyLeg* getLeg(int index) const {
        if (index < 0 || index >= legCount) {
            return nullptr;
        }

        return &legs[index];
    }
};

// Stores the journey search results returned by the API.
class JourneyResults {
private: 
    static const int MAX_JOURNEYS = 5; // The requirement specifies that up to five matching journeys are shown.
    Journey journeys[MAX_JOURNEYS] = {};
    int count = 0;

public:
    int getCount() const { return count; }

    // Adds a journey result if there is available space. Returns false if the result list is full. (Same as above)
    bool addJourney(const Journey& journey) {
        if (count >= MAX_JOURNEYS) { return false; }

        journeys[count] = journey;
        ++count;
        return true;
    }

    const Journey* getJourney(int index) const {
        if (index < 0 || index >= count) { return nullptr; }

        return &journeys[index];
    }
};
