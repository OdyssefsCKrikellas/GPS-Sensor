🌐 **Language / Γλώσσα:** **English** | [Ελληνικά](README_GR.md)

# GPSSensor Driver (Arduino Uno + NEO-6M)

## Overview
Object-oriented, non-blocking C++ driver for the **NEO-6M** GPS module.  
Designed with `Stream&` dependency injection so it is decoupled from any specific serial interface and easily portable to other MCUs.

## Project Structure
- `GPS/GPSSensor.h` — Class declarations (`GPSSensor` & `RTCData`)
- `GPS/GPSSensor.cpp` — Driver implementation (non-blocking `update()` and getters)
- `GPS/GPS.ino` — Example test sketch with non-blocking `millis()` output
- `gps.png` — Breadboard & voltage divider schematic

## Dependencies (Arduino Library Manager)
- **TinyGPSPlus** (by Mikal Hart)
- **AltSoftSerial** (by Paul Stoffregen)

## Hardware Connections (Arduino Uno)

| NEO-6M Pin | Arduino Uno Pin | Note |
| :--- | :--- | :--- |
| `VCC` | `5V` | Power supply |
| `GND` | `GND` | Common ground |
| `TX` | `D8` | `AltSoftSerial RX` (direct connection) |
| `RX` | `D9` | `AltSoftSerial TX` via `1 kΩ / 2.2 kΩ` voltage divider (~3.4V) |

![Wiring Diagram](wiring_diagram.jpg)

## Usage
1. Open `GPS/GPS.ino` in the Arduino IDE.
2. Install `TinyGPSPlus` and `AltSoftSerial` via Library Manager.
3. Upload the sketch to the Arduino Uno.
4. Open the **Serial Monitor** at **`115200 baud`** (the GPS communicates at `9600 baud`).

## Sample Output
```text
Fix: YES | Sats: 8 | CordX: xx.xxxxxx | CordY: xx.xxxxxx | Speed: 0.02 km/h (0.01 m/s) | UTC: 21/12/2026 15:54:06
Fix: YES | Sats: 8 | CordX: xx.xxxxxx | CordY: xx.xxxxxx | Speed: 0.00 km/h (0.00 m/s) | UTC: 21/12/2026 15:54:11
Fix: YES | Sats: 8 | CordX: xx.xxxxxx | CordY: xx.xxxxxx | Speed: 0.00 km/h (0.00 m/s) | UTC: 21/12/2026 15:54:17
```
