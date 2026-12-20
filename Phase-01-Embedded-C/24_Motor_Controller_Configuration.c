#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define OPERATING_MODE_POSITION 6U
#define MOTOR_SPEED_LEVEL_POSITION 4U
#define FAULT_CODE_POSITION 2U
#define MOTOR_ENABLED_POSITION 1U
#define SYSTEM_READY_POSITION 0U

#define TWO_BIT_VALUE_MASK 0x03U
#define ONE_BIT_VALUE_MASK 0x01U

#define OPERATING_MODE_MASK (TWO_BIT_VALUE_MASK << OPERATING_MODE_POSITION)
#define MOTOR_SPEED_LEVEL_MASK (TWO_BIT_VALUE_MASK << MOTOR_SPEED_LEVEL_POSITION)
#define FAULT_CODE_MASK (TWO_BIT_VALUE_MASK << FAULT_CODE_POSITION)
#define MOTOR_ENABLED_MASK (ONE_BIT_VALUE_MASK << MOTOR_ENABLED_POSITION)
#define SYSTEM_READY_MASK (ONE_BIT_VALUE_MASK << SYSTEM_READY_POSITION)

int main(void)
{
    printf("----------TASK A----------\n\n");

    uint8_t config_register = 0xB7U;
    printf("Initial Register : 0x%02" PRIX8 "\n", config_register);

    const uint8_t new_operating_mode = 1U;
    if (new_operating_mode <= TWO_BIT_VALUE_MASK)
    {
        config_register &= (uint8_t)(~OPERATING_MODE_MASK);
        config_register |= (uint8_t)((uint32_t)new_operating_mode << OPERATING_MODE_POSITION);
        printf("After Mode Change : 0x%02" PRIX8 "\n", config_register);
    }
    else
    {
        printf("Error : Invalid Operating Mode \n");
    }

    const uint8_t new_motor_speed_level = 2U;
    if (new_motor_speed_level <= TWO_BIT_VALUE_MASK)
    {
        config_register &= (uint8_t)(~MOTOR_SPEED_LEVEL_MASK);
        config_register |= (uint8_t)((uint32_t)new_motor_speed_level << MOTOR_SPEED_LEVEL_POSITION);
        printf("After Speed Change : 0x%02" PRIX8 "\n", config_register);
    }
    else
    {
        printf("Error : Invalid Speed Value\n");
    }

    const uint8_t new_fault_code = 0U;
    if (new_fault_code <= TWO_BIT_VALUE_MASK)
    {
        config_register &= (uint8_t)(~FAULT_CODE_MASK);
        config_register |= (uint8_t)((uint32_t)new_fault_code << FAULT_CODE_POSITION);
        printf("After Fault Clear : 0x%02" PRIX8 "\n", config_register);
    }
    else
    {
        printf("Error : Invalid Fault Code\n");
    }

    config_register &= (uint8_t)(~MOTOR_ENABLED_MASK);
    printf("After Motor Disable : 0x%02" PRIX8 "\n\n\n", config_register);

    printf("----------Task B----------\n\n");

    const uint8_t operating_mode = (uint8_t)(((uint32_t)config_register >> OPERATING_MODE_POSITION) & TWO_BIT_VALUE_MASK);
    printf("Operating Mode : %" PRIu8 "\n", operating_mode);

    const uint8_t motor_speed_level = (uint8_t)(((uint32_t)config_register >> MOTOR_SPEED_LEVEL_POSITION) & TWO_BIT_VALUE_MASK);
    printf("Motor Speed Level : %" PRIu8 "\n", motor_speed_level);

    const uint8_t fault_code = (uint8_t)(((uint32_t)config_register >> FAULT_CODE_POSITION) & TWO_BIT_VALUE_MASK);
    printf("Fault Code : %" PRIu8 "\n", fault_code);

    const uint8_t motor_enabled = (uint8_t)(((uint32_t)config_register >> MOTOR_ENABLED_POSITION) & ONE_BIT_VALUE_MASK);
    printf("Motor Enabled : %" PRIu8 "\n", motor_enabled);

    const uint8_t system_ready = (uint8_t)(((uint32_t)config_register >> SYSTEM_READY_POSITION) & ONE_BIT_VALUE_MASK);
    printf("System Ready : %" PRIu8 "\n", system_ready);

    printf("----------TASK C----------\n\n\n");

    const uint8_t test_motor_speed_level = 255U;
    if (test_motor_speed_level <= TWO_BIT_VALUE_MASK)
    {
        config_register &= (uint8_t)(~MOTOR_SPEED_LEVEL_MASK);
        config_register |= (uint8_t)((uint32_t)test_motor_speed_level << MOTOR_SPEED_LEVEL_POSITION);
        printf("After Speed Change : 0x%02" PRIX8 "\n", config_register);
    }
    else
    {
        printf("Error : Invalid Speed Value\n");

        printf("Register Unchanged : 0x%02" PRIX8 "\n",
               config_register);
    }

    return 0;
}