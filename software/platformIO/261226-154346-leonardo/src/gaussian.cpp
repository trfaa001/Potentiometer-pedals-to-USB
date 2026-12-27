#include "gaussian.h"
#include <math.h>

void gaussianKernel(float* kernel, float sigma, int kernelSize) {
    // Calculate the gaussian kernel. Could make the code faster by making this only run when sigma is changed
    // Need to use pointer to kernel as cpp dont allow to return arrays

    // Implementation is translation of w3school's: https://www.geeksforgeeks.org/machine-learning/gaussian-kernel/

    float kernelSum = 0;

    for (int i = 0; i < kernelSize; i++) {
        float x = i - kernelSize / 2;
        kernel[i] = exp(-(pow(x, 2)) / (2 * pow(sigma, 2)));
        kernelSum += kernel[i];
    }
    for (int i = 0; i < kernelSize; i++) { // normalize the kernel
        kernel[i] /= kernelSum;
    }
}

float applyWeight(const float* data, const float* weight, int size) {
  // Finds a weighted average of the data
  
  float sum = 0;

  for (int i = 0; i < size; i++) {
    sum += data[i] * weight[i];
  }
  return sum;
}