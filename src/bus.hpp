// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com
//
#ifndef SRC_BUS_HPP_
#define SRC_BUS_HPP_

#include "MBC.hpp"
#include "serial.hpp"
#include "system-bus.hpp"
#include "ppu.hpp"
#include "dma.hpp"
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
    DMA*        _dma;             /* pointer to DMA */
    uint8_t     _joyp_section;    /* tracks the select type of keys */
    bool        _dma_flag;        /* flag for checking if dma is enabled */
    uint16_t    _dma_addr;        /* holds the cuma is enabledrrent dma addr  */
    int         _dma_cycle;       /* waits before the first dma transfer */
    bool        _dma_en;          /* tells if dma is enabled  */
    int         _dma_count;       /* holds the current dma byte offset */
    uint8_t     _current_buttons; /* holds the keys state */

    std::unique_ptr<MBC> mbc;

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
    explicit Bus(const std::string file, Timer* timer, IInterrupt* interrupt, JoyPad* joypad,
                 DMA* dma)
        : _timer(timer), _interrupt(interrupt), _dma(dma), _dma_en(false), _dma_addr(0),
          _dma_count(0) {
        load_rom(file);
        _joypad = joypad;
        // check_rom_type();
    }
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

    /*
     * @brief: DMA transfer function. it reads from the memory address
     */
    // TODO: to the following functions

    // How That Works Step by Step
    // CPU writes XX to FF46: The CPU stores a single byte XX into the DMA register ($FF46).
    // DMA latches the source page ($XX00): The DMA controller takes XX as the high byte of the
    // source address, giving a 160-byte source block from $XX00 through $XX9F (for example, writing
    // $C0 copies $C000–$C09F). DMA copies bytes into OAM ($FE00–$FE9F): Over the next 160 M-cycles
    // (640 T-cycles), the DMA engine reads one byte per M-cycle from $XX00 + i and writes it to
    // $FE00 + i (for i from 0 to 159).
    //

    // this is a summary of DMA thanks to gemini
    uint8_t dma_read();
    void    dma_write(uint8_t data);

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
     * @brief handles dma from within the Bus object for ease of use.
     * @param[in]: nothing.
     * @returns: void.
     */
    void dma_step();

    /*
     * @brief: Loads the rom file into the
     * romData vector
     * @param[in]: File name that will be used as rom.
     */
    void load_rom(const std::string& filename);
};

#endif // SRC_BUS_HPP_
