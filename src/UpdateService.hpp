#pragma once

/**
 * @file UpdateService.hpp
 * @brief Abstraction for a service that receives firmware updates.
 */

/**
 * @brief Interface for a firmware update service.
 *
 * OtaUpdater depends on this interface rather than on the concrete OTA class,
 * so a different update mechanism (an HTTP pull updater, a mock, ...) can be
 * used without modifying the coordinator.
 */
class UpdateService {
public:
    virtual ~UpdateService() = default;

    /**
     * @brief Starts the service. Call once the network is up.
     * @return `false` if the service cannot start (for example, because its
     *         configuration is invalid).
     */
    virtual bool begin() = 0;

    /**
     * @brief Processes pending work. Call frequently from `loop()` after a
     *        successful begin().
     */
    virtual void handle() = 0;
};
