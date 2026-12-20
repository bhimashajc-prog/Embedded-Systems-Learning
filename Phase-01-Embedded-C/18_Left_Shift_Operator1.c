#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main(void) {
    uint8_t value = 1U;

    for(uint8_t bit_position = 0U; bit_position < 8U;bit_position++){
        uint8_t bit_mask =(uint8_t)(value << bit_position);
        printf("Bit %" PRIu8 ": 0x%02" PRIX8 "\n",bit_position,bit_mask);
    } 
    return 0;
}