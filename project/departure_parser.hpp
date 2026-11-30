#pragma once

#include <Arduino.h>
#include "departures.hpp"

// Reads and parses the departure JSON data from an input and stores it in the object result.
// Returning true if function call worked, else returning false. 
bool parseDepartures(Stream& input, StopData& result, const String& selectedTransport = "ALL"); 
