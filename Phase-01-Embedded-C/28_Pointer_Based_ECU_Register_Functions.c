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

void set_bits(uint8_t *reg, uint8_t mask)
{
    *reg |= mask;
}

void clear_bits(uint8_t *reg, uint8_t mask)
{
    *reg &= (uint8_t)(~mask);
}

void toggle_bits(uint8_t *reg, uint8_t mask)
{
    *reg ^= mask;
}

int main(void)
{
    uint8_t ecu_register = 0x00U;
    printf("Initial ECU Register : 0x%02" PRIX8 "\n", ecu_register);

    set_bits(&ecu_register, HEADLIGHT_MASK);
    printf("After Headlight Enable : 0x%02" PRIX8 "\n", ecu_register);

    const uint8_t enable_fan_and_pump = COOLING_FAN_MASK | FUEL_PUMP_MASK;
    set_bits(&ecu_register, enable_fan_and_pump);
    printf("After Fan and Pump Enable : 0x%02" PRIX8 "\n", ecu_register);

    const uint8_t enable_abs_and_communication = COMMUNICATION_MODULE_MASK | ABS_MASK;
    set_bits(&ecu_register, enable_abs_and_communication);
    printf("After ABS and Communication Enable : 0x%02" PRIX8 "\n", ecu_register);

    clear_bits(&ecu_register, COOLING_FAN_MASK);
    printf("After Fan Disable : 0x%02" PRIX8 "\n", ecu_register);

    const uint8_t toggle_headlight_and_sensor = PARKING_SENSOR_MASK | HEADLIGHT_MASK;
    toggle_bits(&ecu_register, toggle_headlight_and_sensor);
    printf("After Headlight and Sensor Toggle : 0x%02" PRIX8 "\n", ecu_register);

    const uint8_t enable_air_conditioning_and_wiper = WINDSHIELD_WIPER_MASK | AIR_CONDITIONING_MASK;
    set_bits(&ecu_register, enable_air_conditioning_and_wiper);
    printf("After Air Conditioning and Wiper Enable : 0x%02" PRIX8 "\n", ecu_register);

    const uint8_t disable_fuel_and_communication = COMMUNICATION_MODULE_MASK | FUEL_PUMP_MASK;
    clear_bits(&ecu_register, disable_fuel_and_communication);
    printf("After Fuel and Communication Disable : 0x%02" PRIX8 "\n", ecu_register);

    const uint8_t toggle_abs_and_wiper = WINDSHIELD_WIPER_MASK | ABS_MASK;
    toggle_bits(&ecu_register, toggle_abs_and_wiper);
    printf("After ABS and Wiper Toggle : 0x%02" PRIX8 "\n", ecu_register);

    uint8_t auxiliary_register = 0xFFU;
    printf("Initial Auxiliary Register : 0x%02" PRIX8 "\n", auxiliary_register);

    const uint8_t disable_headlight_and_fan = COOLING_FAN_MASK | HEADLIGHT_MASK;
    clear_bits(&auxiliary_register, disable_headlight_and_fan);
    printf("After Headlight and Fan Disable : 0x%02" PRIX8 "\n", auxiliary_register);

    const uint8_t toggle_communication_and_wiper = WINDSHIELD_WIPER_MASK | COMMUNICATION_MODULE_MASK;
    toggle_bits(&auxiliary_register, toggle_communication_and_wiper);
    printf("After Communication and Wiper Toggle : 0x%02" PRIX8 "\n", auxiliary_register);

    const uint8_t enable_fan_and_headlight = COOLING_FAN_MASK | HEADLIGHT_MASK;
    set_bits(&auxiliary_register, enable_fan_and_headlight);
    printf("After Fan and Headlight Enable : 0x%02" PRIX8 "\n", auxiliary_register);

    const uint8_t disable_abs_and_sensor = PARKING_SENSOR_MASK | ABS_MASK;
    clear_bits(&auxiliary_register, disable_abs_and_sensor);
    printf("After ABS and Sensor Disable : 0x%02" PRIX8 "\n", auxiliary_register);

    printf("Final Primary ECU Register : 0x%02" PRIX8 "\n", ecu_register);
    printf("Final Auxiliary ECU Register : 0x%02" PRIX8 "\n", auxiliary_register);

    return 0;
}





