#include "MBC1.hpp"
#include <stdint.h>
#include <iostream>

void MBC1::write(uint16_t addr, uint8_t data) {
    if ((addr >= 0x0000) && (addr <= 0x1FFF)) {
        /* Update  ram enable */

    } else if ((addr >= 0x2000) && (addr <= 0x3FFF)) {
        /* Update  rom bank number: b bits */
        _bank_low = data;

    } else if ((addr >= 0x4000) && (addr <= 0x5FFF)) {

        /* Update RAM Bank/Upper ROM Bits */
        _bank_high = data;

    } else if ((addr >= 0x6000) && (addr <= 0x7FFF)) {

        /* Update  ram enable */
        _banking_mode = data;

    } else {
        std::cout << "This write is not allowed" << std::endl;
    }
}
uint8_t read(uint16_t addr) {}
