#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
int main(void) {
    uint8_t status_register = 0x06U;

    if((status_register & 0x02U) != 0U)
    {
        printf("Motor is ON\n");
    }else{
        printf("Motor is OFF\n");
    }



    return 0;
}