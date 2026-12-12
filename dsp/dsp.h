#ifndef DSP_H
#define DSP_H

#include <stdint.h>

typedef struct
{
    uint32_t phaseStep;
    uint32_t phase;
} NCO;

void initSineLut(void);
void ncoInit(NCO *nco, double freqHz);
int16_t ncoNextSample(NCO *nco);
int32_t mixWavesIntoOne(int32_t wave1, int32_t wave2, int32_t wave3, uint32_t sensorReading);
int32_t lowPassFilter(int32_t sumOfWaves, uint32_t sensorReading);
int32_t reverbEffect(int32_t sumOfWaves, uint32_t sensorReading);
int32_t chorusEffect(int32_t sumOfWaves, uint32_t sensorReading);

#endif
