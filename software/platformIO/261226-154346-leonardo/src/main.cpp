#include <Joystick.h>
#include <Arduino.h>
#include <pedal.h>

Joystick_ Joystick(JOYSTICK_DEFAULT_REPORT_ID,JOYSTICK_TYPE_GAMEPAD,
  0, 0,                    // Button Count, Hat Switch Count
  false, false, false,     // No x, Y or Z
  true, true, true,        // Rx, Ry, or Rz
  false, false,            // No rudder or throttle
  false, false, false);    // No accelerator, brake, or steering

pedal pedals[] = {pedal(A0), pedal(A1), pedal(A2)};

void setRangeForAxis(){
  // Sets the range for the pedals

  Joystick.setRxAxisRange(pedals[0].pedalMin, pedals[0].pedalMax);
  Joystick.setRyAxisRange(pedals[1].pedalMin, pedals[1].pedalMax);
  Joystick.setRzAxisRange(pedals[2].pedalMin, pedals[2].pedalMax);
}

void minCalibration(){
  // Finds the minimum reading from the pedals

  for (pedal& pedal : pedals){
    pedal.minCalibration();
  }

  setRangeForAxis();
}

void maxCalibration(){
  // Checks if a new max value have been hit

  for (pedal& pedal : pedals){
    pedal.maxCalibration();
  }

  setRangeForAxis();
}

void setAxis(){
  // Sets the axis for HID

  Joystick.setRxAxis(pedals[0].getFilteredValue());
  Joystick.setRyAxis(pedals[1].getFilteredValue());
  Joystick.setRzAxis(pedals[2].getFilteredValue());
}

void setup() {
  Serial.begin(115200);

  Joystick.begin(); // Begin the joystick library

  minCalibration();
}

void loop() {
  maxCalibration();

  setAxis();
}