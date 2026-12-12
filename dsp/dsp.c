#include <stdint.h>
#include <math.h>

#include "dsp.h"
#include "components/dynamic_array.h"

#define LUT_SIZE 4096
#define LUT_SHIFT 20

static int16_t SINE_LUT[LUT_SIZE];
static const uint16_t DAC_SAMPLING_FREQ = 44100; // in Hz

void initSineLut(void)
{
    for(int i=0; i<LUT_SIZE; i++)
    {
        double angle = (2.0 * M_PI * i) / LUT_SIZE;
        SINE_LUT[i] = (int16_t)(sin(angle) * 32767.0);
    }
}

void ncoInit(NCO *nco, double freqHz)
{
    nco->phase = 0;
    nco->phaseStep = (uint32_t)((freqHz * 4294967296.0) / DAC_SAMPLING_FREQ);
}

int16_t ncoNextSample(NCO *nco)
{
    nco->phase += nco->phaseStep;
    return SINE_LUT[nco->phase >> LUT_SHIFT];
}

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
