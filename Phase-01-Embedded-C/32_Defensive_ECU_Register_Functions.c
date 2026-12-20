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

void print_operation_stetus(const char* operation_name,bool operation_status,uint8_t reg){
    if(operation_status){
        printf("%s : SUCCESS \n",operation_name);
    }else{
        printf("%s : FAILED \n",operation_name);
    }
    printf("Register : 0x%02" PRIX8 "\n\n", reg);

}

int main(void)
{
    uint8_t ecu_register = 0x00U;
    printf("Initial ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    if (set_bits(&ecu_register, HEADLIGHT_MASK))
    {
        printf("Headlight Enable : SUCCESS\n\n");
    }
    else
    {
        printf("Headlight Enable : FAILED\n\n");
    }
    printf("ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    if (set_bits(&ecu_register, FUEL_PUMP_MASK | COOLING_FAN_MASK))
    {
        printf("Fan and Fuel Pump Enable : SUCCESS\n\n");
    }
    else
    {
        printf("Fan and Fuel Pump Enable : FAILED\n\n");
    }
    printf("ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    if (set_bits(&ecu_register, ABS_MASK | COMMUNICATION_MODULE_MASK))
    {
        printf("ABS and Communication Enable : SUCCESS\n\n");
    }
    else
    {
        printf("ABS and Communication Enable : FAILED\n\n");
    }
    printf("ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    if (clear_bits(&ecu_register, COOLING_FAN_MASK))
    {
        printf("Cooling Fan Disable : SUCCESS\n\n");
    }
    else
    {
        printf("Cooling Fan Disable : FAILED\n\n");
    }
    printf("ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    if (toggle_bits(&ecu_register, HEADLIGHT_MASK | PARKING_SENSOR_MASK))
    {
        printf("Headlight and Parking Sensor Toggle : SUCCESS\n\n");
    }
    else
    {
        printf("Headlight and Parking Sensor Toggle : FAILED\n\n");
    }
    printf("ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    if (set_bits(NULL, HEADLIGHT_MASK))
    {
        printf("NULL Set Operation : SUCCESS\n\n");
    }
    else
    {
        printf("NULL Set Operation : FAILED\n\n");
    }
    printf("ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    if (clear_bits(NULL, ABS_MASK))
    {
        printf("NULL Clear Operation : SUCCESS\n\n");
    }
    else
    {
        printf("NULL Clear Operation : FAILED\n\n");
    }
    printf("ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    if (toggle_bits(NULL, FUEL_PUMP_MASK))
    {
        printf("NULL Toggle Operation : SUCCESS\n\n");
    }
    else
    {
        printf("NULL Toggle Operation : FAILED\n\n");
    }
    printf("ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    if (set_bits(&ecu_register, AIR_CONDITIONING_MASK | WINDSHIELD_WIPER_MASK))
    {
        printf("Air Conditioning and Windshield Wiper Enable : SUCCESS\n\n");
    }
    else
    {
        printf("Air Conditioning and Windshield Wiper Enable : FAILED\n\n");
    }
    printf("ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    if (clear_bits(&ecu_register, FUEL_PUMP_MASK | COMMUNICATION_MODULE_MASK))
    {
        printf("Fuel Pump and Communication Module Disable : SUCCESS\n\n");
    }
    else
    {
        printf("Fuel Pump and Communication Module Disable : FAILED\n\n");
    }
    printf("ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    if (toggle_bits(&ecu_register, ABS_MASK | WINDSHIELD_WIPER_MASK))
    {
        printf("ABS and Windshield Wiper Toggle : SUCCESS\n\n");
    }
    else
    {
        printf("ABS and Windshield Wiper Toggle : FAILED\n\n");
    }
    printf("ECU Register : 0x%02" PRIX8 "\n\n", ecu_register);

    uint8_t test_register = 0x00U;

    if (clear_bits(&test_register, HEADLIGHT_MASK))
    {
        printf("Clear headlight when already clear : SUCCESS\n\n");
    }
    else
    {
        printf("Clear headlight when already clear : FAILED\n\n");
    }
    printf("Test Register : 0x%02" PRIX8 "\n\n", test_register);

    if (set_bits(&test_register, HEADLIGHT_MASK | COMMUNICATION_MODULE_MASK | ABS_MASK | WINDSHIELD_WIPER_MASK | PARKING_SENSOR_MASK | AIR_CONDITIONING_MASK | COOLING_FAN_MASK | FUEL_PUMP_MASK))
    {
        printf("Set all eight bits : SUCCESS\n\n");
    }
    else
    {
        printf("Set all eight bits : FAILED\n\n");
    }
    printf("Test Register : 0x%02" PRIX8 "\n\n", test_register);

    if (set_bits(&test_register, HEADLIGHT_MASK))
    {
        printf("Set headlight when already set : SUCCESS\n\n");
    }
    else
    {
        printf("Set headlight when already set : FAILED\n\n");
    }
    printf("Test Register : 0x%02" PRIX8 "\n\n", test_register);

    if (toggle_bits(&test_register, HEADLIGHT_MASK | COMMUNICATION_MODULE_MASK | ABS_MASK | WINDSHIELD_WIPER_MASK | PARKING_SENSOR_MASK | AIR_CONDITIONING_MASK | COOLING_FAN_MASK | FUEL_PUMP_MASK))
    {
        printf("Toggle all eight bits : SUCCESS\n\n");
    }
    else
    {
        printf("Toggle all eight bits : FAILED\n\n");
    }
    printf("Test Register : 0x%02" PRIX8 "\n\n", test_register);

    if (clear_bits(&test_register, HEADLIGHT_MASK | COMMUNICATION_MODULE_MASK | ABS_MASK | WINDSHIELD_WIPER_MASK | PARKING_SENSOR_MASK | AIR_CONDITIONING_MASK | COOLING_FAN_MASK | FUEL_PUMP_MASK))
    {
        printf("Clear all eight bits : SUCCESS\n\n");
    }
    else
    {
        printf("Clear all eight bits : FAILED\n\n");
    }
    printf("Test Register : 0x%02" PRIX8 "\n\n", test_register);

    if (set_bits(&test_register, ZERO_MASK))
    {
        printf("Set bits using zero mask : SUCCESS\n\n");
    }
    else
    {
        printf("Set bits using zero mask : FAILED\n\n");
    }
    printf("Test Register : 0x%02" PRIX8 "\n\n", test_register);

    if (clear_bits(&test_register, ZERO_MASK))
    {
        printf("Clear bits using zero mask : SUCCESS\n\n");
    }
    else
    {
        printf("Clear bits using zero mask : FAILED\n\n");
    }
    printf("Test Register : 0x%02" PRIX8 "\n\n", test_register);

    if (toggle_bits(&test_register, ZERO_MASK))
    {
        printf("Toggle bits using zero mask : SUCCESS\n\n");
    }
    else
    {
        printf("Toggle bits using zero mask : FAILED\n\n");
    }
    printf("Test Register : 0x%02" PRIX8 "\n\n", test_register);

    return 0;
}