#include <stdio.h>

int main(void) {
    unsigned reg = 0x03U;
    printf("Decimal     : %u\n", reg);
    printf("Hexadecimal : 0x%02X\n", reg); 
    return 0;
}