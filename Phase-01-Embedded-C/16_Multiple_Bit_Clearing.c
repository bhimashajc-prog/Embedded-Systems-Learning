#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>


#define LED_MASK       0x01U
#define MOTOR_MASK     0x02U
#define FAN_MASK       0x04U
#define SENSOR_MASK    0x08U


int main(void) { 

    uint8_t control_register = 0x0FU;
    printf("Initial Register : 0x%02" PRIX8 "\n",control_register);
    const uint8_t disable_mask = MOTOR_MASK | SENSOR_MASK;
    printf("Disable Mask : 0x%02" PRIX8 "\n",disable_mask);
    control_register &= (uint8_t)(~disable_mask);
    printf("Final Register : 0x%02" PRIX8 "\n",control_register);
    
    return 0;
}