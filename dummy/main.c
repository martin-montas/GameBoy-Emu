#include <stdio.h>
#include <stdint.h>

uint8_t select_buttons = 0b00000001;

int main() {
    uint8_t value = 0b11000000;

    value |= (select_buttons);

    printf("0b%08b\n", value);
    return 0;
}
