#include "OTA.hpp"

#include <ArduinoOTA.h>

namespace {

OtaError toOtaError(ota_error_t error) {
    switch (error) {
        case OTA_AUTH_ERROR:
            return OtaError::Auth;
        case OTA_BEGIN_ERROR:
            return OtaError::Begin;
        case OTA_CONNECT_ERROR:
            return OtaError::Connect;
        case OTA_RECEIVE_ERROR:
            return OtaError::Receive;
        case OTA_END_ERROR:
            return OtaError::End;
        default:
            return OtaError::Unknown;
    }
}

}  // namespace

OTA::OTA(const char* hostname, const char* password, OtaEventListener* listener)
    : hostname_(hostname == nullptr ? "" : hostname),
      password_(password == nullptr ? "" : password),
      listener_(listener),
      port_(kDefaultPort),
      started_(false) {}

void OTA::setListener(OtaEventListener* listener) {
    listener_ = listener;
}

void OTA::setPort(uint16_t port) {
    port_ = port;
}

bool OTA::begin() {
    if (started_) {
        return true;
    }

    if (hostname_.length() == 0 || password_.length() == 0) {
        return false;
    }

    ArduinoOTA.setHostname(hostname_.c_str());
    ArduinoOTA.setPassword(password_.c_str());
    if (port_ != kDefaultPort) {
        ArduinoOTA.setPort(port_);
    }

    registerCallbacks();
    ArduinoOTA.begin();
    started_ = true;
    return true;
}

void OTA::handle() {
    if (started_) {
        ArduinoOTA.handle();
    }
}

bool OTA::started() const {
    return started_;
}

void OTA::registerCallbacks() {
    // The lambdas read listener_ at call time, so setListener() also affects
    // a service that is already running.
    ArduinoOTA.onStart([this]() {
        if (listener_ != nullptr) {
            const OtaUpdateType type = ArduinoOTA.getCommand() == U_FLASH
                                           ? OtaUpdateType::Firmware
                                           : OtaUpdateType::Filesystem;
            listener_->onOtaStart(type);
        }
    });
    ArduinoOTA.onProgress([this](unsigned int progress, unsigned int total) {
        if (listener_ != nullptr) {
            listener_->onOtaProgress(progress, total);
        }
    });
    ArduinoOTA.onEnd([this]() {
        if (listener_ != nullptr) {
            listener_->onOtaEnd();
        }
    });
    ArduinoOTA.onError([this](ota_error_t error) {
        if (listener_ != nullptr) {
            listener_->onOtaError(toOtaError(error));
        }
    });
}
