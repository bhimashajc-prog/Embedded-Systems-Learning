#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>

#define LED_MASK 0x01U
#define MOTOR_MASK 0x02U
#define FAN_MASK 0x04U

bool is_bit_set(uint8_t *reg, uint8_t mask)
{
    if (reg == NULL)
    {
        return false;
    }
    *reg |= mask;
    return reg;
}

int main(void)
{
    uint8_t gpio_register = 0x00U;
    printf("Initial Register : 0x%02" PRIX8 "\n", gpio_register);

    if (is_bit_set(&gpio_register, LED_MASK))
    {
        printf("LED Enable : SUCCESS\n");
    }
    else
    {
        printf("LED Enable : FAILED\n");
    }
    printf("Register : 0x%02" PRIX8 "\n", gpio_register);
    if (is_bit_set(NULL, MOTOR_MASK))
    {
        printf("MOTOR Enable : SUCCESS\n");
    }
    else
    {
        printf("MOTOR Enable : FAILED\n");
    }
    printf("Register : 0x%02" PRIX8 "\n", gpio_register);
    if (is_bit_set(&gpio_register, FAN_MASK))
    {
        printf("Fan Enable : SUCCESS\n");
    }
    else
    {
        printf("Fan Enable : FAILED\n");
    }
    printf("Final Register : 0x%02" PRIX8 "\n", gpio_register);

    return 0;
}