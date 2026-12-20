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

    *motor_speed_level =
        (uint8_t)((packed_data >> MOTOR_SPEED_LEVEL_POSITION) &
                  TWO_BIT_VALUE_MASK);

    *fault_code =
        (uint8_t)((packed_data >> FAULT_CODE_POSITION) &
                  TWO_BIT_VALUE_MASK);

    *motor_enabled =
        (uint8_t)((packed_data >> MOTOR_ENABLED_POSITION) &
                  ONE_BIT_VALUE_MASK);

    *system_ready =
        (uint8_t)((uint32_t)(packed_data >> SYSTEM_READY_POSITION) &
                  ONE_BIT_VALUE_MASK);

    return true;
}



int main(void)
{
    uint8_t packed_data = 0U;

    printf("--- Transmitting ECU ---\n\n");

    bool operation_status =
        pack_motor_data(2U,
                        3U,
                        1U,
                        1U,
                        1U,
                        &packed_data);

    if (operation_status)
    {
        printf("Normal Motor Configuration Test 1 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               packed_data);
    }
    else
    {
        printf("Normal Motor Configuration Test 1 : FAILED\n");

        return 1;
    }

    operation_status =
        pack_motor_data(1U,
                        2U,
                        2U,
                        0U,
                        1U,
                        &packed_data);

    if (operation_status)
    {
        printf("Normal Motor Configuration Test 2 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               packed_data);
    }
    else
    {
        printf("Normal Motor Configuration Test 2 : FAILED\n");

        return 1;
    }

    operation_status =
        pack_motor_data(0U,
                        0U,
                        0U,
                        0U,
                        0U,
                        &packed_data);

    if (operation_status)
    {
        printf("Normal Motor Configuration Test 3 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               packed_data);
    }
    else
    {
        printf("Normal Motor Configuration Test 3 : FAILED\n");

        return 1;
    }

    operation_status =
        pack_motor_data(3U,
                        3U,
                        3U,
                        1U,
                        1U,
                        &packed_data);

    if (operation_status)
    {
        printf("Normal Motor Configuration Test 4 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               packed_data);
    }
    else
    {
        printf("Normal Motor Configuration Test 4 : FAILED\n");

        return 1;
    }

    operation_status =
        pack_motor_data(3U,
                        0U,
                        0U,
                        0U,
                        0U,
                        &packed_data);

    if (operation_status)
    {
        printf("Normal Motor Configuration Test 5 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               packed_data);
    }
    else
    {
        printf("Normal Motor Configuration Test 5 : FAILED\n");

        return 1;
    }

    operation_status =
        pack_motor_data(0U,
                        3U,
                        0U,
                        0U,
                        0U,
                        &packed_data);

    if (operation_status)
    {
        printf("Normal Motor Configuration Test 6 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               packed_data);
    }
    else
    {
        printf("Normal Motor Configuration Test 6 : FAILED\n");

        return 1;
    }

    operation_status =
        pack_motor_data(0U,
                        0U,
                        3U,
                        0U,
                        0U,
                        &packed_data);

    if (operation_status)
    {
        printf("Normal Motor Configuration Test 7 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               packed_data);
    }
    else
    {
        printf("Normal Motor Configuration Test 7 : FAILED\n");

        return 1;
    }

    operation_status =
        pack_motor_data(0U,
                        0U,
                        0U,
                        1U,
                        1U,
                        &packed_data);

    if (operation_status)
    {
        printf("Normal Motor Configuration Test 8 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               packed_data);
    }
    else
    {
        printf("Normal Motor Configuration Test 8 : FAILED\n");

        return 1;
    }

    uint8_t invalid_test_data = 0xAAU;

    operation_status =
        pack_motor_data(4U,
                        0U,
                        0U,
                        0U,
                        0U,
                        &invalid_test_data);

    if (operation_status)
    {
        printf("Invalid Motor Configuration Test 1 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    else
    {
        printf("Invalid Motor Configuration Test 1 : FAILED\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    operation_status =
        pack_motor_data(0U,
                        4U,
                        0U,
                        0U,
                        0U,
                        &invalid_test_data);

    if (operation_status)
    {
        printf("Invalid Motor Configuration Test 2 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    else
    {
        printf("Invalid Motor Configuration Test 2 : FAILED\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }

    operation_status =
        pack_motor_data(0U,
                        0U,
                        4U,
                        0U,
                        0U,
                        &invalid_test_data);

    if (operation_status)
    {
        printf("Invalid Motor Configuration Test 3 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    else
    {
        printf("Invalid Motor Configuration Test 3 : FAILED\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }

    operation_status =
        pack_motor_data(0U,
                        0U,
                        0U,
                        2U,
                        0U,
                        &invalid_test_data);

    if (operation_status)
    {
        printf("Invalid Motor Configuration Test 4 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    else
    {
        printf("Invalid Motor Configuration Test 4 : FAILED\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }

    operation_status =
        pack_motor_data(0U,
                        0U,
                        0U,
                        0U,
                        2U,
                        &invalid_test_data);

    if (operation_status)
    {
        printf("Invalid Motor Configuration Test 5 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    else
    {
        printf("Invalid Motor Configuration Test 5 : FAILED\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }

    operation_status =
        pack_motor_data(255U,
                        0U,
                        0U,
                        0U,
                        0U,
                        &invalid_test_data);

    if (operation_status)
    {
        printf("Invalid Motor Configuration Test 6 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    else
    {
        printf("Invalid Motor Configuration Test 6 : FAILED\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }

    operation_status =
        pack_motor_data(0U,
                        255U,
                        0U,
                        0U,
                        0U,
                        &invalid_test_data);

    if (operation_status)
    {
        printf("Invalid Motor Configuration Test 7 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    else
    {
        printf("Invalid Motor Configuration Test 7 : FAILED\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }

    operation_status =
        pack_motor_data(0U,
                        0U,
                        255U,
                        0U,
                        0U,
                        &invalid_test_data);

    if (operation_status)
    {
        printf("Invalid Motor Configuration Test 8 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    else
    {
        printf("Invalid Motor Configuration Test 8 : FAILED\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }

    operation_status =
        pack_motor_data(0U,
                        0U,
                        0U,
                        255U,
                        0U,
                        &invalid_test_data);

    if (operation_status)
    {
        printf("Invalid Motor Configuration Test 9 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    else
    {
        printf("Invalid Motor Configuration Test 9 : FAILED\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }

    operation_status =
        pack_motor_data(0U,
                        0U,
                        0U,
                        0U,
                        255U,
                        &invalid_test_data);

    if (operation_status)
    {
        printf("Invalid Motor Configuration Test 10 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    else
    {
        printf("Invalid Motor Configuration Test 10 : FAILED\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }

    operation_status =
        pack_motor_data(1U,
                        2U,
                        3U,
                        1U,
                        1U,
                        NULL);

    if (operation_status)
    {
        printf("Invalid Motor Configuration Test 11 : SUCCESS\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }
    else
    {
        printf("Invalid Motor Configuration Test 11 : FAILED\n");

        printf("Packed Data : 0x%02" PRIX8 "\n\n",
               invalid_test_data);
    }

    uint8_t operating_mode = 0U;
    uint8_t motor_speed_level = 0U;
    uint8_t fault_code = 0U;
    uint8_t motor_enabled = 0U;
    uint8_t system_ready = 0U;

    task_function(0xB7U,2,3,1,1,1);



    return 0;
}