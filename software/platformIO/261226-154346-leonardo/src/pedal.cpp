#include "pedal.h"
#include <Arduino.h>
#include "gaussian.h"

pedal::pedal(int AnalogPin, float sigma) : AnalogPin(AnalogPin){
  pinMode(AnalogPin, INPUT);
  gaussianKernel(gaussianWeights, sigma, kernelSize);
}

void pedal::minCalibration(){
  // Take an average of all readings in a set amount of time. We assume that the user doesnt move on the pedals when this function is ran

  // Should be rewritten to just use already read samples
  int sampleCount = 0;

  unsigned long readingSum = 0;
  unsigned long calibrationStart = millis();

  // Take the average of all the reading in a second and return it
  while ((millis() - calibrationStart) < pedal::millisForMinCalibration){
    readingSum += analogRead(pedal::AnalogPin);
    sampleCount += 1;
  }

  pedal::pedalMin = readingSum / sampleCount;
  pedal::pedalMax = pedal::pedalMin + 100; // Max should always be above the minimum
}

void pedal::maxCalibration(){
  // Checks if the proccessed reading has hit a new maximum

  int latest = pedal::ProccessedReadings[kernelSize -1];

  if (latest > pedal::pedalMax){
    pedal::pedalMax = latest;
  }
}

int pedal::getFilteredValue(){
  // Moves the data in the data array one point forward, registering the input and saving the rest for later use

  for (int i = 0; i < pedal::kernelSize; i++){
    if (i == pedal::kernelSize - 1){
      pedal::AnalogReadings[i] = analogRead(pedal::AnalogPin);
    }
    else{ 
      pedal::AnalogReadings[i] = pedal::AnalogReadings[i + 1];
    } 
  }

  float newWeighted = applyWeight(AnalogReadings, gaussianWeights, kernelSize);
  
  for (int i = 0; i < pedal::kernelSize; i++){
    if (i == pedal::kernelSize - 1){
      pedal::ProccessedReadings[i] = newWeighted;
    }
    else{ 
      pedal::ProccessedReadings[i] = pedal::ProccessedReadings[i + 1];
    } 
  }

  int currentIndex = pedal::kernelSize - 1;

  return pedal::ProccessedReadings[currentIndex];
}