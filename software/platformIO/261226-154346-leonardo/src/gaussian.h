#pragma once

void gaussianKernel(float* kernel, float sigma, int kernelSize);

float applyWeight(const float* data, const float* weight, int size);