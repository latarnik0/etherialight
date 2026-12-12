#include <stdint.h>
#include <math.h>

#include "dsp.h"

void writeWavHeader(FILE *file, uint32_t numSamples)
{
    uint32_t dataSize   = numSamples * sizeof(int16_t);
    uint32_t chunkSize  = 36 + dataSize;
    uint32_t fmtSize    = 16;
    uint16_t audioFmt   = 1; // 1 = PCM (nieskompresowany)
    uint16_t channels   = 1; // Mono
    uint32_t sampleRate = DAC_SAMPLING_FREQ;
    uint32_t byteRate   = DAC_SAMPLING_FREQ * channels * sizeof(int16_t);
    uint16_t blockAlign = channels * sizeof(int16_t);
    uint16_t bitsPerSmp = 16;

    fwrite("RIFF", 1, 4, file);
    fwrite(&chunkSize,  4, 1, file);
    fwrite("WAVE", 1, 4, file);
    fwrite("fmt ", 1, 4, file);
    fwrite(&fmtSize,    4, 1, file);
    fwrite(&audioFmt,   2, 1, file);
    fwrite(&channels,   2, 1, file);
    fwrite(&sampleRate, 4, 1, file);
    fwrite(&byteRate,   4, 1, file);
    fwrite(&blockAlign, 2, 1, file);
    fwrite(&bitsPerSmp, 2, 1, file);
    fwrite("data", 1, 4, file);
    fwrite(&dataSize,   4, 1, file);
}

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
