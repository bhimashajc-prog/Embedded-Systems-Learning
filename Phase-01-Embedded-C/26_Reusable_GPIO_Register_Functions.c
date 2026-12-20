#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define ALARM_MASK    (1U << 7U)
#define SENSOR_MASK    (1U << 6U)
#define RELAY_MASK    (1U << 5U)
#define FAN_MASK    (1U << 4U)
#define MOTOR_MASK    (1U << 3U)
#define BUZZER_MASK    (1U << 2U)
#define LED2_MASK    (1U << 1U)
#define LED1_MASK    (1U << 0U)

uint8_t set_bits(uint8_t reg, uint8_t mask)
{
    reg |= mask;
    return reg;
}

uint8_t clear_bits(uint8_t reg, uint8_t mask)
{
    reg &= (uint8_t)(~mask);
    return reg;
}

uint8_t toggle_bits(uint8_t reg, uint8_t mask)
{
    reg ^= mask;
    return reg;
}

int main(void)
{
    uint8_t gpio_register = 0x00U;
    printf("Initial Register : 0x%02" PRIX8 "\n", gpio_register);

    gpio_register = set_bits(gpio_register, LED1_MASK);
    printf("After LED1 Enable : 0x%02" PRIX8 "\n", gpio_register);

    gpio_register = set_bits(gpio_register, MOTOR_MASK);
    printf("After Motor Enable : 0x%02" PRIX8 "\n", gpio_register);

    const uint8_t enable_fan_and_buzzer = FAN_MASK | BUZZER_MASK;
    gpio_register = set_bits(gpio_register, enable_fan_and_buzzer);
    printf("After Fan and Buzzer Enable : 0x%02" PRIX8 "\n", gpio_register);

    const uint8_t enable_relay_and_alarm = ALARM_MASK | RELAY_MASK;
    gpio_register = set_bits(gpio_register, enable_relay_and_alarm);
    printf("After Relay and Alarm Enable : 0x%02" PRIX8 "\n", gpio_register);

    const uint8_t disable_motor_and_relay = MOTOR_MASK | RELAY_MASK;
    gpio_register = clear_bits(gpio_register, disable_motor_and_relay);
    printf("After Relay and Motor Disable : 0x%02" PRIX8 "\n", gpio_register);

    gpio_register = toggle_bits(gpio_register, LED1_MASK);
    printf("After LED1 Toggle : 0x%02" PRIX8 "\n", gpio_register);

    gpio_register = toggle_bits(gpio_register, LED2_MASK);
    printf("After LED2 Toggle : 0x%02" PRIX8 "\n", gpio_register);

    gpio_register = clear_bits(gpio_register, ALARM_MASK);
    printf("After Alarm Disable : 0x%02" PRIX8 "\n", gpio_register);

    gpio_register = toggle_bits(gpio_register, SENSOR_MASK);
    printf("After Sensor Toggle : 0x%02" PRIX8 "\n", gpio_register);

    uint8_t auxiliary_register = 0xFFU;
    printf("Initial Register : 0x%02" PRIX8 "\n", auxiliary_register);

    const uint8_t disable_LED1_and_LED2 = LED1_MASK | LED2_MASK;
    auxiliary_register = clear_bits(auxiliary_register, disable_LED1_and_LED2);
    printf("After LED1 and LED2 Disable : 0x%02" PRIX8 "\n", auxiliary_register);

    const uint8_t toggle_alarm_and_fan = ALARM_MASK | FAN_MASK;
    auxiliary_register = toggle_bits(auxiliary_register, toggle_alarm_and_fan);
    printf("After Fan and Alarm Toggle : 0x%02" PRIX8 "\n", auxiliary_register);

    const uint8_t set_sensor_and_motor = MOTOR_MASK | SENSOR_MASK;
    auxiliary_register = set_bits(auxiliary_register, set_sensor_and_motor);
    printf("After Sensor and Motor Set : 0x%02" PRIX8 "\n", auxiliary_register);

    printf("Final GPIO Register : 0x%02" PRIX8 "\n", gpio_register);
    printf("Final Auxiliary Register : 0x%02" PRIX8 "\n", auxiliary_register);

    return 0;
}