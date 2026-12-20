#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define LED_MASK (UINT32_C(1) << 4U)
#define MOTOR_MASK (UINT32_C(1) << 20U)
#define SENSOR_MASK (UINT32_C(1) << 31U)


int main(void) {

    uint32_t control_register = 0U;
    //Enable all devices
    control_register |= LED_MASK | MOTOR_MASK | SENSOR_MASK;
    printf("All Divices Enable : 0x%08" PRIX32 "\n\n",control_register);
    //Disable Motor
    control_register &= (uint32_t)(~MOTOR_MASK);
    printf("After Motor Disable : 0x%08" PRIX32 "\n\n",control_register);
    //Toggle Sensor
    control_register ^= SENSOR_MASK;
    printf("After Sensor Toggle : 0x%08" PRIX32 "\n\n",control_register);


    return 0;
}