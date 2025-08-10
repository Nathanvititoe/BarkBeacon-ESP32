#pragma once
#include <Arduino.h>

bool net_start_wifi(unsigned long connect_timeout_ms = 15000);
void http_start_server();