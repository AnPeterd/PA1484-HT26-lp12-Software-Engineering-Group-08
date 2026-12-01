
#include "WiFi.hpp"
#include "secrets.h"


/* Waits for a WiFi connection.

Arguments:
timeout - uint32_t, maximum waiting time in milliseconds.

Return:
- true - Connected
- false - Timeout reached
*/
bool wifi_wait(uint32_t timeout)
{
    const uint32_t start = millis();

    while (WiFi.status() != WL_CONNECTED)
    {
        if (millis() - start >= timeout)
            return false;

        delay(100);
    }

    return true;
}

/* Searches for and attempts to connect to an open WiFi network.
(Experimental function, not in any of the US)

Return:
- true - Connected
- false - Connection failed or no open network found
*/
bool connect_open_wifi()
{
    int count = WiFi.scanNetworks();

    for (int i = 0; i < count; i++)
    {
        if (WiFi.encryptionType(i) == WIFI_AUTH_OPEN)
        {
            String ssid = WiFi.SSID(i);
            WiFi.scanDelete();
            WiFi.begin(ssid.c_str());
            return wifi_wait();
        }
    }

    WiFi.scanDelete();
    return false;
}

// Restarts the WiFi module and attempts to reconnect to the configured network.
void wifi_reboot()
{
            WiFi.disconnect(true);
            WiFi.mode(WIFI_OFF);

            delay(100); // this can be changed if needed

            WiFi.mode(WIFI_STA);
            WiFi.begin(WIFI_SSID, WIFI_PASSWORD); 

            delay (5000); //giving some extra time
}

// Disconnects from the current network and disables WiFi.
void wifi_shutdown()
{
   WiFi.disconnect(true);
   WiFi.mode(WIFI_OFF); //for now this is enough
}

/* Attempts to restore the WiFi connection based on its current status.
Freezes UI when active.

Return:
- true - Connection available
- false - Recovery failed
*/
bool troubleshoot_network() //auto-troubleshhoting function for WiFi
{
    if (WiFi.status() == WL_CONNECTED)
    {
        Serial.println("No longer in need of torubleshooting");
        return true;
    }
    else
    {
        for (int i = 1; i <4 && WiFi.status() != WL_CONNECTED; i++)
        {
            switch (WiFi.status())
            {
                case WL_IDLE_STATUS:
                Serial.println("Waiting for WiFi connection");
                wifi_wait(i * 2000);
                break;

                case WL_NO_SSID_AVAIL:
                Serial.println("Configured WiFi network not found");
                WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
                wifi_wait(3000);
                break;

                case WL_SCAN_COMPLETED://Never suppose to happen actually
                Serial.println("WiFi scan completed");
                WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
                wifi_wait(3000);
                break;
                
                case WL_DISCONNECTED:
                case WL_CONNECTION_LOST:
                Serial.println("WiFi connection lost");
                if (wifi_wait(2000))
                {
                    return true;
                }
                WiFi.reconnect();
                wifi_wait(3000);
                break;

                case WL_CONNECT_FAILED:
                Serial.println("WiFi connection failed");
                WiFi.disconnect();
                WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
                wifi_wait(3000);
                break;

                default:
                wifi_reboot();
                wifi_wait(i*2000);
                if(WiFi.status() == WL_CONNECTED)
                {
                    return true;
                }
                break;// for rare or unclear conditions - rebooting + attempting to connect to something else
            }
            if (WiFi.status() == WL_CONNECTED)
            {
            return true;
            }
        }
        //Final recovery attempt
        wifi_reboot();

        if (wifi_wait(5000))
        return true;

        // Fallback network
        WiFi.disconnect();

        return connect_open_wifi();

    }


    
}

