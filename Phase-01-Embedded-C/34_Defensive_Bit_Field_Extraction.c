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
void print_extraction_status(const char *operation_name,
                             bool operation_status,
                             uint8_t field_value)
{
    if (operation_status)
    {
        printf("%s : SUCCESS\n", operation_name);
    }
    else
    {
        printf("%s : FAILED\n", operation_name);
    }

    printf("Output Value : 0x%02" PRIX8 "\n\n",
           field_value);
}
int main(void)
{

    const uint8_t status_register = 0xB7U;
    printf("Initial Status Register : 0x%02" PRIX8 "\n", status_register);

    uint8_t operating_mode = 0U;
    uint8_t motor_speed_level = 0U;
    uint8_t fault_code = 0U;
    uint8_t motor_enabled = 0U;
    uint8_t system_ready = 0U;

    if (extract_field(status_register, OPERATING_MODE_POSITION, OPERATING_MODE_WIDTH, &operating_mode))
    {
        printf("Operating Mode : %" PRIu8 "\n", operating_mode);
    }
    else
    {
        printf("Extraction Failed\n");
    }

    if (extract_field(status_register, MOTOR_SPEED_LEVEL_POSITION, MOTOR_SPEED_LEVEL_WIDTH, &motor_speed_level))
    {
        printf("Motor speed level : %" PRIu8 "\n", motor_speed_level);
    }
    else
    {
        printf("Extraction Failed\n");
    }

    if (extract_field(status_register, FAULT_CODE_POSITION, FAULT_CODE_WIDTH, &fault_code))
    {
        printf("Fault Code : %" PRIu8 "\n", fault_code);
    }
    else
    {
        printf("Extraction Failed\n");
    }

    if (extract_field(status_register, MOTOR_ENABLED_POSITION, MOTOR_ENABLED_WIDTH, &motor_enabled))
    {
        printf("Motor Enabled : %" PRIu8 "\n", motor_enabled);
    }
    else
    {
        printf("Extraction Failed\n");
    }

    if (extract_field(status_register, SYSTEM_READY_POSITION, SYSTEM_READY_WIDTH, &system_ready))
    {
        printf("System Ready : %" PRIu8 "\n", system_ready);
    }
    else
    {
        printf("Extraction Failed\n");
    }

    const uint8_t secondary_register = 0x69U;
    printf("Initial Status Register : 0x%02" PRIX8 "\n", secondary_register);

    if (extract_field(secondary_register, OPERATING_MODE_POSITION, OPERATING_MODE_WIDTH, &operating_mode))
    {
        printf("Operating Mode : %" PRIu8 "\n", operating_mode);
    }
    else
    {
        printf("Extraction Failed\n");
    }

    if (extract_field(secondary_register, MOTOR_SPEED_LEVEL_POSITION, MOTOR_SPEED_LEVEL_WIDTH, &motor_speed_level))
    {
        printf("Motor speed level : %" PRIu8 "\n", motor_speed_level);
    }
    else
    {
        printf("Extraction Failed\n");
    }

    if (extract_field(secondary_register, FAULT_CODE_POSITION, FAULT_CODE_WIDTH, &fault_code))
    {
        printf("Fault Code : %" PRIu8 "\n", fault_code);
    }
    else
    {
        printf("Extraction Failed\n");
    }

    if (extract_field(secondary_register, MOTOR_ENABLED_POSITION, MOTOR_ENABLED_WIDTH, &motor_enabled))
    {
        printf("Motor Enabled : %" PRIu8 "\n", motor_enabled);
    }
    else
    {
        printf("Extraction Failed\n");
    }

    if (extract_field(secondary_register, SYSTEM_READY_POSITION, SYSTEM_READY_WIDTH, &system_ready))
    {
        printf("System Ready : %" PRIu8 "\n", system_ready);
    }
    else
    {
        printf("Extraction Failed\n");
    }
    uint8_t boundary_field_value = 0U;

    bool operation_status = extract_field(0xFFU, 0U, 8U, &boundary_field_value);
    print_extraction_status("Full Register Extraction", operation_status, boundary_field_value);

    operation_status = extract_field(0x00U, 0U, 8U, &boundary_field_value);
    print_extraction_status("Full Register Extraction", operation_status, boundary_field_value);

    operation_status = extract_field(0x80U, 7U, 1U, &boundary_field_value);
    print_extraction_status("Full Register Extraction", operation_status, boundary_field_value);

    operation_status = extract_field(0x01U, 0U, 1U, &boundary_field_value);
    print_extraction_status("Full Register Extraction", operation_status, boundary_field_value);

    operation_status = extract_field(0xAB, 0U, 4U, &boundary_field_value);
    print_extraction_status("Full Register Extraction", operation_status, boundary_field_value);

    operation_status = extract_field(0xABU, 4U, 4U, &boundary_field_value);
    print_extraction_status("Full Register Extraction", operation_status, boundary_field_value);

    operation_status = extract_field(0xFFU, 2U, 3U, &boundary_field_value);
    print_extraction_status("Full Register Extraction", operation_status, boundary_field_value);

    operation_status = extract_field(0xB7U, 1U, 5U, &boundary_field_value);
    print_extraction_status("Full Register Extraction", operation_status, boundary_field_value);

    uint8_t test_field_value = 0xAAU;

    operation_status = extract_field(0xB7U, 8U, 1U, &test_field_value);
    print_extraction_status("Invalid Position", operation_status, test_field_value);

    operation_status = extract_field(0xB7U, 0U, 0U, &test_field_value);
    print_extraction_status("Invalid Width", operation_status, test_field_value);

    operation_status = extract_field(0xB7U, 0U, 9U, &test_field_value);
    print_extraction_status("Invalid Width", operation_status, test_field_value);

    operation_status = extract_field(0xB7U, 7U, 2U, &test_field_value);
    print_extraction_status("Invalid Position", operation_status, test_field_value);

    operation_status = extract_field(0xB7U, 6U, 3U, &test_field_value);
    print_extraction_status("Invalid Position", operation_status, test_field_value);

    operation_status = extract_field(0xB7U, 255U, 1U, &test_field_value);
    print_extraction_status("Invalid Position", operation_status, test_field_value);

    operation_status = extract_field(0xB7U, 0U, 255U, &test_field_value);
    print_extraction_status("Invalid Width", operation_status, test_field_value);

    operation_status = extract_field(0xB7U, 0U, 1U, NULL);
    print_extraction_status("NULL Input Check", operation_status, test_field_value);

    printf("--- Final Register Verification ---\n\n");

    printf("Primary Register   : 0x%02" PRIX8 "\n",
           status_register);

    printf("Secondary Register : 0x%02" PRIX8 "\n",
           secondary_register);

    return 0;
}