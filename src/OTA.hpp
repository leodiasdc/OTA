#pragma once

/**
 * @file OTA.hpp
 * @brief Password-protected Arduino OTA service.
 */

#include <Arduino.h>

#include "OtaEventListener.hpp"
#include "UpdateService.hpp"

/**
 * @brief Receives sketch and filesystem updates over the network.
 *
 * Thin wrapper around the core's `ArduinoOTA` that validates its
 * configuration and forwards upload events to an optional OtaEventListener.
 * The class does no logging itself; pass a SerialOtaLogger (or your own
 * listener) to see what is happening.
 *
 * `ArduinoOTA` is a global singleton, so create only one OTA object per
 * sketch, and keep it alive for the whole program (a global is ideal).
 *
 * The hostname and password are copied, so the buffers passed to the
 * constructor do not need to outlive the object.
 */
class OTA : public UpdateService {
public:
    /** @brief Sentinel meaning "keep the core's default port" (8266 on ESP8266, 3232 on ESP32). */
    static constexpr uint16_t kDefaultPort = 0;

    /**
     * @param hostname Name the device announces over mDNS. Must not be empty.
     * @param password Password required by the uploader. Must not be empty.
     * @param listener Optional observer for OTA events; may be `nullptr`.
     *                 Must outlive this object.
     */
    OTA(const char* hostname, const char* password, OtaEventListener* listener = nullptr);

    /**
     * @brief Replaces the event listener. May be called at any time.
     * @param listener New observer, or `nullptr` to stop notifications.
     */
    void setListener(OtaEventListener* listener);

    /**
     * @brief Overrides the TCP port OTA listens on. Call before begin().
     *        The default keeps the core's own port (8266 or 3232).
     */
    void setPort(uint16_t port);

    /**
     * @brief Configures and starts `ArduinoOTA`. Call once the network is up.
     * @return `false` if the hostname or password is empty. Calling it again
     *         after a successful start does nothing and returns `true`.
     */
    bool begin() override;

    /** @brief Processes OTA traffic. Call frequently from `loop()`. */
    void handle() override;

    /** @brief `true` after a successful begin(). */
    bool started() const;

private:
    void registerCallbacks();

    String hostname_;
    String password_;
    OtaEventListener* listener_;
    uint16_t port_;
    bool started_;
};
