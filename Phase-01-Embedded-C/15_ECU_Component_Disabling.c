#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>


#define HEADLIGHT_MASK              0x01U
#define COOLING_FAN_MASK            0x02U
#define FUEL_PUMP_MASK              0x04U
#define ABS_MASK                    0x08U
#define AIR_CONDITIONING_MASK       0x10U
#define PARKING_SENSOR_MASK         0x20U
#define WINDSHIELD_WIPER_MASK       0x40U
#define COMMUNICATION_MODULE_MASK   0x80U


int main(void) {
    uint8_t ecu_register = 0xFFU;
    printf("Initial ECU Register : 0x%02" PRIX8 "\n",ecu_register );

    ecu_register &= (uint8_t)(~HEADLIGHT_MASK);
    printf("After Headlight Disable : 0x%02" PRIX8 "\n",ecu_register );

    ecu_register &= (uint8_t)(~FUEL_PUMP_MASK);
    printf("After Fuel Pump Disable : 0x%02" PRIX8 "\n",ecu_register );

    ecu_register &= (uint8_t)(~AIR_CONDITIONING_MASK);
    printf("After Air Conditioning Disable : 0x%02" PRIX8 "\n",ecu_register );

    ecu_register &= (uint8_t)(~WINDSHIELD_WIPER_MASK);
    printf("After Windsheild Wiper Disable : 0x%02" PRIX8 "\n",ecu_register );

    ecu_register &= (uint8_t)(~HEADLIGHT_MASK);
    printf("After Headlight Disable Again : 0x%02" PRIX8 "\n",ecu_register );

    printf("----- Final Component Status -----\n");

    if ((ecu_register & HEADLIGHT_MASK) != 0U)
    {
        printf("Headlight : ON\n");
    }
    else
    {
        printf("Headlight : OFF\n");
    }
    if ((ecu_register & COOLING_FAN_MASK) != 0U)
    {
        printf("Cooling Fan : ON\n");
    }
    else
    {
        printf("Cooling Fan : OFF\n");
    }

    if ((ecu_register & FUEL_PUMP_MASK) != 0U)
    {
        printf("Fuel Pump : ON\n");
    }
    else
    {
        printf("Fuel Pump : OFF\n");
    }

    if ((ecu_register & ABS_MASK) != 0U)
    {
        printf("ABS : ON\n");
    }
    else
    {
        printf("ABS : OFF\n");
    }

    if ((ecu_register & AIR_CONDITIONING_MASK) != 0U)
    {
        printf("Air Conditioning : ON\n");
    }
    else
    {
        printf("Air Conditioning : OFF\n");
    }

    if ((ecu_register & PARKING_SENSOR_MASK) != 0U)
    {
        printf("Parking Sensor : ON\n");
    }
    else
    {
        printf("Parking Sensor : OFF\n");
    }

    if ((ecu_register & WINDSHIELD_WIPER_MASK) != 0U)
    {
        printf("Windsheild Wiper : ON\n");
    }
    else
    {
        printf("Windsheild Wiper : OFF\n");
    }

    if ((ecu_register & COMMUNICATION_MODULE_MASK) != 0U)
    {
        printf("Communication Module : ON\n");
    }
    else
    {
        printf("Communication Module : OFF\n");
    }





    
    return 0;
}