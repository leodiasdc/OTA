#include "WiFiConnection.hpp"

#if defined(ESP8266)
#include <ESP8266WiFi.h>
#elif defined(ESP32)
#include <WiFi.h>
#endif

WiFiConnection::WiFiConnection(const char* ssid, const char* password)
    : ssid_(ssid == nullptr ? "" : ssid),
      password_(password == nullptr ? "" : password),
      started_(false) {}

bool WiFiConnection::begin() {
    if (ssid_.length() == 0) {
        return false;
    }

    if (!started_) {
        WiFi.mode(WIFI_STA);
        WiFi.begin(ssid_.c_str(), password_.c_str());
        started_ = true;
    }

    return true;
}

bool WiFiConnection::connected() const {
    return started_ && WiFi.status() == WL_CONNECTED;
}
