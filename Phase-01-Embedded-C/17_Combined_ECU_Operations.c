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

    printf("--------TASK A--------\n");

    uint8_t ecu_register = 0xFFU;
    printf("Initial ECU Register : 0x%02" PRIX8 "\n", ecu_register);

    const uint8_t disable_mask = FUEL_PUMP_MASK | HEADLIGHT_MASK;
    ecu_register &= (uint8_t)(~disable_mask);
    printf("After Headlight and Fuel Pump Clear  : 0x%02" PRIX8 "\n", ecu_register);

    const uint8_t disable_mask1 = AIR_CONDITIONING_MASK | WINDSHIELD_WIPER_MASK;
    ecu_register &= (uint8_t)(~disable_mask1);
    printf("After AC and Wiper Clear  : 0x%02" PRIX8 "\n", ecu_register);

    const uint8_t disable_mask2 = HEADLIGHT_MASK | FUEL_PUMP_MASK;
    ecu_register |= disable_mask2;
    printf("After Headlight and Fuel Pump Set  : 0x%02" PRIX8 "\n", ecu_register);

    const uint8_t disable_mask3 = COOLING_FAN_MASK | PARKING_SENSOR_MASK;
    ecu_register ^= disable_mask3;
    printf("After Fan and Parking Sensor Toggle  : 0x%02" PRIX8 "\n", ecu_register);

    const uint8_t disable_mask4 = ABS_MASK | COMMUNICATION_MODULE_MASK;
    ecu_register &= (uint8_t)(~disable_mask4);
    printf("After ABS and Communication Clear  : 0x%02" PRIX8 "\n", ecu_register);

    printf("--------TASK B--------\n");

    if ((ecu_register & HEADLIGHT_MASK) != 0U)
    {
        printf("Headlight :ON\n");
    }
    else
    {
        printf("Headlight :OFF\n");
    }
    if ((ecu_register & COOLING_FAN_MASK) != 0U)
    {
        printf("Cooling Fan :ON\n");
    }
    else
    {
        printf("Cooling Fan :OFF\n");
    }
    if ((ecu_register & FUEL_PUMP_MASK) != 0U)
    {
        printf("Fuel Pump :ON\n");
    }
    else
    {
        printf("Fuel Pump :OFF\n");
    }
    if ((ecu_register & ABS_MASK) != 0U)
    {
        printf("ABS :ON\n");
    }
    else
    {
        printf("ABS :OFF\n");
    }
    if ((ecu_register & AIR_CONDITIONING_MASK) != 0U)
    {
        printf("Air Conditioning :ON\n");
    }
    else
    {
        printf("Air Conditioning :OFF\n");
    }
    if ((ecu_register & PARKING_SENSOR_MASK) != 0U)
    {
        printf("Parking Sensor :ON\n");
    }
    else
    {
        printf("Parking Sensor :OFF\n");
    }
    if ((ecu_register & WINDSHIELD_WIPER_MASK) != 0U)
    {
        printf("Windshield Wiper :ON\n");
    }
    else
    {
        printf("Windshield Wiper :OFF\n");
    }
    if ((ecu_register & COMMUNICATION_MODULE_MASK) != 0U)
    {
        printf("Communication Module :ON\n");
    }
    else
    {
        printf("Communication Module :OFF\n");
    }
    printf("--------TASK C--------\n");
    if ((ecu_register & disable_mask2) == disable_mask2)
    {
        printf("both headlight and fuel pump :YES\n");
    }
    else
    {
        printf("both headlight and fuel pump :NO\n");
    }
    const uint8_t disable_mask5 = COOLING_FAN_MASK | ABS_MASK;
    if ((ecu_register & disable_mask5) == 0U)
    {
        printf("both cooling fan and ABS :YES\n");
    }
    else
    {
        printf("both cooling fan and ABS :NO\n");
    }
    const uint8_t disable_mask6 = HEADLIGHT_MASK | WINDSHIELD_WIPER_MASK;
    if ((ecu_register & disable_mask6) != 0U)
    {
        printf("Is at least one of the headlight and wiper :YES\n");
    }
    else
    {
        printf("Is at least one of the headlight and wiper :NO\n");}

    return 0;
}