/*
 * CustomListener
 *
 * Shows how to react to OTA events with your own OtaEventListener: the
 * built-in LED is turned on during an upload, and a safe-state hook runs
 * before the device reboots. Events are also logged to Serial by chaining
 * the bundled SerialOtaLogger.
 *
 * This example drives the OTA and Wi-Fi objects directly, without
 * OtaUpdater, to show the lower-level API.
 */

#include <OTALibrary.hpp>

#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif

class StatusLedListener : public OtaEventListener {
public:
    StatusLedListener(uint8_t pin, OtaEventListener& next) : pin_(pin), next_(next) {}

    void begin() {
        pinMode(pin_, OUTPUT);
        digitalWrite(pin_, LOW);
    }

    void onOtaStart(OtaUpdateType type) override {
        digitalWrite(pin_, HIGH);
        next_.onOtaStart(type);
    }

    void onOtaProgress(unsigned int progress, unsigned int total) override {
        next_.onOtaProgress(progress, total);
    }

    void onOtaEnd() override {
        // Put actuators in a safe state before the device reboots.
        digitalWrite(pin_, LOW);
        next_.onOtaEnd();
    }

    void onOtaError(OtaError error) override {
        digitalWrite(pin_, LOW);
        next_.onOtaError(error);
    }

private:
    uint8_t pin_;
    OtaEventListener& next_;
};

WiFiConnection wifi("your-wifi-ssid", "your-wifi-password");
SerialOtaLogger logger(Serial);
StatusLedListener led(LED_BUILTIN, logger);
OTA ota("my-device", "a-strong-ota-password", &led);

void setup() {
    Serial.begin(115200);
    led.begin();

    if (!wifi.begin()) {
        Serial.println("Invalid Wi-Fi configuration");
    }
}

void loop() {
    if (!ota.started() && wifi.connected()) {
        if (ota.begin()) {
            Serial.println("OTA ready");
        } else {
            Serial.println("Invalid OTA configuration");
        }
    }

    ota.handle();
}
