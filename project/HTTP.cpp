#include "HTTP.hpp"
#include "secrets.h"
#include "departure_parser.hpp"


/* Universal function for API requests.

Arguments:
url - String, contains the URL to which a request will be made.
result - StopData*, pointer to a StopData object used for parsing departures.
transport - String, transport type needed for parsing.
result_route - JourneyResults*, pointer to a JourneyResults object used for parsing journeys.
request_type - int8_t, 1 for Departure, 0 for Journey.

Return:
- 2 - Success
- 6 - Network error
- 7 - Parsing error
- 100-599 - HTTP status code, unexpected response
*/
int16_t request_send (String url, StopData* result, const String& transport, JourneyResults* result_route, int8_t request_type)
{

  if (WiFi.status()!= WL_CONNECTED)
    {
        Serial.println("No WiFi connection - unable to send request");
        return 6;
    }

    
  HTTPClient http;

  http.useHTTP10(true); //for smoother stream data - no chunked transfer encoding
  http.setConnectTimeout(5000);
  http.setTimeout(10000); //Limiting connection time

  bool begin_result = http.begin(url);


  if (begin_result == false) 
    {
        Serial.println ("Request not sent - bad url");
        return 6;
    }

    int http_code = http.GET();


    if (http_code != 200) //reworked HTTP faliure logic
    {
      switch (http_code)
      {
        case 301:
        case 302:
        case 307:
        case 308:
        Serial.println("HTTP redirect");
        break;

        case 400:
        Serial.println("Invalid API request");
        break;

        case 401:
        case 403:
        Serial.println("API authentication failed");
        break;

        case 404:
        Serial.println("API not found");
        break;

        case 408:
        Serial.println("Request timeout");
        break;

        case 418:
        Serial.println("I AM A TEAPOT IS BACK!");
        break;

        case 429:
        Serial.println("To many requests");
        break;

        case 451:
        Serial.println("Democraly is dead");
        break;

        case 500:
        Serial.println("Internal server error");
        break;

        case 502:
        case 503:
        case 504:
        Serial.println("API temporarily unavailable");
        break;

        default:
        Serial.println("Unexpected HTTP or connection error");
        break;
    }

      Serial.println("Unexpected HTTP error:");
      Serial.println (http_code);

      http.end();

      if (http_code < 600)
      {
        return http_code; //HTTP faliures
      }
      else
      {
        return 6; //Other faliures
      }

    }

    bool parsed = false;

    if (request_type == 1 && result != nullptr) //departure type
    {
      parsed = parseDepartures(http.getStream(), *result, transport);
    }

    else if (request_type == 0 && result_route != nullptr)
    {
       parsed = parseJourneys(http.getStream(), *result_route);
    }

        http.end(); //closing the HTTP connection

    if (!parsed) {
    Serial.println("Parsing failed");
    return 7; // parsing faliure 
    }


    return 2;
}


/* Function for retrieving live departure data from the Trafiklab API.
Attempts to recover if necessary.

Arguments:
stop_id - String, containins the ID of the selected stop.
result - StopData&, reference to a StopData object used for storing parsed departures.
transport - String, transport type needed for parsing.

Return:
- 2 - Success
- 6 - Network error
- 7 - Parsing error
- 100-599 - HTTP status code, unexpected response
*/
int16_t refresh_departures(String stop_id, StopData& result, const String& transport)
{
  String url = String("https://realtime-api.trafiklab.se/v1/departures/") + stop_id + "?key=" + API_KEY;
    int16_t refresh_status = request_send(url, &result, transport, nullptr, 1);
    if (refresh_status >= 3)
    {
      wl_status_t wifi_status = WiFi.status();
      if (wifi_status != WL_CONNECTED)
      {
        bool troubleshoot_status = troubleshoot_network();
        if (troubleshoot_status ==false)
        {
          Serial.println("Fatal WiFi error");
        }
        else
        {
          // Wi-Fi recovered - retry request
           refresh_status = request_send(url, &result, transport, nullptr, 1);
           
          // No further recovery attempts are made if the retry fails
        }
      }

      //Rework of HTTP Errors is comming soon
      else
      {
        switch (refresh_status)
        {
          case 408:
          case 502:
          case 504:
          Serial.println("Retrying request");
          delay(1000);

          return request_send(url, &result, transport, nullptr, 1);

        case 429:
            Serial.println("Skipping immediate retry due to rate limit");
            break;

        default:
            break;
        }
      }
    }
    return refresh_status;
}


/* Function for retrieving up to five journeys between two stops from the ResRobot API.

Arguments:
start_stop_id - String, contains the ID of the starting stop.
end_stop_id - String, contains the ID of the destination stop.
result - JourneyResults&, reference to a JourneyResults object used for storing parsed journeys.

Return:
- 2 - Success
- 6 - Network error
- 7 - Parsing error
- 100-599 - HTTP status code, unexpected response
*/
int16_t route_refresh (String start_stop_id, String end_stop_id, JourneyResults& result)
{
  String url = String("https://api.resrobot.se/v2.1/trip?originId=") + start_stop_id + "&destId=" + end_stop_id + "&format=json&numF=5&passlist=0&poly=0&accessId=" + RESROBOT_API_KEY; // creation of URL for the upcoming request
  int16_t refresh_status = request_send(url, nullptr, "ALL", &result, 0);
  return refresh_status;

}