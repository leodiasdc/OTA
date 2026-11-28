# OTA

An Arduino library for ESP8266 and ESP32 boards. It connects the board to
Wi-Fi without blocking and receives sketch or filesystem updates
over-the-air (OTA), so you only need a USB cable for the first upload.

```cpp
#include <OTALibrary.hpp>

WiFiConnection wifi("your-wifi-ssid", "your-wifi-password");
SerialOtaLogger logger(Serial);
OTA ota("my-device", "a-strong-ota-password", &logger);
OtaUpdater updater(wifi, ota);

void setup() {
    Serial.begin(115200);
    updater.begin();
}

void loop() {
    updater.handle();
    // your non-blocking application code
}
```

## Features

- Runs on ESP8266 and ESP32 Arduino cores.
- Connects to Wi-Fi in the background, so `setup()` never waits on the network.
- Refuses to start OTA without a password.
- Sends upload events (start, progress, end, error) to listeners you can
  replace. A `Serial` logger is included.
- Each part depends only on small interfaces, so you can swap the network,
  the update mechanism or the event handling without editing the library.

## Requirements

- An ESP8266 or ESP32 board, with its Arduino core installed
  ([ESP8266](https://github.com/esp8266/Arduino) or
  [ESP32](https://github.com/espressif/arduino-esp32)).
- A computer on the same network as the board when you upload over OTA.
- One upload over USB/serial before the first OTA upload.

## Installation

**Arduino IDE:** download this repository as a ZIP and use
*Sketch → Include Library → Add .ZIP Library…*. You can also clone it into
your `Arduino/libraries` folder.

**PlatformIO:** add the repository to `lib_deps` in `platformio.ini`:

```ini
lib_deps = https://github.com/leodiasdc/OTA
```

Then include the umbrella header, or only the headers you use:

```cpp
#include <OTALibrary.hpp>
```

## Getting started

1. Open *File → Examples → OTA → BasicOTA*.
2. Fill in your Wi-Fi credentials, a hostname and an OTA password.
3. Upload over USB and open the Serial Monitor at 115200 baud. Wait for
   `OTA ready`.
4. Pick the network port `my-device at <ip>` under *Tools → Port* and upload
   again. Enter the OTA password when the IDE asks for it.

With PlatformIO, set `upload_protocol = espota`, `upload_port = <device ip or
hostname>.local` and `upload_flags = --auth=<ota password>`.

## Architecture

The library is split into small classes. Each class has one responsibility
and depends on interfaces rather than on other concrete classes.

```
              ┌──────────────┐
              │  OtaUpdater  │  coordinates the startup order
              └──────┬───────┘
          uses       │       uses
     ┌───────────────┴───────────────┐
     ▼                               ▼
┌───────────────────┐        ┌───────────────┐
│ NetworkConnection │        │ UpdateService │   interfaces
└─────────┬─────────┘        └───────┬───────┘
          │ implements               │ implements
┌─────────┴─────────┐        ┌───────┴───────┐  notifies  ┌──────────────────┐
│  WiFiConnection   │        │      OTA      │───────────►│ OtaEventListener │
└───────────────────┘        └───────────────┘            └────────┬─────────┘
                                                                   │ implements
                                                          ┌────────┴────────┐
                                                          │ SerialOtaLogger │
                                                          └─────────────────┘
```

| Class / interface   | Responsibility                                                        |
| ------------------- | --------------------------------------------------------------------- |
| `NetworkConnection` | Interface: `begin()` starts a link, `connected()` reports its state.  |
| `WiFiConnection`    | Connects to Wi-Fi in station mode without blocking.                   |
| `UpdateService`     | Interface: `begin()` starts a service, `handle()` keeps it running.   |
| `OTA`               | Configures and runs `ArduinoOTA`, and forwards its events.            |
| `OtaEventListener`  | Interface for observers of upload events. Every method is optional.   |
| `SerialOtaLogger`   | Listener that prints events to any `Print` stream.                    |
| `OtaUpdater`        | Waits for the network, starts the update service once, then services it. |

## Usage

### With `OtaUpdater` (recommended)

`OtaUpdater` replaces the usual `loop()` boilerplate: wait for the network,
start OTA exactly once, then call `handle()` on every iteration. Check its
progress with `state()`:

```cpp
switch (updater.state()) {
    case OtaUpdater::State::Idle:              break; // begin() not called yet
    case OtaUpdater::State::ConnectingNetwork: break; // waiting for Wi-Fi
    case OtaUpdater::State::Ready:             break; // OTA is running
    case OtaUpdater::State::Failed:            break; // invalid configuration
}
```

### Without `OtaUpdater`

You can also call the lower-level classes yourself:

```cpp
WiFiConnection wifi("ssid", "wifi-password");
OTA ota("my-device", "ota-password");

void setup() {
    wifi.begin();
}

void loop() {
    if (!ota.started() && wifi.connected()) {
        ota.begin();
    }
    ota.handle(); // does nothing until begin() succeeds
}
```

### Reacting to OTA events

Derive from `OtaEventListener` and override only the events you need:

```cpp
class SafeShutdown : public OtaEventListener {
public:
    void onOtaStart(OtaUpdateType) override { stopMotors(); }
    void onOtaError(OtaError) override      { resumeMotors(); }
};

SafeShutdown shutdown;
OTA ota("my-device", "ota-password", &shutdown);
```

`OTA` holds one listener. To combine behaviors, chain listeners: one
listener forwards each event to the next. See
[`examples/CustomListener`](examples/CustomListener/CustomListener.ino).

### Using another network

Implement `NetworkConnection` and pass your class to `OtaUpdater`:

```cpp
class EthernetConnection : public NetworkConnection {
public:
    bool begin() override { /* start ETH */ return true; }
    bool connected() const override { return /* link up and has IP */ true; }
};
```

## API reference

### `WiFiConnection : NetworkConnection`

| Member                                                    | Description |
| --------------------------------------------------------- | ----------- |
| `WiFiConnection(const char* ssid, const char* password)`  | Copies the credentials. Use an empty or `nullptr` password for an open network. |
| `bool begin()`                                            | Starts connecting in station mode and returns at once. Returns `false` if the SSID is empty. Calling it again does not restart an attempt in progress. |
| `bool connected() const`                                  | `true` once `begin()` has been called and the board is connected. |

### `OTA : UpdateService`

| Member | Description |
| ------ | ----------- |
| `OTA(const char* hostname, const char* password, OtaEventListener* listener = nullptr)` | Copies the hostname and the OTA password. Both are required. The listener is optional. |
| `void setListener(OtaEventListener* listener)` | Replaces the listener, or removes it if you pass `nullptr`. You can call it at any time. |
| `void setPort(uint16_t port)` | Changes the OTA TCP port. Call it before `begin()`. The defaults are 8266 on ESP8266 and 3232 on ESP32. |
| `bool begin()` | Starts `ArduinoOTA`. Returns `false` if the hostname or password is empty. Once OTA is running, it does nothing and returns `true`. |
| `void handle()` | Processes OTA traffic. Call it often from `loop()`. It does nothing before `begin()` succeeds. |
| `bool started() const` | `true` after `begin()` succeeds. |

### `OtaEventListener`

| Callback | When it is called |
| -------- | ----------------- |
| `void onOtaStart(OtaUpdateType type)` | An upload was accepted. `type` is `Firmware` or `Filesystem`. |
| `void onOtaProgress(unsigned int progress, unsigned int total)` | A chunk was written. Both values are in bytes. |
| `void onOtaEnd()` | The upload succeeded. The board reboots right after this call. |
| `void onOtaError(OtaError error)` | The upload failed. `error` is one of `Auth`, `Begin`, `Connect`, `Receive`, `End` or `Unknown`. |

Callbacks run inside `OTA::handle()`. Keep them short and non-blocking.

### `SerialOtaLogger : OtaEventListener`

| Member | Description |
| ------ | ----------- |
| `explicit SerialOtaLogger(Print& output)` | Writes events to `output`, for example `Serial`. |
| `static const char* describe(OtaError error)` | Returns a short English description of an error. |

### `OtaUpdater`

| Member | Description |
| ------ | ----------- |
| `OtaUpdater(NetworkConnection& network, UpdateService& service)` | Stores references to both objects. Both must outlive the updater. |
| `bool begin()` | Starts the network. Returns `false` and moves to `Failed` if the network refuses to start. |
| `void handle()` | Call it on every `loop()`. It starts the service on the first connection, then calls `service.handle()`. |
| `State state() const` | Returns `Idle`, `ConnectingNetwork`, `Ready` or `Failed`. |
| `bool ready() const` | Same as `state() == State::Ready`. |

## Project layout

```
library.properties   Arduino library metadata
keywords.txt         IDE syntax highlighting
src/                 Library sources
examples/BasicOTA    Minimal sketch using OtaUpdater
examples/CustomListener  Custom listener + lower-level API
```

## License

This repository does not include a license file yet. Until one is added,
all rights are reserved by the author.
