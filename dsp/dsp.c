#include "dsp.h"

static int16_t SINE_LUT[DDS_RESOLUTION];

int32_t mixWavesIntoOne(int32_t wave1, int32_t wave2, int32_t wave3, uint32_t sensorReading)
{
    (void)sensorReading;
    return (wave1 + wave2 + wave3) / 3;
}

int32_t lowPassFilter(int32_t sumOfWaves, uint32_t sensorReading)
{
    (void)sumOfWaves;
    (void)sensorReading;
    return 0;
}

int32_t reverbEffect(int32_t sumOfWaves, uint32_t sensorReading)
{
    (void)sumOfWaves;
    (void)sensorReading;
    return 0;
}

int32_t chorusEffect(int32_t sumOfWaves, uint32_t sensorReading)
{
    (void)sumOfWaves;
    (void)sensorReading;
    return 0;
}
