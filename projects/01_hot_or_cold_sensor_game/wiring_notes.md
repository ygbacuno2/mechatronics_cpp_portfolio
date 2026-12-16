/*
Potentiometer: VCC -> 5V, GND -> GND, SIG -> A0

Piezo Buzzer: + -> Pin 8, - -> GND

Green LED: Anode -> 220Ω resistor -> Pin 9, Cathode -> GND

Red LED: Anode -> 220Ω resistor -> Pin 10, Cathode -> GND
*/

{
  "version": 1,
  "author": "Youi Gaite Bacuño",
  "editor": "wokwi",
  "parts": [
    { "type": "wokwi-arduino-uno", "id": "uno", "top": 0, "left": 0, "attrs": {} },
    { "type": "wokwi-potentiometer", "id": "pot1", "top": 238.7, "left": -29, "attrs": {} },
    {
      "type": "wokwi-buzzer",
      "id": "bz1",
      "top": -98.7,
      "left": 321.3,
      "rotate": 90,
      "attrs": { "volume": "0.1" }
    },
    {
      "type": "wokwi-led",
      "id": "led1",
      "top": -214.8,
      "left": -159.4,
      "attrs": { "color": "red", "flip": "1" }
    },
    {
      "type": "wokwi-led",
      "id": "led2",
      "top": -214.8,
      "left": -73,
      "attrs": { "color": "green", "flip": "1" }
    },
    {
      "type": "wokwi-resistor",
      "id": "r1",
      "top": -92.6,
      "left": -173.65,
      "rotate": 270,
      "attrs": { "value": "220" }
    },
    {
      "type": "wokwi-resistor",
      "id": "r2",
      "top": -92.6,
      "left": -87.25,
      "rotate": 270,
      "attrs": { "value": "220" }
    }
  ],
  "connections": [
    [ "pot1:SIG", "uno:A0", "green", [ "v76.8", "h220.4" ] ],
    [ "pot1:GND", "uno:GND.3", "black", [ "v96", "h163.2" ] ],
    [ "pot1:VCC", "uno:5V", "red", [ "v57.6", "h133.6" ] ],
    [ "led1:A", "r1:2", "red", [ "v0" ] ],
    [ "led2:A", "r2:2", "green", [ "v0" ] ],
    [ "r2:1", "uno:9", "green", [ "h0" ] ],
    [ "r1:1", "uno:10", "red", [ "h0", "v9.6", "h297.6" ] ],
    [ "led1:C", "uno:GND.1", "black", [ "v144", "h240" ] ],
    [ "led2:C", "uno:GND.1", "black", [ "v144", "h153.6" ] ],
    [ "bz1:2", "uno:8", "red", [ "v0", "h-173.2" ] ],
    [ "bz1:1", "uno:GND.1", "black", [ "h-201.6" ] ]
  ],
  "dependencies": {}
}
