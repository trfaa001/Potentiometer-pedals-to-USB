# DIY USB Game Pedals with Arduino & Logitech G29 Wiring

This project turns three potentiometers into fully functional USB game pedals (clutch, brake, accelerator) using an atmega32u4 and the [Arduino Joystick Library](https://github.com/MHeironimus/ArduinoJoystickLibrary).

---

## Features
- Weighted averaging of inputs
- Automatic min/max calibration at startup and during use, so theres no time spent setting min/max settings ingame
- Compatible with Logitech G29 pedal wiring (KiCad schematic included)

---

## Software
Recommended to use the code in /software/platformIO as the code written in Arduino IDE is a little messy