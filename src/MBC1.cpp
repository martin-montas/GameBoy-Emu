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
        _ram_enabled = true;

    } else if ((addr >= 0x2000) && (addr <= 0x3FFF)) {
        /* Update  rom bank number: b bits */
        _bank_low = (data & 0x0F);

    } else if ((addr >= 0x4000) && (addr <= 0x5FFF)) {
        /* Update RAM Bank/Upper ROM Bits */
        _bank_high = (data & 0x03);

    } else if ((addr >= 0x6000) && (addr <= 0x7FFF)) {
        /* Update  ram enable */
        _banking_mode = (data & 0x01);

    } else if ((addr >= 0xA000) && (addr <= 0xBFFF)) {
        /* ram writing */
        if (!_ram_enabled) {
            return;
        }
        if (!_banking_mode) {
            /* If banking mode is 0 use bank 0 */
            uint16_t offset = (addr - 0xA000);
            _ram[offset]    = data;

        } else {
            uint16_t offset = (_bank_high * 0x2000) + (addr - 0xA000);
            _ram[offset]    = data;
        }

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
    } else if (addr >= 0x4000 or addr <= 0x7FFF) {
        uint8_t _rom_bank   = (_bank_high << 5) | _bank_low;
        uint8_t bank_offset = (addr - 0x4000);
        uint8_t index       = (_rom_bank * 0x4000) + bank_offset;
        return _rom[index];
    } else if ((addr >= 0xA000) && (addr <= 0xBFFF)) {
        if (!_banking_mode) {
            uint16_t offset = (addr - 0xA000);
            return _ram[offset];
        } else {
            uint16_t offset = (_bank_high * 0x2000) + (addr - 0xA000);
            return _ram[offset];
        }
    }
    return 0xFF;
}
