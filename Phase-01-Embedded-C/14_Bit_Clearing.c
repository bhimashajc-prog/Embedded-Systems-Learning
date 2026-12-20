#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>


#define LED_MASK    0x01U
#define MOTOR_MASK  0x02U
#define FAN_MASK    0x04U


int main(void) {
    uint8_t control_register = 0x07U;
    printf("Initial Register : 0x%02" PRIX8 "\n",control_register);

    control_register &= (uint8_t)(~MOTOR_MASK);
    printf("Initial Motor Disable : 0x%02" PRIX8 "\n",control_register);

    control_register &= (uint8_t)(~MOTOR_MASK);
    printf("Initial Motor Disable Again : 0x%02" PRIX8 "\n",control_register);

    return 0;
}