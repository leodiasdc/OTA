#pragma once

/**
 * @file SerialOtaLogger.hpp
 * @brief Ready-made OtaEventListener that prints OTA events to a stream.
 */

#include <Arduino.h>

#include "OtaEventListener.hpp"

/**
 * @brief Prints human-readable OTA events to any `Print` stream.
 *
 * Usually constructed with `Serial`, but any `Print` works (`Serial1`, a
 * telnet client, a display driver, ...).
 *
 * @code
 * SerialOtaLogger logger(Serial);
 * OTA ota("my-device", "ota-password", &logger);
 * @endcode
 */
class SerialOtaLogger : public OtaEventListener {
public:
    /** @param output Stream to write to. Must outlive the logger. */
    explicit SerialOtaLogger(Print& output);

    void onOtaStart(OtaUpdateType type) override;
    void onOtaProgress(unsigned int progress, unsigned int total) override;
    void onOtaEnd() override;
    void onOtaError(OtaError error) override;

    /** @brief Short English description of an error, e.g. "authentication failed". */
    static const char* describe(OtaError error);

private:
    Print& output_;
};
