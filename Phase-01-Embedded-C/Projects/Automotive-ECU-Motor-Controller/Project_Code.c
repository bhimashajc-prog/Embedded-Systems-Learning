
// //   Develop a simulated automotive ECU that controls a motor,
//  manages its speed, monitors faults and automatically disables
//  the motor when a critical fault occurs.

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>

static volatile uint32_t control_register = 0U;
#define MOTOR_ENABLE_MASK (UINT32_C(1) << 0U)
#define COOLING_FAN_MASK (UINT32_C(1) << 1U)
#define WARNING_LED_MASK (UINT32_C(1) << 2U)

#define MOTOR_SPEED_POSITION 4U
#define MOTOR_SPEED_VALUE_MASK (UINT32_C(0x03))
#define MOTOR_SPEED_MASK (MOTOR_SPEED_VALUE_MASK << MOTOR_SPEED_POSITION)

#define SYSTEM_ENABLE_MASK (UINT32_C(1) << 31U)

static volatile uint32_t status_register = 0U;
#define SYSTEM_READY_MASK (UINT32_C(1) << 0U)
#define OVER_TEMPERATURE_MASK (UINT32_C(1) << 8U)
#define OVER_CURRENT_MASK (UINT32_C(1) << 16U)
#define CRITICAL_FAULT_MASK (UINT32_C(1) << 31U)

static bool set_motor_speed(volatile uint32_t *reg, uint32_t speed)
{
    if ((reg == NULL) || (speed > MOTOR_SPEED_VALUE_MASK))
    {
        return false;
    }
    uint32_t temp = *reg;

    temp &= ~(MOTOR_SPEED_MASK);

    temp |= (speed << MOTOR_SPEED_POSITION);

    *reg = temp;
    return true;
}

static void simulate_hardware_fault(void)
{
    const uint32_t critical_fault_and_over_temperature = CRITICAL_FAULT_MASK | OVER_TEMPERATURE_MASK;
    status_register |= critical_fault_and_over_temperature;
}
static void handle_fault(void)
{
    if ((status_register & CRITICAL_FAULT_MASK) != 0U)
    {
        printf("Critical Fault Detected\n");

        control_register &= ~MOTOR_ENABLE_MASK;
        printf("Motor Disabled\n");

        control_register &= ~MOTOR_SPEED_MASK;

        control_register |= WARNING_LED_MASK;
        printf("Warning LED Enabled\n");

        if ((control_register & COOLING_FAN_MASK) != 0U)
        {
            printf("Cooling Fan Running\n");
        }
        else
        {
            printf("Cooling Fan Disabled\n");
        }
    }
}

int main(void)
{
    printf("Initial Control Register : 0x%08" PRIX32 "\n", control_register);

    control_register |= SYSTEM_ENABLE_MASK;
    status_register |= SYSTEM_READY_MASK;
    const uint32_t fan_and_motor = COOLING_FAN_MASK | MOTOR_ENABLE_MASK;

    control_register |= fan_and_motor;

    set_motor_speed(&control_register, MOTOR_SPEED_VALUE_MASK);

    printf("Control Register : 0x%08" PRIX32 "\n", control_register);
    printf("Status Register : 0x%08" PRIX32 "\n", status_register);

    simulate_hardware_fault();
    printf("Status After Fault : 0x%08" PRIX32 "\n", status_register);

    handle_fault();
    printf("Final Control Register : 0x%08" PRIX32 "\n", control_register);

    const uint32_t before_test = control_register;

    if ((!set_motor_speed(&control_register, 5U)) &&
        (control_register == before_test))
    {
        printf("Invalid Speed Test : PASSED\n");
    }
    else
    {
        printf("Invalid Speed Test : FAILED\n");
    }
    if ((!set_motor_speed(NULL, 2U)) &&
        (control_register == before_test))
    {
        printf("NULL Pointer Test : PASSED\n");
    }
    else
    {
        printf("NULL Pointer Test : FAILED\n");
    }

    printf("Control Register : 0x%08" PRIX32 "\n", control_register);

    return 0;
}