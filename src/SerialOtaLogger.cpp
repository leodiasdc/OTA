#include "SerialOtaLogger.hpp"

SerialOtaLogger::SerialOtaLogger(Print& output) : output_(output) {}

void SerialOtaLogger::onOtaStart(OtaUpdateType type) {
    output_.print(F("Starting OTA update: "));
    output_.println(type == OtaUpdateType::Firmware ? F("firmware") : F("filesystem"));
}

void SerialOtaLogger::onOtaProgress(unsigned int progress, unsigned int total) {
    if (total == 0) {
        return;
    }

    const unsigned int percent =
        static_cast<unsigned int>((static_cast<unsigned long long>(progress) * 100ULL) / total);
    output_.printf("OTA progress: %u%%\r", percent);
}

void SerialOtaLogger::onOtaEnd() {
    output_.println();
    output_.println(F("OTA update complete"));
}

void SerialOtaLogger::onOtaError(OtaError error) {
    output_.println();
    output_.print(F("OTA error: "));
    output_.println(describe(error));
}

const char* SerialOtaLogger::describe(OtaError error) {
    switch (error) {
        case OtaError::Auth:
            return "authentication failed";
        case OtaError::Begin:
            return "begin failed";
        case OtaError::Connect:
            return "connection failed";
        case OtaError::Receive:
            return "receive failed";
        case OtaError::End:
            return "finalization failed";
        case OtaError::Unknown:
        default:
            return "unknown error";
    }
}
