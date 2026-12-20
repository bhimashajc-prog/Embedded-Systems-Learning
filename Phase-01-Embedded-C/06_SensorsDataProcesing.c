#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
int main(void) {
    uint8_t sensor_1 = 240U;
    printf("Sensor 1 : %" PRIu8 "\n", sensor_1);
    uint8_t sensor_2 = 160U;
    printf("Sensor 2 : %" PRIu8 "\n", sensor_2);

    printf("Direct sum : %d\n",sensor_1 + sensor_2);

    uint8_t truncated_sum = (uint8_t)(sensor_1 + sensor_2);
    printf("8 Bit Sum : %" PRIu8 "\n", truncated_sum);

    uint16_t correct_sum = (uint16_t)(sensor_1 + sensor_2);
    printf("16 Bit Sum : %" PRIu16 "\n", correct_sum);

    uint8_t average = (uint8_t)(correct_sum/2);
    printf("Average : %" PRIu8 "\n", average);
    

    return 0;
}