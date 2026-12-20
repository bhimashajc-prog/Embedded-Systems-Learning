#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define LED_MASK (UINT32_C(1) << 0U)
#define MOTOR_MASK (UINT32_C(1) << 8U)
#define FAN_MASK (UINT32_C(1) << 16U)

#define SET_BITS(reg, mask) ((reg) |= (mask))
#define CLEAR_BITS(reg, mask) ((reg) &= (~mask))
#define TOGGLE_BITS(reg, mask) ((reg) ^= (mask))
#define CHECK_BITS(reg, mask) (((reg) & (mask)) != 0U)

int main(void)
{

    uint32_t control_register = 0U;
    SET_BITS(control_register, LED_MASK | MOTOR_MASK | FAN_MASK);
    printf("Enabled : 0x%08" PRIX32 "\n\n", control_register);

    CLEAR_BITS(control_register, MOTOR_MASK);
    printf("Disabled : 0x%08" PRIX32 "\n\n", control_register);

    TOGGLE_BITS(control_register, FAN_MASK);
    printf("Toggled : 0x%08" PRIX32 "\n\n", control_register);

    if (CHECK_BITS(control_register, LED_MASK))
    {
        printf("LED Status : Enabled");
    }

    return 0;
}