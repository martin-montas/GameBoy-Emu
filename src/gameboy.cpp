// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com
//
#include <stdint.h>
#include "gameboy.hpp"
#include "cpu.hpp"
#include "joypad.hpp"

void GameBoy::run() {
    _sdl->init();
    while (_sdl->display_running) {

        _joypad->check();

        int current_cycle = _cpu->step();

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
}
