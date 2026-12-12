// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com
#ifndef SRC_GAME_BOY_HPP_
#define SRC_GAME_BOY_HPP_

#include <stdint.h>

#include "cpu.hpp"
#include "sdl-utils.hpp"
#include "instructions.hpp"
#include "bus.hpp"
#include "serial.hpp"
#include "dma.hpp"
#include "timer.hpp"
#include "joypad.hpp"
#include "interrupt.hpp"
#include "ppu.hpp"

/*
 * @brief: starts the main GameBoy components and runs most of
 * subsystems. its the main class for the whole game.
 */
// class SystemBus;
class GameBoy {
    Cpu*       _cpu;             /* pointer to cpu object */
    Serial*    _serial;          /* pointer to serial object */
    Timer*     _timer;           /* pointer to timer object */
    Bus*       _bus;             /* pointer to bus object */
    DMA*       _dma;             /* pointer to dma object */
    Ppu*       _ppu;             /* pointer to ppu object */
    Interrupt* _interrupt;       /* pointer to interrupt object */
    JoyPad*    _joypad;          /* pinter to joypad object */
    SDL*       _sdl;             /* pointer to SDL2 object */
    bool       emulationRunning; /* bool to emulator running state */
    int        cycle_count = 0;  /* counter to CPU's T cycles */
    uint8_t    _opcode;          /* current instruction */

    void interrupt_handler();
    void unhalt();

  public:
    inline explicit GameBoy(const std::string file) {
        _interrupt = new Interrupt();
        _timer     = new Timer(_interrupt);
        _ppu       = new Ppu(_interrupt);
        _joypad    = new JoyPad();
        _dma       = new DMA();
        _bus       = new Bus(file, _timer, _interrupt, _joypad, _dma);
        _dma->set_bus(_bus);
        _bus->attach(_ppu);

        _sdl = new SDL();
        _cpu = new Cpu(_bus, _interrupt);
        _interrupt->attach(_cpu);
        _ppu->attach(_bus);
        emulationRunning = true;
    }

    void run();
};
#endif // SRC_GAME_BOY_HPP_
