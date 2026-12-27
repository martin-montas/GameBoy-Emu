#ifndef _MBC0_HPP__
#define _MBC0_HPP__

#include "cartridge.hpp"
#include <vector>
#include <stdint.h>

class MBC0 : public Cartridge {
    std::vector<uint8_t> _rom; /* rom data */
    uint8_t              _ram[8192];

  public:
    inline MBC0(std::vector<uint8_t> rom) : _rom(rom) {
        //
    }

    inline uint8_t read(uint16_t addr) override {
        if (addr <= 0x7FFF) {
            return _rom[addr];
        } else if (addr >= 0xA000 && addr <= 0xBFFF) {
            return _ram[addr - 0xA000];
        }

        return 0xFF;
    }

    inline void write(uint16_t addr, uint8_t data) override {
        if (addr >= 0xA000 && addr <= 0xBFFF) {
            _ram[addr - 0xA000] = data;
        }
    }
};

#endif // _MBC0_HPP__
