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
#define FAULT_CODE_POSITION 2U
#define FAULT_CODE_WIDTH 2U
#define MOTOR_ENABLED_POSITION 1U
#define MOTOR_ENABLED_WIDTH 1U
#define SYSTEM_READY_POSITION 0U
#define SYSTEM_READY_WIDTH 1U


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

void print_operation_status_for_extraction(const char *operation_name, bool operation_status, uint8_t reg)
{
    if (operation_status)
    {
        printf("%s : SUCCESS\n", operation_name);
    }
    else
    {
        printf("%s : FAILED\n", operation_name);
    }

    printf("Register : %" PRIu8 "\n\n", reg);
}

bool extract_field(
    uint8_t reg,
    uint8_t position,
    uint8_t width,
    uint8_t *field_value)
{
    if (field_value == NULL)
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
    const uint8_t mask = (uint8_t)((1U << width) - 1UL);

    *field_value = (uint8_t)((reg >> position) & mask);

    return true;
}

int main(void)
{
    uint8_t operating_mode = 0U;
    uint8_t motor_speed_level = 0U;
    uint8_t fault_code = 0U;
    uint8_t motor_enabled = 0U;
    uint8_t system_ready = 0U;

    uint8_t config_register = 0xB7U;
    printf("Initial Configuration Register : 0x%02" PRIX8 "\n", config_register);

    bool operation_status = modify_field(&config_register, OPERATING_MODE_POSITION, OPERATING_MODE_WIDTH, 1UL);
    print_operation_status("Operating Mode Modification", operation_status, config_register);

    operation_status = modify_field(&config_register, MOTOR_SPEED_LEVEL_POSITION, MOTOR_SPEED_LEVEL_WIDTH, 2UL);
    print_operation_status("Motor Speed Level Modification", operation_status, config_register);

    operation_status = modify_field(&config_register, FAULT_CODE_POSITION, FAULT_CODE_WIDTH, 0UL);
    print_operation_status("Fault Code Modification", operation_status, config_register);

    operation_status = modify_field(&config_register, MOTOR_ENABLED_POSITION, MOTOR_ENABLED_WIDTH, 0UL);
    print_operation_status("Motor Disabled", operation_status, config_register);

    operation_status = modify_field(&config_register, SYSTEM_READY_POSITION, SYSTEM_READY_WIDTH, 0UL);
    print_operation_status("System Ready Clear", operation_status, config_register);

    uint8_t secondary_register = 0x00U;
    printf("Secondary Configuration Register : 0x%02" PRIX8 "\n\n", secondary_register);

    operation_status = modify_field(&secondary_register, OPERATING_MODE_POSITION, OPERATING_MODE_WIDTH, 3UL);
    print_operation_status("Operating Mode Modification", operation_status, secondary_register);

    operation_status = modify_field(&secondary_register, MOTOR_SPEED_LEVEL_POSITION, MOTOR_SPEED_LEVEL_WIDTH, 2UL);
    print_operation_status("Motor Speed Level Modification", operation_status, secondary_register);

    operation_status = modify_field(&secondary_register, FAULT_CODE_POSITION, FAULT_CODE_WIDTH, 1UL);
    print_operation_status("Set Fault Code", operation_status, secondary_register);

    operation_status = modify_field(&secondary_register, MOTOR_ENABLED_POSITION, MOTOR_ENABLED_WIDTH, 1UL);
    print_operation_status("Motor Enabled", operation_status, secondary_register);

    operation_status = modify_field(&secondary_register, SYSTEM_READY_POSITION, SYSTEM_READY_WIDTH, 1UL);
    print_operation_status("System Ready Set", operation_status, secondary_register);

    uint8_t invalid_test_register = 0xAAU;
    printf("Invalid Configuration Test Register : 0x%02" PRIX8 "\n\n", invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 8UL, 1UL, 1UL);
    print_operation_status("Invalid Position", operation_status, invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 0UL, 0UL, 0UL);
    print_operation_status("Invalid Width", operation_status, invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 0UL, 9UL, 1UL);
    print_operation_status("Invalid Width", operation_status, invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 7UL, 2UL, 1UL);
    print_operation_status("Invalid Position", operation_status, invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 6UL, 3UL, 1UL);
    print_operation_status("Invalid Position", operation_status, invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 255UL, 1UL, 1UL);
    print_operation_status("Invalid Position", operation_status, invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 0UL, 255UL, 1UL);
    print_operation_status("Invalid Width", operation_status, invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 6UL, 2UL, 4UL);
    print_operation_status("Invalid New Value", operation_status, invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 1UL, 1UL, 2UL);
    print_operation_status("Invalid New Value", operation_status, invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 0UL, 4UL, 16UL);
    print_operation_status("Invalid New Value", operation_status, invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 0UL, 2UL, 255UL);
    print_operation_status("Invalid New Value", operation_status, invalid_test_register);

    operation_status = modify_field(&invalid_test_register, 1UL, 1UL, 2UL);
    print_operation_status("Invalid New Value", operation_status, invalid_test_register);

    operation_status = modify_field(NULL, 0UL, 1UL, 1UL);
    print_operation_status("Invalid New Value", operation_status, invalid_test_register);

    uint8_t boundary_test_register = 0x00U;
    printf("Boundary Configuration Test Register : 0x%02" PRIX8 "\n\n", boundary_test_register);

    operation_status = modify_field(&boundary_test_register, 0UL, 8UL, 0xFFU);
    print_operation_status("Boundary Test 1", operation_status, boundary_test_register);

    operation_status = modify_field(&boundary_test_register, 0UL, 8UL, 0x00U);
    print_operation_status("Boundary Test 2", operation_status, boundary_test_register);

    operation_status = modify_field(&boundary_test_register, 7UL, 1UL, 1UL);
    print_operation_status("Boundary Test 3", operation_status, boundary_test_register);

    operation_status = modify_field(&boundary_test_register, 0UL, 1UL, 1UL);
    print_operation_status("Boundary Test 4", operation_status, boundary_test_register);

    operation_status = modify_field(&boundary_test_register, 0UL, 4UL, 0x0AU);
    print_operation_status("Boundary Test 5", operation_status, boundary_test_register);

    operation_status = modify_field(&boundary_test_register, 4UL, 4UL, 0x05U);
    print_operation_status("Boundary Test 6", operation_status, boundary_test_register);

    operation_status = modify_field(&boundary_test_register, 2UL, 3UL, 7UL);
    print_operation_status("Boundary Test 7", operation_status, boundary_test_register);

    operation_status = modify_field(&boundary_test_register, 1UL, 5UL, 0UL);
    print_operation_status("Boundary Test 8", operation_status, boundary_test_register);

    operation_status = modify_field(&boundary_test_register, 6UL, 2UL, 1UL);
    print_operation_status("Boundary Test 9", operation_status, boundary_test_register);

    operation_status = modify_field(&boundary_test_register, 0UL, 8UL, 0xFFU);
    print_operation_status("Boundary Test 10", operation_status, boundary_test_register);


    operation_status = extract_field(config_register, OPERATING_MODE_POSITION, OPERATING_MODE_WIDTH, &operating_mode);
    print_operation_status_for_extraction("Operating Mode Extraction", operation_status, operating_mode);

    operation_status = extract_field(config_register, MOTOR_SPEED_LEVEL_POSITION, MOTOR_SPEED_LEVEL_WIDTH, &motor_speed_level);
    print_operation_status_for_extraction("Motor Speed Level Extraction", operation_status, motor_speed_level);

    operation_status = extract_field(config_register, FAULT_CODE_POSITION, FAULT_CODE_WIDTH, &fault_code);
    print_operation_status_for_extraction("Fault Code Extraction", operation_status, fault_code);

    operation_status = extract_field(config_register, MOTOR_ENABLED_POSITION, MOTOR_ENABLED_WIDTH, &motor_enabled);
    print_operation_status_for_extraction("Motor Enabled Extraction", operation_status, motor_enabled);

    operation_status = extract_field(config_register, SYSTEM_READY_POSITION, SYSTEM_READY_WIDTH, &system_ready);
    print_operation_status_for_extraction("System Ready Extraction", operation_status, system_ready);

    operation_status = extract_field(secondary_register, OPERATING_MODE_POSITION, OPERATING_MODE_WIDTH, &operating_mode);
    print_operation_status_for_extraction("Operating Mode Extraction", operation_status, operating_mode);

    operation_status = extract_field(secondary_register, MOTOR_SPEED_LEVEL_POSITION, MOTOR_SPEED_LEVEL_WIDTH, &motor_speed_level);
    print_operation_status_for_extraction("Motor Speed Level Extraction", operation_status, motor_speed_level);

    operation_status = extract_field(secondary_register, FAULT_CODE_POSITION, FAULT_CODE_WIDTH, &fault_code);
    print_operation_status_for_extraction("Fault Code Extraction", operation_status, fault_code);

    operation_status = extract_field(secondary_register, MOTOR_ENABLED_POSITION, MOTOR_ENABLED_WIDTH, &motor_enabled);
    print_operation_status_for_extraction("Motor Enabled Extraction", operation_status, motor_enabled);

    operation_status = extract_field(secondary_register, SYSTEM_READY_POSITION, SYSTEM_READY_WIDTH, &system_ready);
    print_operation_status_for_extraction("System Ready Extraction", operation_status, system_ready);

    printf("Primary Register : 0x%02" PRIX8 "\n", config_register);
    printf("Secondary Register : 0x%02" PRIX8 "\n", secondary_register);
    printf("Invalid Test Register : 0x%02" PRIX8 "\n", invalid_test_register);
    printf("Boundary Configuration Test Register : 0x%02" PRIX8 "\n", boundary_test_register);









    return 0;
}