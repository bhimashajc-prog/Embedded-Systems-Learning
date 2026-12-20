#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define HEADLIGHT_MASK (UINT32_C(1) << 0U)
#define COOLING_FAN_MASK (UINT32_C(1) << 8U)
#define FUEL_PUMP_MASK (UINT32_C(1) << 15U)
#define ABS_MASK (UINT32_C(1) << 20U)
#define COMMUNICATION_MODULE_MASK (UINT32_C(1) << 31U)

int main(void)
{
    uint32_t ecu_register = 0U;
    printf("Initial ECU Register : 0x%08" PRIX32 "\n", ecu_register);

    ecu_register |= HEADLIGHT_MASK | COOLING_FAN_MASK | FUEL_PUMP_MASK | ABS_MASK | COMMUNICATION_MODULE_MASK;
    printf("After All Devices Enable ECU Register : 0x%08" PRIX32 "\n", ecu_register);

    const uint32_t fan_and_pump = COOLING_FAN_MASK | FUEL_PUMP_MASK;
    ecu_register &= (uint32_t)(~fan_and_pump);
    printf("After Cooling Fan and Fuel Pump Disable ECU Register : 0x%08" PRIX32 "\n", ecu_register);

    ecu_register ^= COMMUNICATION_MODULE_MASK;
    printf("After Communication Toggle ECU Register : 0x%08" PRIX32 "\n", ecu_register);

    if ((ecu_register & ABS_MASK) != 0U)
    {
        printf("ABS Status : Enable\n");
    }
    else
    {
        printf("ABS Status : Disable\n");
    }

    return 0;
}