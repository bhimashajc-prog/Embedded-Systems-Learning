#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define MOTOR_MASK (UINT32_C(1) << 0U)
#define COOLING_FAN_MASK (UINT32_C(1) << 8U)
#define FAULT_INDICATOR_MASK (UINT32_C(1) << 31U)

int main(void)
{

    uint32_t ecu_register = 0U;
    printf("Initial ECU Register : 0x%08" PRIX32 "\n\n", ecu_register);

    uint32_t temp = ecu_register;

    temp |= MOTOR_MASK | COOLING_FAN_MASK;

    ecu_register = temp;
    printf("Normal ECU Register : 0x%08" PRIX32 "\n\n", ecu_register);

    temp = ecu_register;

    ecu_register |= FAULT_INDICATOR_MASK;
    printf("After Intrrupt ECU Register : 0x%08" PRIX32 "\n\n", ecu_register);

    temp &= ~(COOLING_FAN_MASK);

    ecu_register = temp;
    printf("Final ECU Register : 0x%08" PRIX32 "\n\n", ecu_register);

    return 0;
}