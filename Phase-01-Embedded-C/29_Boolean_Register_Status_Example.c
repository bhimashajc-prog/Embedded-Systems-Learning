#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>

#define MOTOR_MASK 0x01U
#define FAN_MASK 0x02U
#define SENSOR_MASK 0x04U

bool is_bits_set(uint8_t reg, uint8_t mask)
{
    return ((reg & mask) != 0U);
}

bool are_all_bits_set(uint8_t reg, uint8_t mask)
{
    return ((reg & mask) == mask);
}

bool are_any_bits_set(uint8_t reg, uint8_t mask)
{
    return ((reg & mask) != 0U);
}

bool are_all_bits_clear(uint8_t reg, uint8_t mask)
{
    return ((reg & mask) == 0U);
}

int main(void)
{
    uint8_t status_register = 0x05U;
    printf("Status Register : 0x%02" PRIX8 "\n", status_register);

    const uint8_t fan_and_motor = MOTOR_MASK | FAN_MASK;

    if (is_bits_set(status_register, MOTOR_MASK))
    {
        printf("Motor Enabled\n");
    }
    else
    {
        printf("Motor Disabled\n");
    }
    if (are_all_bits_set(status_register, fan_and_motor))
    {
        printf("Motor and Fan Both Enabled\n");
    }
    else
    {
        printf("Motor and Fan Both Disabled\n");
    }
    if (are_any_bits_set(status_register, fan_and_motor))
    {
        printf("At least One Component Is Enabled\n");
    }
    else
    {
        printf("Both Component Is Disabled\n");
    }
    if (are_all_bits_clear(status_register, fan_and_motor))
    {
        printf("All Selected Components Disabled\n");
    }
    else
    {
        printf("Selected Components Not All Disabled\n");
    }
    printf("Final Register : 0x%02" PRIX8 "\n", status_register);

    return 0;
}