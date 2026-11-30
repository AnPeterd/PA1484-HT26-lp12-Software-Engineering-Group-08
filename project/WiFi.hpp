#pragma once
#include <WiFi.h>
#include <HTTPClient.h>
#include <time.h>

bool wifi_wait(uint32_t timeout = 5000);

bool connect_open_wifi();

bool troubleshoot_network();

void wifi_shutdown();

void wifi_reboot();