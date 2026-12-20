#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define MOTOR_MASK (UINT32_C(1) << 0U)
#define FAULT_MASK (UINT32_C(1) << 7U)

int main(void)
{
    uint32_t ecu_register = 0U;
    printf("Initial ECU Regsiter : 0x%08" PRIX32 "\n\n", ecu_register);

    uint32_t temp = ecu_register;

    ecu_register |= FAULT_MASK;
    printf("After Intrupt ECU Regsiter : 0x%08" PRIX32 "\n\n", ecu_register);

    temp |= MOTOR_MASK;

    ecu_register = temp;
    printf("Final ECU Regsiter : 0x%08" PRIX32 "\n\n", ecu_register);

    return 0;
}