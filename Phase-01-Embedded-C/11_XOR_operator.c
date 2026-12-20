#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define LED_MASK  0x01U

int main(void)
{
    uint8_t control_register = 0x00U;
    printf("Initial Register : 0x%02" PRIX8 "\n", control_register);

    for (uint8_t i = 0; i < 6U; i++)
    {
        control_register ^= LED_MASK;
        if ((control_register & LED_MASK) != 0U)
        {
            printf("LED : ON\n");
        }
        else
        {
            printf("LED : OFF\n");
        }
    }

    return 0;
}