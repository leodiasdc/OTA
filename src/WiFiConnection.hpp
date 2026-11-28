#pragma once

/**
 * @file WiFiConnection.hpp
 * @brief Non-blocking Wi-Fi station connection for ESP8266 and ESP32.
 */

#include <Arduino.h>

#include "NetworkConnection.hpp"

#if !defined(ESP8266) && !defined(ESP32)
#error "WiFiConnection supports ESP8266 and ESP32 Arduino targets only."
#endif

/**
 * @brief Connects the device to a Wi-Fi network in station mode.
 *
 * The connection is started by begin() and progresses in the background;
 * poll connected() from `loop()` to know when the link is up. Reconnection
 * after a drop is handled by the Wi-Fi stack of the Arduino core.
 *
 * The SSID and password are copied, so the buffers passed to the constructor
 * do not need to outlive the object.
 */
class WiFiConnection : public NetworkConnection {
public:
    /**
     * @param ssid     Network name. Must not be empty.
     * @param password Network password. May be empty (or `nullptr`) for an
     *                 open network.
     */
    WiFiConnection(const char* ssid, const char* password);

    /**
     * @brief Starts connecting in station mode and returns immediately.
     * @return `false` if the SSID is empty. Repeated calls do not restart an
     *         attempt that is already in progress.
     */
    bool begin() override;

    /**
     * @brief `true` once begin() has been called and the device is connected.
     */
    bool connected() const override;

private:
    String ssid_;
    String password_;
    bool started_;
};
