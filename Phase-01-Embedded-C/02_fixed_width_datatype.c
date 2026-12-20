#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main() {
    uint8_t battery_percentage = 85U;
    int8_t temperature = -10;
    uint16_t motor_speed = 3500U;

    printf("Battery     : %" PRIu8 " %%\n",
           battery_percentage);
    printf("Temperature     : %" PRId8 " C\n",
           temperature);
    printf("Motor_speed     : %" PRIu16 " RPM\n",
           motor_speed);
    return 0;
}