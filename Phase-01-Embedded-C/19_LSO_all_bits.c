#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main(void)
{

    uint8_t ecu_register = 0x00U;
    printf("Initial Bit : 0x%02" PRIX8 "\n", ecu_register);
    // Set Bit using OR operator
    ecu_register |= (1U << 2U);
    printf("Bit Set : 0x%02" PRIX8 "\n", ecu_register);
    // Clear Bit using And and Not
    ecu_register &= (uint8_t)(~(1U << 2U));
    printf("Bit Cleared : 0x%02" PRIX8 "\n", ecu_register);
    // Toggale bit USing XOR
    ecu_register ^= (1U << 2U);
    printf("Bit Toggaled : 0x%02" PRIX8 "\n", ecu_register);
    // Check bit
    if ((ecu_register & (1U << 2U)) != 0U)
    {
        printf("Bit 2 is ON\n");
    }else{
        printf("Bit 2 is OFF\n");
    }

    return 0;
}