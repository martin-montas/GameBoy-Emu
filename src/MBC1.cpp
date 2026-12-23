#include "MBC1.hpp"
#include <stdint.h>

void write(uint16_t addr, uint8_t value) {
    //  finish this:
}

uint8_t read(uint16_t addr) {
    if (addr == 0x8000) {
        return rom[addr];
    }
    return 0xFF;
}
