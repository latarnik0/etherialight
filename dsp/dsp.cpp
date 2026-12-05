#include <stdio.h>
#include "pico/stdlib.h"
#include "dsp.hpp"

int32_t mixWavesIntoOne(int32_t wave1, int32_t wave2, int32_t wave3, uint32_t sensorReading)
{
    return (wave1 + wave2 + wave3) / 3; // 3 is a magic number for now - fix later
}

int32_t lowPassFilter(int32_t sumOfWaves, uint32_t sensorReading)
{
    return 0;
}

int32_t reverbEffect(int32_t sumOfWaves, uint32_t sensorReading)
{
    return 0;
}

int32_t chorusEffect(int32_t sumOfWaves, uint32_t sensorReading)
{
    return 0;
}