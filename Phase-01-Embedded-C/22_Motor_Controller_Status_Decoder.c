#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main(void) {
    printf("----- Motor Controller Status -----\n");

    uint8_t status_register = 0xB7U;
    printf("Status Register : 0x%02" PRIX8 "\n",status_register);

    const uint8_t operating_mode =
    (uint8_t)(((uint32_t)status_register >> 6U) & 0x03U);
    printf("Operating Mode : %" PRIu8 "\n",operating_mode);

    const uint8_t motor_speed_level =
    (uint8_t)(((uint32_t)status_register >> 4U) & 0x03U);
    printf("Motor Speed Level : %" PRIu8 "\n",motor_speed_level);

    const uint8_t fault_code =
    (uint8_t)(((uint32_t)status_register >> 2U) & 0x03U);
    printf("Fault Code : %" PRIu8 "\n",fault_code);

    const uint8_t motor_enabled =
    (uint8_t)(((uint32_t)status_register >> 1U) & 0x01U);
    printf("Motor Enabled : %" PRIu8 "\n",motor_enabled);

    const uint8_t system_ready =
    (uint8_t)(((uint32_t)status_register >> 0U) & 0x01U);
    printf("System Ready : %" PRIu8 "\n",system_ready);
    


    return 0;
}