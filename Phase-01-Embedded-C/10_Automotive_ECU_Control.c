#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define HEADLIGHT_MASK 0x01U
#define COOLING_FAN_MASK 0x02U
#define FUEL_PUMP_MASK 0x04U
#define ABS_MASK 0x08U
#define AIR_CONDITIONING_MASK 0x10U
#define PARKING_SENSOR_MASK 0x20U
#define WINDSHIELD_WIPER_MASK 0x40U
#define COMMUNICATION_MODULE_MASK 0x80U

int main(void)
{
    uint8_t ecu_control_register = 0x00U;
    printf("Initial ECU Register  : 0x%02" PRIX8 "\n", ecu_control_register);

    ecu_control_register |= HEADLIGHT_MASK;
    printf("After Headlight Enable  : 0x%02" PRIX8 "\n", ecu_control_register);

    ecu_control_register |= FUEL_PUMP_MASK;
    printf("After Fuel Pump Enable  : 0x%02" PRIX8 "\n", ecu_control_register);

    ecu_control_register |= ABS_MASK;
    printf("After ABS Enable  : 0x%02" PRIX8 "\n", ecu_control_register);

    ecu_control_register |= PARKING_SENSOR_MASK;
    printf("After Parking Sensor Module Enable  : 0x%02" PRIX8 "\n", ecu_control_register);

    ecu_control_register |= COMMUNICATION_MODULE_MASK;
    printf("After Communication Enable  : 0x%02" PRIX8 "\n", ecu_control_register);

    if ((ecu_control_register & HEADLIGHT_MASK) != 0U)
    {
        printf("Headlight : ON\n");
    }
    else
    {
        printf("Headlight : OFF\n");
    }
    if ((ecu_control_register & COOLING_FAN_MASK) != 0U)
    {
        printf("Cooling Fan : ON\n");
    }
    else
    {
        printf("Cooling Fan : OFF\n");
    }
    if ((ecu_control_register & FUEL_PUMP_MASK) != 0U)
    {
        printf("Fuel Pump : ON\n");
    }
    else
    {
        printf("Fuel Pump : OFF\n");
    }
    if ((ecu_control_register & ABS_MASK) != 0U)
    {
        printf("ABS : ON\n");
    }
    else
    {
        printf("ABS : OFF\n");
    }
    if ((ecu_control_register & AIR_CONDITIONING_MASK) != 0U)
    {
        printf("Air Conditioning : ON\n");
    }
    else
    {
        printf("Air Conditioning : OFF\n");
    }
    if ((ecu_control_register & PARKING_SENSOR_MASK) != 0U)
    {
        printf("Parking Sensors : ON\n");
    }
    else
    {
        printf("Parking Sensors : OFF\n");
    }
    if ((ecu_control_register & WINDSHIELD_WIPER_MASK) != 0U)
    {
        printf("Windshield Wiper : ON\n");
    }
    else
    {
        printf("Windshield Wiper : OFF\n");
    }
    if ((ecu_control_register & COMMUNICATION_MODULE_MASK) != 0U)
    {
        printf("Communication Module : ON\n");
    }
    else
    {
        printf("Communication Module : OFF\n");
    }
    printf("\n----- Combined Component Status -----\n");

    /* Check Fuel Pump and ABS */

    uint8_t required_mask = FUEL_PUMP_MASK | ABS_MASK;

    if ((ecu_control_register & required_mask) == required_mask)
    {
        printf("Fuel Pump and ABS : ENABLED\n");
    }
    else
    {
        printf("Fuel Pump and ABS : NOT ENABLED\n");
    }


    required_mask = HEADLIGHT_MASK | COOLING_FAN_MASK;

    if ((ecu_control_register & required_mask) == required_mask)
    {
        printf("Headlight and Cooling Fan : ENABLED\n");
    }
    else
    {
        printf("Headlight and Cooling Fan : NOT ENABLED\n");
    }

    required_mask = PARKING_SENSOR_MASK | COMMUNICATION_MODULE_MASK;

    if ((ecu_control_register & required_mask) == required_mask)
    {
        printf("Parking Sensor and Communication Module : ENABLED\n");
    }
    else
    {
        printf("Parking Sensor and Communication Module : NOT ENABLED\n");
    }

    return 0;
}