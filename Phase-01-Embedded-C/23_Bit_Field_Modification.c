#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define SPEED_POSITION 4U 
#define SPEED_VALUE_MASK 0x03U //Existing Speed
#define SPEED_MASK (SPEED_VALUE_MASK << SPEED_POSITION) //(0x03U << 4U)

int main(void) {

    uint8_t config_register = 0xB7U;
    const uint8_t new_speed = 1U;  //Want to change to new speed from 3 to 1

    printf("Initial Register : 0x%02" PRIX8 "\n",config_register);

    if(new_speed <= SPEED_VALUE_MASK){
        config_register &= (uint8_t)(~SPEED_MASK);
        printf("After Cleaning Bit : 0x%02" PRIX8 "\n",config_register);

        config_register |= (uint8_t)((uint32_t)new_speed << SPEED_POSITION);
        printf("Final Register : 0x%02" PRIX8 "\n",config_register);
    }else{
        printf("Error : Invalid Speed Value\n");
        return 1;
    }

    uint8_t speed_level = ((uint8_t)((uint32_t)config_register >> SPEED_POSITION) & SPEED_VALUE_MASK);
    printf("Speed Level : %" PRIu8 "\n",speed_level);


    return 0;
}