#pragma once
#include <HTTPClient.h>
#include "stops.hpp"
#include "WiFi.hpp"
#include "departures.hpp"
#include "journeys.hpp"
#include "journey_parser.hpp"

int16_t refresh_departures(String stop_id, StopData& result, const String& transport = "ALL");

int16_t route_refresh (String start_stop_id, String end_stop_id, JourneyResults& result);

int16_t request_send(String url, StopData* result, const String& transport, JourneyResults* result_route, int8_t request_type);