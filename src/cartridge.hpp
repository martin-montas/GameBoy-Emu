// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com

#ifndef SRC_CARTRIDGE_HPP_
#define SRC_CARTRIDGE_HPP_

#include <stdint.h>
#include <cstddef>

class Cartridge {
  protected:
    uint8_t* _rom;
    size_t   _size;
    uint32_t _bank;     /* current RAM bank  */
    uint32_t _mask;     /* current RAM bank  */
    uint32_t _ram_bank; /* current RAM bank  */
    bool     _has_ram;  /* checks MBC has RAM */
    size_t   _ram_size;

  public:
    virtual ~Cartridge()                               = 0; /* contructor gets  freed here */
    virtual uint8_t read(uint16_t addr)                = 0; /* gets overritten on mbcX class */
    virtual void    write(uint16_t addr, uint8_t data) = 0; /* gets overritten on mbcX class */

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
};

#endif // !SRC_CARTRIDGE_HPP_
