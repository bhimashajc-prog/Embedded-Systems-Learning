#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>


int main(void) {
    uint8_t battery_percentage = 92U;
    int8_t outside_temperature = -15;
    uint16_t motor_speed = 4500U;
    uint32_t total_distance_in_metres = 250000U;
    uint8_t vehicle_speed = 120U;
    uint8_t fault_status_register = 0xA5U;


    printf("Battery Percentage     : %" PRIu8 " %%\n",
           battery_percentage);
    printf("Outside Temperature     : %" PRId8 " C\n",
           outside_temperature);
    printf("Motor Speed     : %" PRIu16 " RPM\n",
           motor_speed);
    printf("Total Distance     : %" PRIu32 " m\n",
           total_distance_in_metres);
    printf("Vehicle Speed     : %" PRIu8 " Km/h\n",
           vehicle_speed);
    printf("Fault registers     : 0x%02" PRIX8 "\n",
           fault_status_register);


    return 0;
}