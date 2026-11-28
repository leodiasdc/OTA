#pragma once

/**
 * @file NetworkConnection.hpp
 * @brief Abstraction for any network link that OTA updates can run over.
 */

/**
 * @brief Interface for a non-blocking network connection.
 *
 * High-level classes such as OtaUpdater depend on this interface instead of a
 * concrete Wi-Fi implementation, so other transports (Ethernet, a mock used
 * in tests, a Wi-Fi manager with a captive portal, ...) can be plugged in
 * without changing them.
 */
class NetworkConnection {
public:
    virtual ~NetworkConnection() = default;

    /**
     * @brief Starts connecting without waiting for the link to come up.
     * @return `false` if the connection cannot be started (for example,
     *         because the configuration is invalid), `true` otherwise.
     */
    virtual bool begin() = 0;

    /**
     * @brief Reports whether the link is currently up.
     */
    virtual bool connected() const = 0;
};
