#pragma once

/**
 * @file OtaEventListener.hpp
 * @brief Observer interface for OTA update events.
 */

/** @brief What an OTA upload is going to overwrite. */
enum class OtaUpdateType {
    Firmware,   ///< The sketch (application flash).
    Filesystem  ///< The filesystem partition (SPIFFS / LittleFS).
};

/**
 * @brief Why an OTA upload failed.
 *
 * Mirrors the Arduino core `ota_error_t` values, so listeners do not depend on
 * platform-specific types.
 */
enum class OtaError {
    Auth,     ///< The uploader sent a wrong OTA password.
    Begin,    ///< Not enough space, or the update could not be started.
    Connect,  ///< The device could not connect back to the uploader.
    Receive,  ///< Data transfer was interrupted or corrupted.
    End,      ///< The image could not be finalized or verified.
    Unknown   ///< Any other error reported by the core.
};

/**
 * @brief Receives notifications about the lifecycle of an OTA upload.
 *
 * Every method has an empty default implementation, so a listener only
 * overrides the events it cares about. Typical uses are logging, blinking a
 * status LED, or stopping motors and saving state before the device reboots.
 *
 * Callbacks run inside OTA::handle(), so keep them short and non-blocking.
 */
class OtaEventListener {
public:
    virtual ~OtaEventListener() = default;

    /** @brief An upload has been accepted and is about to start. */
    virtual void onOtaStart(OtaUpdateType type) { (void)type; }

    /**
     * @brief A chunk of the image has been written.
     * @param progress Bytes received so far.
     * @param total    Total image size in bytes (may be 0 on some cores).
     */
    virtual void onOtaProgress(unsigned int progress, unsigned int total) {
        (void)progress;
        (void)total;
    }

    /** @brief The upload finished successfully; the device will reboot. */
    virtual void onOtaEnd() {}

    /** @brief The upload failed. */
    virtual void onOtaError(OtaError error) { (void)error; }
};
