#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define LED_MASK 0x01U
#define MOTOR_MASK 0x02U

void set_bits(uint8_t *reg, uint8_t mask)
{
    *reg |= mask;
}

int main(void)
{

    uint8_t gpio_register = 0x00U;
    printf("Initial Register : 0x%02" PRIX8 "\n", gpio_register);

    set_bits(&gpio_register, LED_MASK);

    printf("After led Enable : 0x%02" PRIX8 "\n", gpio_register);

    set_bits(&gpio_register, MOTOR_MASK);

    printf("After Motor Enable : 0x%02" PRIX8 "\n", gpio_register);

    return 0;
}