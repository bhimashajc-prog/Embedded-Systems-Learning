#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>


static volatile uint32_t control_register = 0U;
#define MOTOR_MASK (UINT32_C(1) << 0U)
#define COOLING_FAN_MASK (UINT32_C(1) << 8U)

static volatile uint32_t status_register = 0U;
#define SYSTEM_READY_MASK (UINT32_C(1) << 0U)
#define FAULT_DETECTED_MASK (UINT32_C(1) << 31U)

static void simulate_hardware_update(void)
{
    status_register |= SYSTEM_READY_MASK | FAULT_DETECTED_MASK;
}

int main(void)
{
    control_register |= (MOTOR_MASK | COOLING_FAN_MASK);
    printf("Initial Control Register : 0x%08" PRIX32 "\n\n", control_register);

    simulate_hardware_update();
    printf("Status Register : 0x%08" PRIX32 "\n\n", status_register);

    if ((status_register & SYSTEM_READY_MASK) != 0U)
    {
        printf("System Status : Ready\n");
    }
    else
    {
        printf("System Status : Not Ready\n");
    }

    if ((status_register & FAULT_DETECTED_MASK) != 0U)
    {
        printf("Fault Status : Detected\n");
        control_register &= ~(MOTOR_MASK);
    }
    else
    {
        printf("Fault Status : Not Detected\n");
    }

    printf("Final Control Register : 0x%08" PRIX32 "\n\n", control_register);

    return 0;
}