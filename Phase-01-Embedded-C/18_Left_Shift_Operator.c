#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main(void) {
    uint8_t value = 1U;
    printf("%d\n",value);
//     Bit position:  7 6 5 4 3 2 1 0

// Original:      0 0 0 0 0 0 0 1    = 1

// Shift by 1:    0 0 0 0 0 0 1 0    = 2

// Shift by 2:    0 0 0 0 0 1 0 0    = 4

// Shift by 3:    0 0 0 0 1 0 0 0    = 8

    uint8_t result =(uint8_t)(value << 3U);
    printf("%d",result);
    return 0;
}