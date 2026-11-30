
#include "WiFi.hpp"
#include "secrets.h"


//Universal timeout function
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

void wifi_reboot()
{
            WiFi.disconnect(true);
            WiFi.mode(WIFI_OFF);

            delay(100); // this can be changed if needed

            WiFi.mode(WIFI_STA);
            WiFi.begin(WIFI_SSID, WIFI_PASSWORD); 

            delay (5000); //giving some extra time
}
void wifi_shutdown()
{
   WiFi.disconnect(true);
   WiFi.mode(WIFI_OFF); //for now this is enough
}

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

