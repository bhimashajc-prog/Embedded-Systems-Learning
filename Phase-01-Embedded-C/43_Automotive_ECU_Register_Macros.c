#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define HEADLIGHT_MASK (UINT32_C(1) << 0U)
#define COOLING_FAN_MASK (UINT32_C(1) << 7U)
#define FUEL_PUMP_MASK (UINT32_C(1) << 15U)
#define ABS_MASK (UINT32_C(1) << 31U)

#define SET_BITS(reg, mask) ((reg) |= (mask))
#define CLEAR_BITS(reg, mask) ((reg) &= ~(mask))
#define TOGGLE_BITS(reg, mask) ((reg) ^= (mask))
#define CHECK_BITS(reg, mask) (((reg) & (mask)) != 0U)

int main(void)
{
    uint32_t ecu_register = 0U;
    printf("Initial Register: 0x%08" PRIX32 "\n\n", ecu_register);

    SET_BITS(ecu_register, HEADLIGHT_MASK | COOLING_FAN_MASK | FUEL_PUMP_MASK | ABS_MASK);
    printf("All Enabled : 0x%08" PRIX32 "\n\n", ecu_register);

    const uint32_t fan_and_pump = COOLING_FAN_MASK | FUEL_PUMP_MASK;
    CLEAR_BITS(ecu_register, fan_and_pump);
    printf("Disabled : 0x%08" PRIX32 "\n\n", ecu_register);

    TOGGLE_BITS(ecu_register, ABS_MASK);
    printf("Toggled : 0x%08" PRIX32 "\n\n", ecu_register);

    if (CHECK_BITS(ecu_register, HEADLIGHT_MASK))
    {
        printf("Headlight Status : Enabled\n");
    }
    else
    {
        printf("Headlight Status : Disabled\n");
    }

    if (CHECK_BITS(ecu_register, ABS_MASK))
    {
        printf("ABS Status : Enabled\n");
    }
    else
    {
        printf("ABS Status : Disabled\n");
    }

    return 0;
}