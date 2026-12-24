// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Programmer: Martin Montas, martinmontas1@gmail.com
//
#include "MBC1.hpp"
#include <stdint.h>
#include <iostream>

void MBC1::write(uint16_t addr, uint8_t data) {
    if ((addr >= 0x0000) && (addr <= 0x1FFF)) {
        /* Update  ram enable */
        _ramg = data;
        return;
    } else if ((addr >= 0x2000) && (addr <= 0x3FFF)) {
        /* Update  rom bank number: b bits */
        _bank_low = data;

    } else if ((addr >= 0x4000) && (addr <= 0x5FFF)) {

        /* Update RAM Bank/Upper ROM Bits */
        _bank_high = data;

    } else if ((addr >= 0x6000) && (addr <= 0x7FFF)) {
        /* Update  ram enable */
        _banking_mode = data;
    } else if ((addr >= 0xA000) && (addr <= 0xBFFF)) {
        /* ram writing */
    } else {
        std::cout << "This write is not allowed" << std::endl;
    }
}
uint8_t MBC1::read(uint16_t addr) {
    if (addr >= 0x0000 or addr <= 0x3FFF) {
        if (_banking_mode) {
            uint8_t _rom_bank   = (_bank_high << 5);
            uint8_t bank_offset = (addr - 0x4000);
            uint8_t index       = (_rom_bank * 0x4000) + bank_offset;
            return _rom[index];

        } else {
            return _rom[addr];
        }
    }
    if (addr >= 0x4000 or addr <= 0x7FFF) {
        uint8_t _rom_bank   = (_bank_high << 5) | _bank_low;
        uint8_t bank_offset = (addr - 0x4000);
        uint8_t index       = (_rom_bank * 0x4000) + bank_offset;
        return _rom[index];
    }
    return 0xFF;
}
