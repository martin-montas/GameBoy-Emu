#ifndef SRC_MBC0_HPP_
#define SRC_MBC0_HPP_

#include <stdint.h>
#include <vector>
#include "cartridge.hpp"

class MBC1 : public Cartridge {
    std::vector<uint8_t>& rom;

  public:
    MBC1(std::vector<uint8_t>& rom) : rom(rom) {}

    uint8_t read(uint16_t addr) {
        if (addr == 0x8000) {
            return rom[addr];
        }
        return 0xFF;
    }
    void write(uint16_t addr, uint8_t value) {
        //  finish this:
    }
};

#endif // SRC_MBC0_HPP_
