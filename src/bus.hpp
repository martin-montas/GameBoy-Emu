// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com
//
#ifndef SRC_BUS_HPP_
#define SRC_BUS_HPP_

#include "cartridge.hpp"
#include "serial.hpp"
#include "system-bus.hpp"
#include "ppu.hpp"
#include "joypad.hpp"

#include <memory>
#include <stdint.h>
#include <string>
#include <vector>

#define HRAM_SIZE 0x7F
#define IRAM_SIZE 8192
#define OAM_SIZE  0xA0
#define VRAM_SIZE 0x2000
#define WRAM_SIZE 0x2000
#define IO_SIZE   0x80

/* For counting  cycles for dma */
extern int _dma_count;

/*
 * @brief: this class deals with memory mappings
 * for reading and writing to RAM and reading to ROM.
 */
class Ppu;
class Timer;
class IInterrupt;
class JoyPad;
class Bus : public SystemBus {
    Serial      serial;           /* serial buffer object */
    Ppu*        _ppu;             /* pointer to pixel object */
    Timer*      _timer;           /* pointer to timer object */
    IInterrupt* _interrupt;       /* pointer to interrupt object */
    JoyPad*     _joypad;          /* pointer to joypad object */
    Cartridge*  _cart;            /* pointer to the cartridge object */
    uint16_t    _dma_addr;        /* holds start dma addr */
    int         _dma_count;       /* used to count dma */
    uint8_t     _dma_bus;         /* holds dma data */
    uint8_t     _dma_data;        /* holds dma data */
    uint8_t     _joyp_section;    /* tracks the select type of keys */
    uint8_t     _current_buttons; /* holds the keys state */

    // std::unique_ptr<MBC> mbc;

    /*
     * @brief: Based on the 0x147 byte of the rom
     * file the gameboy goes in different  different
     * mode where diffent type of RAM memory gets
     * allocated and more.
     */
    void check_rom_type();

    /* @brief: memory arrays initialize with zeroes
     * each of them hold the amount of memory specified
     * in the official pandocs website.
     */
    uint8_t HRAM[HRAM_SIZE]       = {};
    uint8_t IRAM[IRAM_SIZE]       = {};
    uint8_t VRAM[VRAM_SIZE]       = {};
    uint8_t WRAM[WRAM_SIZE]       = {};
    uint8_t OAM[OAM_SIZE]         = {};
    uint8_t IO_REGISTERS[IO_SIZE] = {};
    uint8_t EXTERNAL_RAM[8192]    = {};
    uint8_t INTERRUPT[1]          = {};

  public:
    explicit Bus(const std::string file, Timer* timer, IInterrupt* interrupt, JoyPad* joypad)

        : _timer(timer), _interrupt(interrupt), _joypad(joypad) {

        load_rom(file);
        // check_rom_type();
    }

    void dma_step();

    bool _dma_flag;
    /* @brief: holds rom data. the ROM Can have extra memory
     * given by its type which can be MBC0, MBC1 etc.
     */
    std::vector<uint8_t> romData;

    bool ram_enabled = false;
    /*
     * @brief: Reads based the 16 bit memory data
     * from ROM/RAM.
     *
     */

    void attach(Ppu* ppu) {
        _ppu = ppu;
    }
    /* @brief: methods made for memory operations:
     * read8, write8, read16, and write16.
     * @param[in]: address to be written/read/
     * @param[in]: data data to be written at address
     * specified.
     */
    uint8_t  read8(uint16_t addr);
    uint16_t read16(uint16_t addr);
    void     write8(uint16_t addr, uint8_t data);
    void     write16(uint16_t addr, uint16_t data);

    void dma_write(uint8_t data);

    /*
     * @brief: The follow methods are  setters and getters
     * for the interrupt registers: currently not implemented.
     */
    uint8_t getIE() {
        return 0;
    }
    uint8_t getIF() {
        return 0;
    }
    void setIF(uint8_t data) {
        return;
    }

    /*
     * @brief: Loads the rom file into the
     * romData vector
     * @param[in]: File name that will be used as rom.
     */
    void load_rom(const std::string& filename);
};

#endif // SRC_BUS_HPP_
