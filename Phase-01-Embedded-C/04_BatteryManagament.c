#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main(void) {
    uint8_t battery_percentage = 3U;
    for(uint8_t i = 0U;i<6U;i++){
        if(battery_percentage > 0U){
        battery_percentage--;
        }
        printf("Battery Percentage  : %" PRIu8 " %%\n",battery_percentage);
    }

    return 0;
}