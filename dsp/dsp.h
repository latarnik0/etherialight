#ifndef DSP_H
#define DSP_H

#include <stdint.h>

#define DDS_RESOLUTION 4096

struct NCO
{
    uint32_t phaseStep;
    uint32_t phase;
};

int32_t mixWavesIntoOne(int32_t wave1, int32_t wave2, int32_t wave3, uint32_t sensorReading);
int32_t lowPassFilter(int32_t sumOfWaves, uint32_t sensorReading);
int32_t reverbEffect(int32_t sumOfWaves, uint32_t sensorReading);
int32_t chorusEffect(int32_t sumOfWaves, uint32_t sensorReading);

#endif
