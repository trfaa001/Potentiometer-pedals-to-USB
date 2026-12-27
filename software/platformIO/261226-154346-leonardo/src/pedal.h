#pragma once

class pedal {
  public:
    pedal(int AnalogPin, float sigma = 2.0);

    void minCalibration();
    void maxCalibration();
    int getFilteredValue();

    int pedalMax;
    int pedalMin;

  private:
    static constexpr int millisForMinCalibration = 1000;

    static constexpr int kernelSize = 5;

    const int AnalogPin;

    float gaussianWeights[kernelSize];

    float AnalogReadings[kernelSize] = {0};

    float ProccessedReadings[kernelSize] = {0};
};