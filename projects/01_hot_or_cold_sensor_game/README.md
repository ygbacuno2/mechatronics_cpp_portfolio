# Project Name: Hot-or-Cold Sensor Feedback Game

## 1. Problem & Objective
- **Goal:** Translate a 0–1000 number-guessing game into a real-time hardware feedback loop using an analog knob, LEDs, and a piezo buzzer.
- **Engineering parallel:** Mirrors closed-loop proximity or alignment feedback where sensor error drives visual and audio alerts.

## 2. Circuit & Mechanical / CAD Setup
- **Simulator / Hardware:** Wokwi (Arduino Uno)
- **Connections:** Potentiometer (`5V`, `GND`, `SIG -> A0`), Buzzer (`Pin 8 -> GND`), Green LED (`Pin 9` via `220Ω` resistor -> `GND`), Red LED (`Pin 10` via `220Ω` resistor -> `GND`).
- **CAD / Enclosure notes:** N/A (simulation stage; add FreeCAD part/assembly notes once built physically).

## 3. C++ Control Logic
- Reads `analogRead(POT_PIN)` (`0–1023`) and scales it via `map()` to `0–1000`.
- Computes `error = abs(guess - targetPos)` and evaluates non-overlapping `if / else if` bands (`<= 15`, `<= 100`, `<= 300`, and `> 300`) to control LED states and buzzer tone/cadence.

## 4. What Broke & How I Fixed It
- **Issue:** Chained inequalities like `300 < x <= 500` do not behave as compound math intervals in C++.
- **Fix:** Used `abs()` error thresholds with ordered `else if` branches so each zone is mutually exclusive.
- **Remaining limitation:** `delay()` pauses the loop during tone intervals; next upgrade is `millis()` non-blocking timing.
