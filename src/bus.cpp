// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com
//
#include "bus.hpp"
// #include "MBC.hpp"
// #include "MBC0.hpp"
#include "serial.hpp"
#include "ppu.hpp"
#include "timer.hpp"

#include <fstream>
#include <iostream>
#include <stdint.h>
#include <stdio.h>
#include <string>
#include <vector>

// void Bus::check_rom_type() {
//   uint8_t type = romData[0x0147];
//   switch (type) {
//   case 0x00:
//   case 0x01:
//     // More cases should be defined here.
//     mbc = std::make_unique<MBC0>(romData);
//     break;
//   default:
//     throw std::runtime_error("Unsupported cartridge");
//   }
// }

void Bus::load_rom(const std::string& filename) {
    std::ifstream     file(filename, std::ios::binary);
    const size_t      chunk_size = 1024;
    std::vector<char> chunk(chunk_size);
    while (file.read(chunk.data(), chunk_size)) {
        this->romData.insert(this->romData.end(), chunk.begin(), chunk.begin() + file.gcount());
    }
    // Handle any remaining bytes
    if (file.gcount() > 0) {
        this->romData.insert(this->romData.end(), chunk.begin(), chunk.begin() + file.gcount());
    }
}

uint16_t Bus::read16(uint16_t addr) {
    uint8_t low_byte  = read8(addr);
    uint8_t high_byte = read8(addr + 1);
    return (high_byte << 8) | low_byte;
}

uint8_t Bus::read8(uint16_t addr) {
    // 0000-00FF  Boot ROM (while enabled)
    // 0100-3FFF  ROM bank 0
    // 4000-7FFF  ROM bank n
    // 8000-9FFF  VRAM
    // A000-BFFF  Cartridge RAM
    // C000-CFFF  WRAM bank 0
    // D000-DFFF  WRAM bank 1
    // E000-FDFF  Echo RAM
    // FE00-FE9F  OAM
    // FEA0-FEFF  Unusable
    // FF00-FF7F  I/O registers
    // FF80-FFFE  HRAM
    // FFFF       IE register

    if (addr == 0xD800) {
        return WRAM[addr - 0xC000];
    } else if (!(_dma_en) && addr < 0x8000) {
        return this->romData[addr];
    } else if (!(_dma_en) && addr >= 0x8000 && addr <= 0x9FFF) {
        return VRAM[addr - 0x8000];
    } else if (!(_dma_en) && addr >= 0xA000 && addr <= 0xBFFF) {
        // this should also go to mbc
        return EXTERNAL_RAM[addr - 0xA000];
    } else if (!(_dma_en) && addr >= 0xC000 && addr <= 0xDFFF) {
        return WRAM[addr - 0xC000];
    } else if (!(_dma_en) && addr >= 0xE000 && addr <= 0xFDFF) {
        return WRAM[addr - 0x2000];
    } else if (!(_dma_en) && addr >= 0xFE00 && addr <= 0xFE9F) {
        return OAM[addr - 0xFE00];
    } else if (!(_dma_en) && addr >= 0xFEA0 && addr <= 0xFEFF) {
        return 0xFF;
    } else if (!(_dma_en) && addr >= 0xFF00 && addr <= 0xFF7F) {
        if (addr >= 0xFF01 && addr <= 0xFF02) {
            return serial.read(addr);
        } else if (addr >= 0xFF04 && addr <= 0xFF07) {
            return _timer->read(addr);
        } else if (addr == 0xFF0F) {
            return _interrupt->read(addr);
        } else if (addr == 0xFF40) {
            return IO_REGISTERS[addr - 0xFF00];
        } else if (addr == 0xFF44) {
            return _ppu->read_ly();
        } else if (addr == 0xFF00) {
            return _joypad->read();
        } else {
            return IO_REGISTERS[addr - 0xFF00];
        }

    } else if (addr >= 0xFF80 && addr <= 0xFFFE) {
        return this->HRAM[addr - 0xFF80];
    } else if (addr == 0xFFFF) {
        return _interrupt->read(addr);
    } else {
        printf("Readable memory access out of bounds: %x\n", addr);
        // exit(1);
    }
    return 0xFF;
}

