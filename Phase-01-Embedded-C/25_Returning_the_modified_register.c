#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define LED_MASK (01U << 0U)

uint8_t set_bit(uint8_t reg, uint8_t mask)
{
    reg |= mask;
    return reg;
}

int main(void)
{
    uint8_t gpio_register = 0x00U;
    printf("Before Function : 0x%02" PRIX8 "\n", gpio_register);

    gpio_register = set_bit(gpio_register, LED_MASK);

    printf("After Function : 0x%02" PRIX8 "\n", gpio_register);

    return 0;
}