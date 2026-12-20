#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>

#define REGISTER_WIDTH 8U

bool extract_field(
    uint8_t reg,
    uint8_t position,
    uint8_t width,
    uint8_t *field_value)
{
    if (field_value == NULL)
    {
        return false;
    }
    if (position >= REGISTER_WIDTH)
    {
        return false;
    }
    if ((width == 0U) || width > REGISTER_WIDTH)
    {
        return false;
    }
    if ((width + position) > REGISTER_WIDTH)
    {
        return false;
    }
    const uint8_t mask = (uint8_t)((1U << width) - 1UL);

    *field_value = (uint8_t)((reg >> position) & mask);

    return true;
}

int main(void)
{

    const uint8_t status_register = 0xB7U; // 1011 0111
    uint8_t field_value = 0U;              // 00000001

    printf("Status Register : 0x%02" PRIX8 "\n", status_register);

    if (extract_field(status_register, 6U, 2U, &field_value))
    {
        printf("Operating Mode : 0x%02" PRIX8 "\n", field_value);
    }
    else
    {
        printf("Extraction Failed\n");
    }

    if (extract_field(status_register, 4U, 2U, &field_value))
    {
        printf("Motor Speed Level : 0x%02" PRIX8 "\n", field_value);
    }
    else
    {
        printf("Extraction Failed\n");
    }

    if (extract_field(status_register, 0U, 1U, NULL))
    {
        printf("Extraction Succesfull");
    }
    else
    {
        printf("NULL Pointer : Extraction Failed\n");
    }

    printf("Finale Status Register : 0x%02" PRIX8 "\n", status_register);

    return 0;
}