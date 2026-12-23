#ifndef SRC_MBC0_HPP_
#define SRC_MBC0_HPP_

#include <stdint.h>
#include <vector>
#include <stdint.h>
#include "cartridge.hpp"

class MBC1 : public Cartridge {
    std::vector<uint8_t> _rom;     /* rom data */
    bool                 _has_ram; /* whether MBC has ram */
  public:
    MBC1(std::vector<uint8_t>& rom) : _rom(rom), _has_ram(false) {}
    uint8_t read(uint16_t addr) override;
    void    write(uint8_t data, uint16_t addr) override;
};

#endif // SRC_MBC0_HPP_
