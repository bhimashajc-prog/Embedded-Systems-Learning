#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define LED_MASK      0x01U
#define MOTOR_MASK    0x02U
#define FAN_MASK      0x04U
#define SENSOR_MASK   0x08U
#define TIMER_MASK    0x10U

int main(void)
{
    uint8_t control_register = 0x00U;

    printf("Initial Register : 0x%02" PRIX8 "\n",
           control_register);

    /* Enable LED */
    control_register |= LED_MASK;
    printf("After LED Enable : 0x%02" PRIX8 "\n",
           control_register);

    /* Enable Motor */
    control_register |= MOTOR_MASK;
    printf("After Motor Enable : 0x%02" PRIX8 "\n",
           control_register);

    /* Enable Sensor */
    control_register |= SENSOR_MASK;
    printf("After Sensor Enable : 0x%02" PRIX8 "\n",
           control_register);

    /* Check LED Status */
    if ((control_register & LED_MASK) != 0U)
    {
        printf("LED : ON\n");
    }
    else
    {
        printf("LED : OFF\n");
    }

    /* Check Motor Status */
     if ((control_register & MOTOR_MASK) != 0U)
    {
        printf("MOTOR : ON\n");
    }
    else
    {
        printf("MOTOR : OFF\n");
    }

    /* Check Fan Status */
     if ((control_register & FAN_MASK) != 0U)
    {
        printf("FAN : ON\n");
    }
    else
    {
        printf("FAN : OFF\n");
    }

    /* Check Sensor Status */
     if ((control_register & SENSOR_MASK) != 0U)
    {
        printf("SENSOR : ON\n");
    }
    else
    {
        printf("SENSOR : OFF\n");
    }

    return 0;
}