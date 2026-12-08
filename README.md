# ESP32 RS485 Treadmill Monitor

An ESP32 sketch that monitors treadmill data received through an RS485 interface and reports treadmill status over USB serial.

## Features

- Monitors treadmill activity through UART2
- Detects start or running state
- Detects stopped state after inactivity
- Supports automatic RS485 modules and modules with DE/RE control
- Sends status commands to the serial monitor

## Status Commands

| Command | Meaning |
|---|---|
| `*A#` | Treadmill is walking or running |
| `*S#` | Treadmill stopped |

## Hardware Pinout

| Function | ESP32 GPIO |
|---|---:|
| RS485 RX | 16 |
| RS485 TX | 17 |
| DE/RE control | 4 |
| USB serial | USB |

Set `DE_RE_PIN` to `-1` when using an automatic RS485 module.

## Serial Settings

- RS485 interface: 9600 baud
- Serial format: `8N1`
- USB serial monitor: 115200 baud

## How It Works

The ESP32 reads data arriving through UART2.

- When data is received for the first time, the sketch enters the running state and sends `*A#`.
- If no RS485 data is received for two seconds, the sketch enters the stopped state and sends `*S#`.
- `*A#` and `*S#` are transmitted only once per state change.

## Configuration

The following values can be changed in the sketch:

```cpp
#define RX2_PIN 16
#define TX2_PIN 17
#define DE_RE_PIN 4
#define TREADMILL_BAUD 9600
#define STOP_TIMEOUT_MS 2000
