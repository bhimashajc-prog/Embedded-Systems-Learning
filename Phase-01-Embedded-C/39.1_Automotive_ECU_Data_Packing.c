#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>

#define OPERATING_MODE_POSITION 6U
#define MOTOR_SPEED_LEVEL_POSITION 4U
#define FAULT_CODE_POSITION 2U
#define MOTOR_ENABLED_POSITION 1U
#define SYSTEM_READY_POSITION 0U

#define TWO_BIT_VALUE_MASK 0x03U
#define ONE_BIT_VALUE_MASK 0x01U



bool pack_motor_data(uint8_t operating_mode,
                     uint8_t motor_speed_level,
                     uint8_t fault_code,
                     uint8_t motor_enabled,
                     uint8_t system_ready,
                     uint8_t *packed_data)
{
    if (packed_data == NULL)
    {
        return false;
    }

    if ((operating_mode > TWO_BIT_VALUE_MASK) ||
        (motor_speed_level > TWO_BIT_VALUE_MASK) ||
        (fault_code > TWO_BIT_VALUE_MASK) ||
        (motor_enabled > ONE_BIT_VALUE_MASK) ||
        (system_ready > ONE_BIT_VALUE_MASK))
    {
        return false;
    }

    *packed_data =
        (uint8_t)((operating_mode << OPERATING_MODE_POSITION) |
                  (motor_speed_level << MOTOR_SPEED_LEVEL_POSITION) |
                  (fault_code << FAULT_CODE_POSITION) |
                  (motor_enabled << MOTOR_ENABLED_POSITION) |
                  (system_ready << SYSTEM_READY_POSITION));

    return true;
}

bool unpack_motor_data(uint8_t packed_data,
                       uint8_t *operating_mode,
                       uint8_t *motor_speed_level,
                       uint8_t *fault_code,
                       uint8_t *motor_enabled,
                       uint8_t *system_ready)
{
    if ((operating_mode == NULL) ||
        (motor_speed_level == NULL) ||
        (fault_code == NULL) ||
        (motor_enabled == NULL) ||
        (system_ready == NULL))
    {
        return false;
    }

    *operating_mode =
        (uint8_t)((packed_data >> OPERATING_MODE_POSITION) &
                  TWO_BIT_VALUE_MASK);
    printf("Packed Data : %" PRIu8 "\n",*operating_mode);

    *motor_speed_level =
        (uint8_t)((packed_data >> MOTOR_SPEED_LEVEL_POSITION) &
                  TWO_BIT_VALUE_MASK);
    printf("Packed Data : %" PRIu8 "\n",*motor_speed_level);

    *fault_code =
        (uint8_t)((packed_data >> FAULT_CODE_POSITION) &
                  TWO_BIT_VALUE_MASK);
                  printf("Packed Data : %" PRIu8 "\n",*fault_code);

    *motor_enabled =
        (uint8_t)((packed_data >> MOTOR_ENABLED_POSITION) &
                  ONE_BIT_VALUE_MASK);
                  printf("Packed Data : %" PRId8 "\n",*motor_enabled);

    *system_ready =
        (uint8_t)((uint32_t)(packed_data >> SYSTEM_READY_POSITION) &
                  ONE_BIT_VALUE_MASK);
                  printf("Packed Data : %" PRIu8 "\n",*system_ready);

    return true;
}

int main(void){
    uint8_t packed_data = 0x00U;
    if (pack_motor_data(2U, 3U, 1U, 1U, 1U, &packed_data))
{
    printf("Packed Data : 0x%02" PRIX8 "\n", packed_data);
}
    uint8_t operating_mode = 0U;
    uint8_t motor_speed_level = 0U;
    uint8_t fault_code = 0U;
    uint8_t motor_enabled = 0U;
    uint8_t system_ready = 0U;


    unpack_motor_data(packed_data,
                          &operating_mode,
                          &motor_speed_level,
                          &fault_code,
                          &motor_enabled,
                          &system_ready);







    return 0;
}
