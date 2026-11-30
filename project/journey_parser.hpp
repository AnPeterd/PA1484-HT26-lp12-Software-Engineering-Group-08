#pragma once

#include <Arduino.h>
#include "journeys.hpp"

bool parseJourneys(Stream& input, JourneyResults& result); // Parses json data for a journey, using the ResRobot API stream. Returns true or false
