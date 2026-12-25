# SOS Beacon with Mode Button

An Arduino Uno LED beacon with four modes, built in Wokwi for GDSC Embedded Inductions (Beginner Task 1). It uses `millis()` for all timing.

![Circuit diagram](docs/circuit.png)

- [Run it on Wokwi](https://wokwi.com/projects/484308960445861889)
- [Demo video](https://youtu.be/AKie-ZxCl4w)

## How to use

Press the green play button in Wokwi, then click the push button to change modes.

| Mode | LED |
|------|-----|
| 0 (start) | SOS |
| 1 | Slow blink |
| 2 | Fast blink |
| 3 | Off |

## Pin connections

| Arduino pin | Connected to |
|-------------|--------------|
| 8 | 220 Ω resistor, then LED, then GND |
| 2 | Push button, then GND |

## Files

- `sos_beacon/sos_beacon.ino` is the code
- `sos_beacon/diagram.json` is the Wokwi circuit
