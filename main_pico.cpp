/*
*
* snake_case is for built-in pico functions
* camelCase is for functions created by user
*
*/

#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/binary_info.h"
#include "hardware/i2c.h"

// I2C running at 400KHz.
#define I2C_PORT i2c0
#define I2C_SDA 8 // GPIO8
#define I2C_SCL 9 // GPIO9

static constexpr int BH1750_DATA_BUFFER_SIZE = 2;

void processLightSensorData(uint8_t addr, char dataBuffer[BH1750_DATA_BUFFER_SIZE])
{
    uint16_t raw = ((uint16_t)dataBuffer[0] << 8) | dataBuffer[1];
    uint32_t lux = ((uint32_t)raw * 5) / 6;
}

void setupPicoI2C()
{
    // I2C Initialisation. Using it at 400Khz.
    i2c_init(I2C_PORT, 400*1000);
    
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);
}

bool isAddrReserved(uint8_t addr)
{
    return (addr & 0x78) == 0 || (addr & 0x78) == 0x78;
}

int main()
{
    stdio_init_all();
    setupPicoI2C();

    bi_decl(bi_2pins_with_func(I2C_SDA, I2C_SCL, GPIO_FUNC_I2C));

    while (!stdio_usb_connected())
    {
        sleep_ms(100);
    }

    while (true)
    {
        printf("\nI2C Bus Scan\n");
        printf("   0 1 2 3 4 5 6 7 8 9 A B C D E F\n");

        for (int addr = 0; addr < (1 << 7); ++addr)
        {
            if (addr % 16 == 0)
            {
                printf("%02x ", addr);
            }
            int ret;
            uint8_t rxdata;
            if (isAddrReserved(addr))
                ret = PICO_ERROR_GENERIC;
            else
                ret = i2c_read_blocking(I2C_PORT, addr, &rxdata, 1, false);

            printf(ret < 0 ? "." : "@");
            printf(addr % 16 == 15 ? "\n" : " ");
        }
        printf("Done.\n");
        sleep_ms(3000);
    }
}
