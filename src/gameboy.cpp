// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com
//
#include <stdint.h>
#include "gameboy.hpp"
#include "cpu.hpp"
#include "joypad.hpp"

#define T_CYCLES_PER_FRAME 70224

int cycle_amount  = 0;
int current_cycle = 0;

void GameBoy::run() {
    run_frame();
}
void GameBoy::run_frame() {
    _sdl->init();
    while (cycle_count <= T_CYCLES_PER_FRAME) {
        single_frame();
    }
}

void GameBoy::single_frame() {
    while ((_sdl->display_running)) {
        current_cycle = _cpu->step();
        cycle_count += current_cycle;

        _joypad->check();

        /* checks for pending ime */
        if (_cpu->ime_pending) {
            _cpu->_ime        = 1;
            _cpu->ime_pending = false;
        }

        if (cycle_count > 0) {
            _timer->tick(cycle_count);
            _ppu->dot_cycle(cycle_count);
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
}
