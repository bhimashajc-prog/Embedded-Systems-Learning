#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
int main(void) {
    uint8_t reg = 0x0FU;
    printf("Initial reg : 0x%02" PRIX8 "\n",
           reg);

    uint8_t result = (uint8_t)(~reg);
    printf("Initial result : 0x%02" PRIX8 "\n",
           result);
    return 0;
}