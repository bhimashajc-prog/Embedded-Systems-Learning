#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main(void)
{
    uint8_t gpio_register = 0x96U;
    printf("GPIO Register : 0x%02" PRIX8 "\n",
           gpio_register);

    for (uint8_t bit_position = 0U; bit_position < 8U; bit_position++)
    {

        const uint8_t bit_statues = (uint8_t)((gpio_register >> bit_position) & 1);
        printf("Bit %" PRIu8 ": 0x%02" PRIX8 "\n", bit_position, bit_statues);
    }
    return 0;
}