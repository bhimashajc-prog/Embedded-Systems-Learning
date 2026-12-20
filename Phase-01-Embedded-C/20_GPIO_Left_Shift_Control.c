#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define LED1_MASK (1U << 0U)
#define LED2_MASK (1U << 1U)
#define BUZZER_MASK (1U << 2U)
#define MOTOR_MASK (1U << 3U)
#define FAN_MASK (1U << 4U)
#define RELAY_MASK (1U << 5U)
#define SENSOR_MASK (1U << 6U)
#define ALARAM_MASK (1U << 7U)


int main(void){
    printf("----------TASK A&B----------");
    uint8_t gpio_register = 0x00U;
    printf("Initial GPIO Register : 0x%02" PRIX8 "\n",gpio_register);

    gpio_register |= LED1_MASK;
    printf("After LED 1 Enable : 0x%02" PRIX8 "\n",gpio_register);

    gpio_register |= MOTOR_MASK;
    printf("After Motor Enable : 0x%02" PRIX8 "\n",gpio_register);

    gpio_register |= RELAY_MASK;
    printf("After Relay Enable : 0x%02" PRIX8 "\n",gpio_register);

    gpio_register |= ALARAM_MASK;
    printf("After Alaram Enable : 0x%02" PRIX8 "\n",gpio_register);

    gpio_register ^= LED1_MASK;
    printf("After LED1 Toggle : 0x%02" PRIX8 "\n",gpio_register);

    uint8_t enable_fan_and_buzzer = BUZZER_MASK|FAN_MASK;
    gpio_register |= enable_fan_and_buzzer;
    printf("After Alaram and Fan Enable : 0x%02" PRIX8 "\n",gpio_register);

    uint8_t disable_relay_and_motor = MOTOR_MASK|RELAY_MASK;
    gpio_register &= (uint8_t)(~disable_relay_and_motor);
    printf("After Relay and Motar Disable : 0x%02" PRIX8 "\n",gpio_register);

    gpio_register ^= LED2_MASK;
    printf("After LED2 Toggle : 0x%02" PRIX8 "\n",gpio_register);


    printf("----------TASK C----------\n");
    const uint8_t both_fan_and_buzzer_ON = BUZZER_MASK|FAN_MASK;
    if((gpio_register & both_fan_and_buzzer_ON) == both_fan_and_buzzer_ON){
        printf("Are both fan and buzzer ON?: YES\n");
    }else{
        printf("Are both fan and buzzer ON?: NO\n");
    }

    const uint8_t both_relay_and_motor_OFF = MOTOR_MASK|RELAY_MASK;
    if((gpio_register & both_relay_and_motor_OFF) == 0U){
        printf("Are both motor and relay OFF? :YES\n");
    }else{
        printf("Are both motor and relay OFF? :NO\n");
    }

    const uint8_t atleast_LED1_or_LED2_ON = LED1_MASK|LED2_MASK;
    if((gpio_register & atleast_LED1_or_LED2_ON) != 0U){
        printf("Is at least one of LED 1 and LED 2 ON? :YES\n");
    }else{
        printf("Is at least one of LED 1 and LED 2 ON? :NO\n");
    }

    const uint8_t both_sensor_and_alaram_ON = SENSOR_MASK|ALARAM_MASK;
    if((gpio_register & both_sensor_and_alaram_ON) == both_sensor_and_alaram_ON){
        printf("Are both sensor and alarm ON? :YES\n");
    }else{
        printf("Are both sensor and alarm ON? :NO\n");
    }








    return 0;
}