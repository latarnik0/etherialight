#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "pico/stdlib.h"
#include "pico/binary_info.h"
#include "hardware/i2c.h"
#include "dsp/dsp.h"

#define I2C_PORT i2c0
#define I2C_SDA 8
#define I2C_SCL 9

#define DURATION_SEC 6
#define BH1750_DATA_BUFFER_SIZE 2

void processLightSensorData(uint8_t addr, char dataBuffer[BH1750_DATA_BUFFER_SIZE])
{
    uint16_t raw = ((uint16_t)dataBuffer[0] << 8) | dataBuffer[1];
    uint32_t lux = ((uint32_t)raw * 5) / 6;
    (void)addr;
    (void)lux;
}

void setupPicoI2C(void)
{
    i2c_init(I2C_PORT, 400 * 1000);

    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);
}

bool isAddrReserved(uint8_t addr)
{
    return (addr & 0x78) == 0 || (addr & 0x78) == 0x78;
}

int main(void)
{
    stdio_init_all();
    setupPicoI2C();

    bi_decl(bi_2pins_with_func(I2C_SDA, I2C_SCL, GPIO_FUNC_I2C));

    while (!stdio_usb_connected())
    {
        sleep_ms(100);
    }
    initSineLut();

    NCO nco1, nco2, nco3;
    ncoInit(&nco1, 144.0);
    ncoInit(&nco2, 216.0);
    ncoInit(&nco3, 324.3);

    FILE *file = fopen("chord.wav", "wb");
    if (!file) {
        printf("Nie mozna utworzyc pliku!\n");
        return 1;
    }

    uint32_t totalSamples = DAC_SAMPLING_FREQ * DURATION_SEC;
    writeWavHeader(file, totalSamples);

    for (uint32_t i = 0; i < totalSamples; i++)
    {
        int32_t s1 = ncoNextSample(&nco1);
        int32_t s2 = ncoNextSample(&nco2);
        int32_t s3 = ncoNextSample(&nco3);

        int16_t mixed = (int16_t)((s1 + s2 + s3) / 3);
        fwrite(&mixed, sizeof(int16_t), 1, file);
    }
    fclose(file);
    return 0;
}