// void Memory::write(uint8_t data, uint16_t addr) {
//      cycle();
//      if (_dma_flag) {
//         /* If DMA in progress, wait 2 cycles before transferring */
//         if (++_dma_count >= 0) {
//            uint8_t   dma_data;
//             /* Transfer the data */
//             _mem[(_dma_addr >> 8) & 0xff]->read(dma_data,
//                                    _dma_addr | (uint16_t)(_dma_count & 0xff));
//             _oam->write(dma_data, (uint16_t)(_dma_count & 0xff));
//             /* Stop at 160 bytes transferred */
//             if (_dma_count == 0x9f) {
//                 _dma_flag = 0;
//             }
// //printf("DMA Write %04x %04x %02x %d\n", addr, (_dma_addr & 0xff00) | _dma_count, dma_data,
// _dma_count);
//             if (_mem[(addr >> 8) & 0xff]->bus() == 2) {
//                 cycle();
//                 return;
//             }
//             if (_mem[(addr >> 8) & 0xff]->bus() == _dma_bus) {
//                 cycle();
//                 return;
//             }
//          }
//      }
//      /* Do actual write */
//      _mem[(addr >> 8) & 0xff]->write(data, addr);
//      if (_mem[(addr >> 8) & 0xff]->bus() == 0) {
//          prev_bus = data;
//      } else {
//          prev_bus = 0xff;
//      }
//      cycle();
// }

void Bus::write8(uint16_t addr, uint8_t data) {
    // 0000-00FF  Boot ROM (while enabled)
    // 0100-3FFF  ROM bank 0
    // 4000-7FFF  ROM bank n
    // 8000-9FFF  VRAM
    // A000-BFFF  Cartridge RAM
    // C000-CFFF  WRAM bank 0
    // D000-DFFF  WRAM bank 1
    // E000-FDFF  Echo RAM
    // FE00-FE9F  OAM
    // FEA0-FEFF  Unusable
    // FF00-FF7F  I/O registers
    // FF80-FFFE  HRAM
    // FFFF       IE register

    if (_dma_flag) {
        if (++_dma_count <) {
        }
    }
    if (addr < 0x8000) {
        return;
    } else if (addr >= 0x8000 && addr <= 0x9FFF) {
        VRAM[addr - 0x8000] = data;
        return;
    } else if (addr >= 0xA000 && addr <= 0xBFFF) {
        EXTERNAL_RAM[addr - 0xA000] = data;
        return;
    }
    if (addr >= 0xC000 && addr <= 0xDFFF) {
        if (addr == 0xD800) {
            // printf("[WRITE D800] = %02X \n", data);
        }
        WRAM[addr - 0xC000] = data;
        return;
    } else if (addr >= 0xE000 && addr <= 0xFDFF) {
        WRAM[addr - 0x2000] = data;
        return;
    } else if (addr >= 0xFE00 && addr <= 0xFE9F) {
        OAM[addr - 0xFE00] = data;
        return;
    } else if (addr >= 0xFEA0 && addr <= 0xFEFF) {
        return; // unused
    } else if (addr >= 0xFF00 && addr <= 0xFF7F) {
        if (addr >= 0xFF01 && addr <= 0xFF02) {
            serial.write(addr, data);
            return;
        } else if (addr >= 0xFF04 && addr <= 0xFF07) {
            _timer->write(addr, data);
            return;
        } else if (addr == 0xFF0F) {
            _interrupt->write(addr, data);
            return;
        } else if (addr == 0xFF44) {
            _ppu->reset_ly(data);
            return;
        } // DMA transfer
        else if (addr == 0xFF46) {
            _dma_en = true;
            write_dma(data);

            return;
        } else {
            this->IO_REGISTERS[addr - 0xFF00] = data;
            return;
        }
    } else if (addr >= 0xFF80 && addr <= 0xFFFE) {
        this->HRAM[addr - 0xFF80] = data;
        return;
    } else if (addr == 0xFFFF) {
        _interrupt->write(addr, data);
        return;
    } else {
        printf("Writable memory access out of bounds: %X\n", addr);
    }
}

void Bus::dma_step() {
    /*
     * performas a single step in the dma process where 4 t cycles
     * passes to the rest of the
     * of the components of the gameboy except
     * the CPU.
     *
     */
    if (!_dma_en) {
        return;
    }
    /* gets dma data thru here */
    uint8_t data = read8(_dma_addr + _dma_count);

    // FIXME: write to OAM here
    _dma_count += 1;

    /* terminates at the end of dma: at 160 */
    if (_dma_count >= 160) {
        _dma_count = 0;
        _dma_en    = false;
        _dma_addr  = 0;
    }
}

void Bus::dma_write(uint8_t data) {
    if (_dma_en) {
        return;
    }
    if (_dma_cycle >= 4) {
        _dma_cycle -= 4;
        return;
    }
    _dma_en   = true;
    _dma_addr = ((uint16_t)data) << 8;
}

void Bus::write16(uint16_t addr, uint16_t data) {
    uint8_t low_byte  = data & 0xFF;
    uint8_t high_byte = (data >> 8) & 0xFF;
    write8(addr, low_byte);
    write8(addr + 1, high_byte);
}
