# Project Name: Hot-or-Cold Sensor Feedback Game

## 1. Problem & Objective
- **Goal:** Translate a 0–1000 number-guessing game into a real-time hardware feedback loop using an analog knob, LEDs, and a piezo buzzer.
- **Engineering parallel:** Mirrors closed-loop proximity or alignment feedback where sensor error drives visual and audio alerts.

## 2. Circuit & Mechanical / CAD Setup
- **Simulator / Hardware:** Wokwi (Arduino Uno)
- **Current connections (tested):** Potentiometer (`5V`, `GND`, `SIG -> A0`).
- **Next wiring stage (Stage 3):** Piezo buzzer (`Pin 8 -> GND`), Green LED (`Pin 9` via `220Ω` resistor -> `GND`), and Red LED (`Pin 10` via `220Ω` resistor -> `GND`).
- **CAD / Enclosure notes:** N/A (simulation stage; add FreeCAD part/assembly notes once built physically).

## 3. C++ Control Logic
- `readGuess()` reads `analogRead(POT_PIN)` (`0–1023`) and returns the scaled `0–1000` value via `map()`.
- `calcError(int x, int y)` computes `abs(x - y)` as the distance from `target` (`640`).
- `loop()` evaluates non-overlapping `if / else if` bands (`<= 15` On Target, `<= 100` Very Hot, `<= 300` Warm, and `else` Cold) and prints the active zone to the Serial Monitor (LED and buzzer outputs are next in Stage 3).

## 4. What Broke & How I Fixed It
- **Issue 1 (Sensor pin vs. reading):** Returning `POT_PIN` initially returned the pin number rather than calling `analogRead(POT_PIN)` and scaling it with `map()`. Fixed by reading the analog input and mapping `0–1023` to `0–1000`.
- **Issue 2 (Function parameters & string literals):** Missing parameter types in `calcError(x, y)` and unquoted status labels in `Serial.println(...)` caused compiler errors. Fixed by typing parameters (`int x, int y`) and wrapping status text in double quotes.
- **Issue 3 (Chained inequalities):** Expressions like `300 < x <= 500` do not evaluate as compound intervals in C++. Avoided by using `abs()` error thresholds with ordered `else if` branches.
- **Remaining limitation:** `delay()` pauses the loop between updates; planned upgrade is `millis()` non-blocking timing.
