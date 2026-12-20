#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main(void) {
    uint8_t value_a = 200U;
    uint8_t value_b = 100U;

    printf("Direct Addition : %d\n",value_a + value_b );

    uint8_t result = (uint8_t)(value_a + value_b);
    printf("Stored result : %" PRIu8 "\n", result);

    
    return 0;
}