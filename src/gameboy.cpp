// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com
//
#include <stdint.h>
#include "gameboy.hpp"
#include "cpu.hpp"
#include "joypad.hpp"

#define GB_SINGLE_FRAME 70224

int cycle_amount = 0;

// #define GB_CPU_HZ       4194304
// #define GB_SINGLE_FRAME 70224
//
// void GameBoy::run() {
//     _sdl->init();
//
//     // SDL performance counter frequency
//     const double frequency =
//         static_cast<double>(SDL_GetPerformanceFrequency());
//
//     // How many SDL counter ticks one Game Boy frame takes
//     const double frame_ticks =
//         frequency * GB_SINGLE_FRAME / GB_CPU_HZ;
//
//     // Next frame deadline
//     double next_frame =
//         static_cast<double>(SDL_GetPerformanceCounter());
//
//     int cycle_count = 0;
//
//     while (_sdl->display_running) {
//
//         // Execute instructions until one frame's cycles are accumulated
//         while (cycle_count < GB_SINGLE_FRAME) {
//
//             // Handle SDL events
//             _joypad->check();
//
//             // Execute CPU instruction
//             int current_cycle = _cpu->step();
//
//             if (current_cycle > 0) {
//                 cycle_count += current_cycle;
//
//                 // Advance hardware
//                 _timer->tick(current_cycle);
//                 _ppu->dot_cycle(current_cycle);
//                 _dma->tick(current_cycle);
//             }
//         }
//
//         // Present the completed frame
//         _sdl->render();
//
//         // Preserve excess cycles for the next frame
//         cycle_count -= GB_SINGLE_FRAME;
//
//         // Advance the frame deadline
//         next_frame += frame_ticks;
//
//         // Synchronize with real time
//         double now = static_cast<double>(
//             SDL_GetPerformanceCounter()
//         );
//
//         if (next_frame > now) {
//             double remaining_ms =
//                 (next_frame - now) * 1000.0 / frequency;
//
//             SDL_Delay(static_cast<Uint32>(remaining_ms));
//         }
//     }
// }

int  current_cycle = 0;
void GameBoy::run() {
    _sdl->init();
    while ((_sdl->display_running)) {
        current_cycle = _cpu->step();
        cycle_amount += current_cycle;

        if (cycle_amount >= GB_SINGLE_FRAME) {

            /* cync frame */
            cycle_amount -= GB_SINGLE_FRAME;
            // TODO
        }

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
