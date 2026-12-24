// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com

#ifndef SRC_CARTRIDGE_HPP_
#define SRC_CARTRIDGE_HPP_

#include <stdint.h>
#include <cstddef>

class Cartridge {
  protected:
    uint8_t* _data;
    size_t   _size;
    uint32_t _bank;     /* current RAM bank  */
    uint32_t _mask;     /* current RAM bank  */
    uint32_t _ram_bank; /* current RAM bank  */
    bool     _has_ram;  /* checks MBC has RAM */

  public:
    // Cartridge(uint8_t* data, std::size_t size) : _data(data), _size(size), _bank(0x4000) {
    //     _mask = (uint32_t)size - 1;
    // }

    virtual ~Cartridge()                               = 0; /* contructor gets  freed here */
    virtual uint8_t read(uint16_t addr)                = 0; /* gets overritten on mbcX class */
    virtual void    write(uint16_t addr, uint8_t data) = 0; /* gets overritten on mbcX class */
};

#endif // !SRC_CARTRIDGE_HPP_
