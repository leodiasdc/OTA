#pragma once

/**
 * @file OtaUpdater.hpp
 * @brief Coordinates a network connection and an update service.
 */

#include "NetworkConnection.hpp"
#include "UpdateService.hpp"

/**
 * @brief Starts an update service once the network is up and keeps it running.
 *
 * Replaces the "wait for Wi-Fi, then start OTA once, then call handle()"
 * boilerplate in `loop()`. It only knows the NetworkConnection and
 * UpdateService interfaces, so any implementation of either can be used.
 *
 * @code
 * WiFiConnection wifi("ssid", "wifi-password");
 * OTA ota("my-device", "ota-password");
 * OtaUpdater updater(wifi, ota);
 *
 * void setup() { updater.begin(); }
 * void loop()  { updater.handle(); }
 * @endcode
 */
class OtaUpdater {
public:
    /** @brief Current stage of the updater. */
    enum class State {
        Idle,              ///< begin() has not been called yet.
        ConnectingNetwork, ///< Waiting for the network to come up.
        Ready,             ///< The update service is running.
        Failed             ///< Invalid network or update configuration.
    };

    /**
     * @param network Connection to wait for. Must outlive the updater.
     * @param service Service to start once connected. Must outlive the updater.
     */
    OtaUpdater(NetworkConnection& network, UpdateService& service);

    /**
     * @brief Starts the network connection without blocking.
     * @return `false` if the network refused to start; state() is then Failed.
     */
    bool begin();

    /**
     * @brief Call on every `loop()` iteration. Starts the update service the
     *        first time the network is connected, then keeps it serviced.
     */
    void handle();

    /** @brief Current stage; see State. */
    State state() const;

    /** @brief Shortcut for `state() == State::Ready`. */
    bool ready() const;

private:
    NetworkConnection& network_;
    UpdateService& service_;
    State state_;
};
