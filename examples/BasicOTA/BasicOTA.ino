/*
 * BasicOTA
 *
 * Connects to Wi-Fi without blocking, starts a password-protected OTA
 * service as soon as the connection is up, and logs OTA events to Serial.
 *
 * 1. Fill in the constants below and upload this sketch over USB once.
 * 2. Open the Serial Monitor at 115200 baud and wait for "OTA ready".
 * 3. In the Arduino IDE, pick the network port "my-device at <ip>" and
 *    upload again; enter OTA_PASSWORD when prompted.
 */

#include <OTALibrary.hpp>

const char* WIFI_SSID = "your-wifi-ssid";
const char* WIFI_PASSWORD = "your-wifi-password";
const char* OTA_HOSTNAME = "my-device";
const char* OTA_PASSWORD = "a-strong-ota-password";

WiFiConnection wifi(WIFI_SSID, WIFI_PASSWORD);
SerialOtaLogger logger(Serial);
OTA ota(OTA_HOSTNAME, OTA_PASSWORD, &logger);
OtaUpdater updater(wifi, ota);

void setup() {
    Serial.begin(115200);

    if (!updater.begin()) {
        Serial.println("Invalid Wi-Fi configuration");
    }
}

void loop() {
    const OtaUpdater::State before = updater.state();
    updater.handle();
    const OtaUpdater::State after = updater.state();

    if (before != after) {
        if (after == OtaUpdater::State::Ready) {
            Serial.println("OTA ready");
        } else if (after == OtaUpdater::State::Failed) {
            Serial.println("Invalid OTA configuration");
        }
    }

    // Your application code goes here. Keep it non-blocking so OTA uploads
    // are serviced promptly.
}
