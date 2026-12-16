# Project Name: Hot-or-Cold Sensor Feedback Game

## 1. Problem & Objective
- **Goal:** Translate a 0–1000 number-guessing game into a real-time hardware feedback loop using an analog knob, LEDs, and a piezo buzzer.
- **Engineering parallel:** Mirrors closed-loop proximity or alignment feedback where sensor error drives visual and audio alerts.

## 2. Circuit & Mechanical / CAD Setup
- **Simulator / Hardware:** Wokwi (Arduino Uno)
- **Connections:** Potentiometer (`5V`, `GND`, `SIG -> A0`), Piezo Buzzer (`Pin 8 -> GND`), Green LED (`Pin 9` via `220Ω` resistor -> `GND`), Red LED (`Pin 10` via `220Ω` resistor -> `GND`).
- **CAD / Enclosure notes:** N/A (simulation stage; add FreeCAD part/assembly notes once ported to hardware).

## 3. C++ Control Logic
- `readGuess()` reads `analogRead(POT_PIN)` (`0–1023`) and maps it to `0–1000`.
- `setup()` initializes `Serial` (`9600` baud), sets `OUTPUT` pins, seeds `randomSeed(analogRead(A1))`, and picks a fresh `targetPos = random(0, 1001)` on each reset.
- `calcError(int x, int y)` computes `abs(x - y)`.
- `loop()` evaluates `if / else if` error bands (`<= 15` On Target with `noTone(BUZZER_PIN)` and Green LED on; `<= 100` Very Hot; `<= 300` Warm; `else` Cold) and prints status to the Serial Monitor.

## 4. What Broke & How I Fixed It
- **Issue 1 (Pin vs. sensor value):** Returned `POT_PIN` initially instead of calling `analogRead(POT_PIN)` and `map()`.
- **Issue 2 (Function signatures & string literals):** Added parameter types to `calcError(int x, int y)` and double quotes around `Serial.println(...)` text labels.
- **Issue 3 (Chained comparisons):** Avoided `300 < x <= 500` style expressions by using ordered `if / else if` bands on `abs(x - y)`.
- **Design choice & remaining limitation:** Silenced the buzzer on target (`noTone`) to cut continuous noise; `delay()` still blocks loop timing (`millis()` left for a future session).
