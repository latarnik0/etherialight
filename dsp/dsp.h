#ifndef DSP_H
#define DSP_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define LUT_SIZE 4096
#define LUT_SHIFT 20

static int16_t SINE_LUT[LUT_SIZE];
static const uint16_t DAC_SAMPLING_FREQ = 44100; // in Hz

typedef struct
{
    uint32_t phaseStep;
    uint32_t phase;
} NCO;

void writeWavHeader(FILE *file, uint32_t numSamples);
void initSineLut(void);
void ncoInit(NCO *nco, double freqHz);
int16_t ncoNextSample(NCO *nco);
int32_t mixWavesIntoOne(int32_t wave1, int32_t wave2, int32_t wave3, uint32_t sensorReading);
int32_t lowPassFilter(int32_t sumOfWaves, uint32_t sensorReading);
int32_t reverbEffect(int32_t sumOfWaves, uint32_t sensorReading);
int32_t chorusEffect(int32_t sumOfWaves, uint32_t sensorReading);

#endif
