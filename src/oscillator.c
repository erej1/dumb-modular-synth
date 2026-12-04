#include "../headers/oscillator.h"

float generate_sine(float frequency, float phase, float amplitude, float time) {
    return amplitude * sinf(2 * M_PI * frequency * time + phase);
}