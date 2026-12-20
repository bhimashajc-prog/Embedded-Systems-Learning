#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>

#define HEADLIGHT_MASK 0x01U
#define COOLING_FAN_MASK 0x02U
#define FUEL_PUMP_MASK 0x04U
#define ABS_MASK 0x08U
#define AIR_CONDITIONING_MASK 0x10U
#define PARKING_SENSOR_MASK 0x20U
#define WINDSHIELD_WIPER_MASK 0x40U
#define COMMUNICATION_MODULE_MASK 0x80U
#define ZERO_MASK 0x00U

bool set_bits(uint8_t *reg, uint8_t mask)
{
    if (reg == NULL)
    {
        return false;
    }
    *reg |= mask;
    return true;
}

bool clear_bits(uint8_t *reg, uint8_t mask)
{
    if (reg == NULL)
    {
        return false;
    }
    *reg &= (uint8_t)(~mask);
    return true;
}

bool toggle_bits(uint8_t *reg, uint8_t mask)
{
    if (reg == NULL)
    {
        return false;
    }
    *reg ^= mask;
    return true;
}

void print_operation_stetus(const char *operation_name, bool operation_status, uint8_t reg)
{
    if (operation_status)
    {
        printf("%s : SUCCESS \n", operation_name);
    }
    else
    {
        printf("%s : FAILED \n", operation_name);
    }
    printf("Register : 0x%02" PRIX8 "\n\n", reg);
}

int main(void)
{
    const uint8_t combined_eight_bit_mask = HEADLIGHT_MASK | COMMUNICATION_MODULE_MASK | ABS_MASK | WINDSHIELD_WIPER_MASK | PARKING_SENSOR_MASK | AIR_CONDITIONING_MASK | COOLING_FAN_MASK | FUEL_PUMP_MASK;
    uint8_t ecu_register = 0x00U;
    printf("Initial ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    bool operation_status = set_bits(&ecu_register, HEADLIGHT_MASK);
    print_operation_stetus("Headlight Enable", operation_status, ecu_register);

    operation_status = set_bits(&ecu_register, COOLING_FAN_MASK | FUEL_PUMP_MASK);
    print_operation_stetus("Enable fan and fuel pump", operation_status, ecu_register);

    operation_status = set_bits(&ecu_register, ABS_MASK | COMMUNICATION_MODULE_MASK);
    print_operation_stetus("Enable ABS and communication", operation_status, ecu_register);

    operation_status = clear_bits(&ecu_register, COOLING_FAN_MASK);
    print_operation_stetus("Disable cooling fan", operation_status, ecu_register);

    operation_status = toggle_bits(&ecu_register, PARKING_SENSOR_MASK | HEADLIGHT_MASK);
    print_operation_stetus("Toggle headlight and parking sensor", operation_status, ecu_register);

    operation_status = set_bits(NULL, HEADLIGHT_MASK);
    print_operation_stetus("NULL Set Operation", operation_status, ecu_register);

    operation_status = clear_bits(NULL, ABS_MASK);
    print_operation_stetus("NULL Clear Operation", operation_status, ecu_register);

    operation_status = toggle_bits(NULL, FUEL_PUMP_MASK);
    print_operation_stetus("NULL Toggle Operation", operation_status, ecu_register);

    operation_status = set_bits(&ecu_register, AIR_CONDITIONING_MASK | WINDSHIELD_WIPER_MASK);
    print_operation_stetus("Enable air conditioning and wiper", operation_status, ecu_register);

    operation_status = clear_bits(&ecu_register, FUEL_PUMP_MASK | COMMUNICATION_MODULE_MASK);
    print_operation_stetus("Disable fuel pump and communication", operation_status, ecu_register);

    operation_status = toggle_bits(&ecu_register, ABS_MASK | WINDSHIELD_WIPER_MASK);
    print_operation_stetus("Toggle ABS and wiper", operation_status, ecu_register);

    uint8_t test_register = 0x00U;
    printf("Initial Test Register : 0x%02" PRIX8 "\n\n", test_register);

    operation_status = clear_bits(&test_register, HEADLIGHT_MASK);
    print_operation_stetus("Clear headlight when already clear", operation_status, test_register);

    operation_status = set_bits(&test_register, combined_eight_bit_mask);
    print_operation_stetus("Set all eight bits", operation_status, test_register);

    operation_status = set_bits(&test_register, HEADLIGHT_MASK);
    print_operation_stetus("Set headlight when already clear", operation_status, test_register);

    operation_status = toggle_bits(&test_register, combined_eight_bit_mask);
    print_operation_stetus("Toggle all eight bits", operation_status, test_register);

    operation_status = clear_bits(&test_register, combined_eight_bit_mask);
    print_operation_stetus("Clear all eight bits", operation_status, test_register);

    operation_status = set_bits(&test_register, ZERO_MASK);
    print_operation_stetus("Set bits using zero mask", operation_status, test_register);

    operation_status = clear_bits(&test_register, ZERO_MASK);
    print_operation_stetus("Clear bits using zero mask", operation_status, test_register);

    operation_status = toggle_bits(&test_register, ZERO_MASK);
    print_operation_stetus("Toggle bits using zero mask", operation_status, test_register);

    printf("--- Final Register Verification ---\n\n");

    printf("Final ECU Register  : 0x%02" PRIX8 "\n",
           ecu_register);

    printf("Final Test Register : 0x%02" PRIX8 "\n",
           test_register);

    return 0;
}