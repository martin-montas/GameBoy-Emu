// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Programmer: Martin Montas, martinmontas1@gmail.com
//
#ifndef SRC_MBC1_HPP_
#define SRC_MBC1_HPP_

#include <stdint.h>
#include <vector>
#include <stdint.h>
#include "cartridge.hpp"

class MBC1 : public Cartridge {
    std::vector<uint8_t> _rom;          /* rom data */
    std::vector<uint8_t> _ram;          /* allocated memory for the mbc */
    uint8_t              _bank_low;     /* the 5 bits long register */
    uint8_t              _bank_high;    /* the 2 bits long register */
    bool                 _ram_enabled;  /* the ram register */
    bool                 _banking_mode; /* displays the 2 mode of banking: bool */

  public:
    bool _has_ram; /* whether MBC has ram */

    inline uint8_t ram_size() {
        switch (_rom[0x0149]) {
        case 0x00:
            return (uint8_t)2048;
            break;
        case 0x01:
            return (uint8_t)8192;
            break;
        case 0x02:
            return (uint8_t)8192;
            break;
        case 0x03:
            return (uint8_t)32768;
            break;
        case 0x04:
            return (uint8_t)65536;
            break;
        case 0x05:
            return (uint8_t)131072;
            break;
        default:
            break;
        }
        return 0x00;
    }
    inline MBC1(std::vector<uint8_t> rom)
        : _rom(rom), _has_ram(false), _bank_low(0x01), _bank_high(0x00), _banking_mode(0),
          _ram_enabled(false) {
        _ram.resize(ram_size());
    }

    /*
     * @brief: this read function returns data.
     * based on the states of the MBC1 registers.
     * @param[1]: address to be use for writing.
     * @return: addr data to be read.
     *
     */
    uint8_t read(uint16_t addr) override;
    /*
     * @brief: this are mainly for registers writes
     *
     * @param[1]: data to be written.
     * @param[2]: address to be use for writing.
     * @return: void.
     */
    void write(uint16_t addr, uint8_t data) override;
};

#endif // SRC_MBC0_HPP_
