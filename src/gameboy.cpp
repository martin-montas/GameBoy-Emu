// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com
//
#include <stdint.h>
#include "gameboy.hpp"
#include "cpu.hpp"
#include "joypad.hpp"

#include <SDL2/SDL.h>

#define T_CYCLES_PER_FRAME 70224
const double FRAME_TIME = (double)T_CYCLES_PER_FRAME / 4194304.0;

void GameBoy::run() {
    _sdl->init();
    const Uint64 frequency = SDL_GetPerformanceFrequency();
    while (_sdl->display_running) {
        Uint64 start = SDL_GetPerformanceCounter();
        execute_frame();
        Uint64 end       = SDL_GetPerformanceCounter();
        double elapsed   = (double)(end - start) / frequency;
        double remaining = FRAME_TIME - elapsed;
        if (remaining > 0.0) {
            SDL_Delay((Uint32)(remaining * 1000.0));
        }
    }
}

void GameBoy::execute_frame() {
    for (int i = 0; i < T_CYCLES_PER_FRAME; i++) {
        single_frame();
    }
    // cycle_count -= T_CYCLES_PER_FRAME;
}

void GameBoy::single_frame() {
    int current_cycle = _cpu->step();
    // cycle_count += current_cycle;
    _joypad->check();
    /* checks for pending ime */
    if (_cpu->ime_pending) {
        _cpu->_ime        = 1;
        _cpu->ime_pending = false;
    }
    if (current_cycle > 0) {
        _timer->tick(current_cycle);
        _ppu->dot_cycle(current_cycle);
        if (_ppu->can_render) {
            _sdl->frame_step(_ppu->frame_buff);
            _ppu->clear_can_render();
        }
    }
    /* is cpu halted */
    if (_cpu->halted) {
        if (((_interrupt->_IF & _interrupt->_IE) & 0x1F) != 0) {
            _cpu->halted = false;
        }
    }
    /* handles interrupt */
    if (_cpu->_ime) {
        if (((_interrupt->_IF & _interrupt->_IE) & 0x1F) != 0) {
            _interrupt->exec_handler();
            _cpu->_ime = 0;
        }
    }
}
