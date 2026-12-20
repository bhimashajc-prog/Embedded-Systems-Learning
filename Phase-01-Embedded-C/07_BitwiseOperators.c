#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
int main(void) {
    uint8_t value_a = 0xACU;
    uint8_t value_b = 0x0FU;

    uint8_t result = value_a & value_b;
    printf("Result In Decimal : %" PRIu8 "\n", result);
    printf("Result In Hexadecimal : 0x%02" PRIX8 "\n", result);
    return 0;
}