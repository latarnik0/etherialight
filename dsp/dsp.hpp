#include <stdio.h>
#include "pico/stdlib.h"

static constexpr int DDS_RESOLUTION = 4096;
static int16_t SINE_LUT[DDS_RESOLUTION];

struct NCO
{
    uint32_t phaseStep;
    uint32_t phase;
};

int32_t mixWavesIntoOne(int32_t wave1, int32_t wave2, int32_t wave3, uint32_t sensorReading);
int32_t lowPassFilter(int32_t sumOfWaves, uint32_t sensorReading);
int32_t reverbEffect(int32_t sumOfWaves, uint32_t sensorReading);
int32_t chorusEffect(int32_t sumOfWaves, uint32_t sensorReading);