#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define MOTOR_MASK (UINT32_C(1) << 0U)
#define READY_MASK (UINT32_C(1) << 7U)

static volatile uint32_t control_register = 0U;
static volatile uint32_t status_register = 0U;

static void simulate_hardware_update(void)
{
    status_register |= READY_MASK;
}

int main(void)
{
    control_register |= MOTOR_MASK;
    printf("Initial Control Register : 0x%08" PRIX32 "\n\n", control_register);

    simulate_hardware_update();

    if ((status_register & READY_MASK) != 0U)
    {
        printf("Hardware Status : Success");
    }
    else
    {
        printf("Hardware Status : Failed");
    }

    return 0;
}