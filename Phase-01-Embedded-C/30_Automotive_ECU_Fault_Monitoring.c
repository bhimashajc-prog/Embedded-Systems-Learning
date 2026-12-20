#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>

#define COMMUNICATION_FAULT_MASK 0x80U
#define BRAKE_FAULT_MASK 0x40U
#define BATTERY_FAULT_MASK 0x20U
#define TEMPERATURE_FAULT_MASK 0x10U
#define ABS_FAULT_MASK 0x08U
#define FUEL_PUMP_FAULT_MASK 0x04U
#define FAN_FAULT_MASK 0x02U
#define SENSOR_FAULT_MASK 0x01U

bool is_bit_set(uint8_t reg, uint8_t mask)
{
    return ((reg & mask) != 0U);
}
bool are_all_bits_set(uint8_t reg, uint8_t mask)
{
    return ((reg & mask) == mask);
}
bool are_any_bits_set(uint8_t reg, uint8_t mask)
{
    return ((reg & mask) != 0U);
}
bool are_all_bits_clear(uint8_t reg, uint8_t mask)
{
    return ((reg & mask) == 0U);
}
void print_startup_status(uint8_t reg, uint8_t mask){
    if(are_all_bits_clear(reg,mask)){
        printf("Fault Register : 0x%02 " PRIX8 "| Startup : ALLOWED\n\n",reg);
    }else{
        printf("Fault Register : 0x%02 " PRIX8 "| Startup : DENIED\n\n",reg);
    }
}




int main(void)
{
    const uint8_t fault_register = 0xB5U;
    printf("\nInitial Fault Register : 0x%02" PRIX8 "\n\n", fault_register);

    if (is_bit_set(fault_register, SENSOR_FAULT_MASK))
    {
        printf("Sensor Fault : ACTIVE\n");
    }
    else
    {
        printf("Sensor Fault : INACTIVE\n");
    }

    if (is_bit_set(fault_register, FAN_FAULT_MASK))
    {
        printf("Cooling Fan Fault : ACTIVE\n");
    }
    else
    {
        printf("Cooling Fan Fault : INACTIVE\n");
    }
    if (is_bit_set(fault_register, FUEL_PUMP_FAULT_MASK))
    {
        printf("Fuel Pump Fault : ACTIVE\n");
    }
    else
    {
        printf("Fuel Pump Fault : INACTIVE\n");
    }
    if (is_bit_set(fault_register, ABS_FAULT_MASK))
    {
        printf("ABS Fault : ACTIVE\n");
    }
    else
    {
        printf("ABS Fault : INACTIVE\n");
    }
    if (is_bit_set(fault_register, TEMPERATURE_FAULT_MASK))
    {
        printf("Temperature Fault : ACTIVE\n");
    }
    else
    {
        printf("Temperature Fault : INACTIVE\n");
    }
    if (is_bit_set(fault_register, BATTERY_FAULT_MASK))
    {
        printf("Battery Fault : ACTIVE\n");
    }
    else
    {
        printf("Battery Fault : INACTIVE\n");
    }
    if (is_bit_set(fault_register, BRAKE_FAULT_MASK))
    {
        printf("Brake Fault : ACTIVE\n");
    }
    else
    {
        printf("Brake Fault : INACTIVE\n");
    }
    if (is_bit_set(fault_register, COMMUNICATION_FAULT_MASK))
    {
        printf("Communication Fault : ACTIVE\n\n");
    }
    else
    {
        printf("Communication Fault : INACTIVE\n\n");
    }

    const uint8_t sensor_and_pump = SENSOR_FAULT_MASK | FUEL_PUMP_FAULT_MASK;
    if (are_all_bits_set(fault_register, sensor_and_pump))
    {
        printf("Sensor and Fuel Pump Both Active : YES\n");
    }
    else
    {
        printf("Sensor and Fuel Pump Both Active : NO\n");
    }
    const uint8_t temperature_and_battery = TEMPERATURE_FAULT_MASK | BATTERY_FAULT_MASK;
    if (are_all_bits_set(fault_register, temperature_and_battery))
    {
        printf("Temperature and Battery Both Active : YES\n");
    }
    else
    {
        printf("Temperature and Battery Both Active : NO\n");
    }
    const uint8_t abs_and_brake = BRAKE_FAULT_MASK | ABS_FAULT_MASK;
    if (are_any_bits_set(fault_register, abs_and_brake))
    {
        printf("Any ABS or Brake Fault : YES\n");
    }
    else
    {
        printf("Any ABS or Brake Fault : NO\n");
    }
    const uint8_t temperature_and_fan = TEMPERATURE_FAULT_MASK | FAN_FAULT_MASK;
    if (are_any_bits_set(fault_register, temperature_and_fan))
    {
        printf("Any Temperature or Fan Fault : YES\n");
    }
    else
    {
        printf("Any Temperature or Fan Fault : NO\n");
    }
    const uint8_t abs_and_fan_with_brake = FAN_FAULT_MASK | abs_and_brake;
    if (are_all_bits_clear(fault_register, abs_and_fan_with_brake))
    {
        printf("ABS,Fan and Brake All Clear : YES\n");
    }
    else
    {
        printf("ABS,Fan and Brake All Clear : NO\n");
    }
    const uint8_t battery_and_communication = COMMUNICATION_FAULT_MASK | BATTERY_FAULT_MASK;
    if (are_all_bits_clear(fault_register, battery_and_communication))
    {
        printf("Battery and Communication All Clear : YES\n");
    }
    else
    {
        printf("Battery and Communication All Clear : NO\n");
    }
    const uint8_t sensor_and_fan = SENSOR_FAULT_MASK | FAN_FAULT_MASK;
    if (are_all_bits_set(fault_register, sensor_and_fan))
    {
        printf("Sensor and Fan All Active : YES\n");
    }
    else
    {
        printf("Sensor and Fan All Active : NO\n");
    }
    const uint8_t all_eight_faults = SENSOR_FAULT_MASK | FUEL_PUMP_FAULT_MASK | COMMUNICATION_FAULT_MASK | FAN_FAULT_MASK | ABS_FAULT_MASK | TEMPERATURE_FAULT_MASK | BATTERY_FAULT_MASK | BRAKE_FAULT_MASK;
    if (are_all_bits_clear(fault_register, all_eight_faults))
    {
        printf("All Faults Clear : YES\n\n");
    }
    else
    {
        printf("All Faults Clear : NO\n\n");
    }
    printf("--- Vehicle Startup Permission ---\n\n");

    const uint8_t combined_critical_fault_mask = BATTERY_FAULT_MASK | FUEL_PUMP_FAULT_MASK | BRAKE_FAULT_MASK | TEMPERATURE_FAULT_MASK;
    print_startup_status(fault_register,combined_critical_fault_mask);
    print_startup_status(0x00U,combined_critical_fault_mask);
    print_startup_status(0x01U,combined_critical_fault_mask);
    print_startup_status(0x40U,combined_critical_fault_mask);
    print_startup_status(0xFFU,combined_critical_fault_mask);
    print_startup_status(0x8BU,combined_critical_fault_mask);
    print_startup_status(0x04U,combined_critical_fault_mask);

    printf("Initial Fault Register : 0x%02 " PRIX8 "\n",fault_register);
    printf("Final Fault Register : 0x%02 " PRIX8 "\n",fault_register);
    

    
   



    return 0;
}