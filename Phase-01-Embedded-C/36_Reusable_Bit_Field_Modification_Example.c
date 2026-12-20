#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>

#define REGISTER_WIDTH 8U

#define OPERATING_MODE_POSITION 6U
#define OPERATING_MODE_WIDTH 2U

#define MOTOR_SPEED_LEVEL_POSITION 4U
#define MOTOR_SPEED_LEVEL_WIDTH 2U

bool modify_field(
    uint8_t *reg,
    uint8_t position,
    uint8_t width,
    uint8_t new_value)
{
    if (reg == NULL)
    {
        return false;
    }
    if (position >= REGISTER_WIDTH)
    {
        return false;
    }
    if ((width == 0U) || width > REGISTER_WIDTH)
    {
        return false;
    }
    if ((width + position) > REGISTER_WIDTH)
    {
        return false;
    }

    const uint8_t value_mask = (uint8_t)((1U << width) - 1UL); // 0000 0100 after -,0000 0011
    if (new_value > value_mask)
    {
        return false;
    }
    const uint8_t field_mask = (uint8_t)((value_mask << position)); // 1100 0000

    const uint8_t positioned_value = (uint8_t)((new_value << position)); // 0100 0000

    *reg = (uint8_t)((*reg & ((uint8_t)(~field_mask))) | positioned_value); // 0000 0000 -> 0100 0000

    return true;
}

void print_operation_status(const char *operation_name, bool operation_status, uint8_t reg)
{
    if (operation_status)
    {
        printf("%s : SUCCESS\n", operation_name);
    }
    else
    {
        printf("%s : FAILED\n", operation_name);
    }

    printf("Register : 0x%02" PRIX8 "\n\n", reg);
}

int main(void)

{
    uint8_t config_register = 0xB7U;
    printf("Initial Configuration Register : 0x%02" PRIX8 "\n",config_register);

    bool operation_status = modify_field(&config_register,OPERATING_MODE_POSITION,OPERATING_MODE_WIDTH,1UL);
    print_operation_status("Operating Mode Modification",operation_status,config_register);

    operation_status = modify_field(&config_register,MOTOR_SPEED_LEVEL_POSITION,MOTOR_SPEED_LEVEL_WIDTH,2UL);
    print_operation_status("Motor Speed Level Modification",operation_status,config_register);

    operation_status = modify_field(&config_register,OPERATING_MODE_POSITION,OPERATING_MODE_WIDTH,4UL);
    print_operation_status("Operating Mode Modification",operation_status,config_register);

    operation_status = modify_field(NULL,OPERATING_MODE_POSITION,OPERATING_MODE_WIDTH,1UL);
    print_operation_status("Operating Mode Modification",operation_status,config_register);

    printf("Final Configuration Register : 0x%02" PRIX8 "\n",config_register);

    return 0;
}