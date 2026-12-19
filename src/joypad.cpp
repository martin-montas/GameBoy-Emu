// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com

#include "joypad.hpp"

void JoyPad::check() {
    while (SDL_PollEvent(&_sdl->event)) {
        switch (_sdl->event.type) {
        case SDL_QUIT:
            _sdl->display_running = false;
            exit(0);
            break;
        case SDL_KEYDOWN:
            if (_sdl->event.key.repeat) {
                break;
            }
            switch (_sdl->event.key.keysym.sym) {
            case SDLK_ESCAPE:
                _sdl->display_running = false;
                break;
            case SDLK_x:
                press_button(JOYPAD_B);
                break;
            case SDLK_z:
                press_button(JOYPAD_A);
                break;
            case SDLK_SPACE:
                press_button(JOYPAD_START);
                break;
            case SDLK_UP:
                press_button(JOYPAD_UP);
                break;
            case SDLK_RIGHT:
                press_button(JOYPAD_RIGHT);
                break;
            case SDLK_LEFT:
                press_button(JOYPAD_LEFT);
                break;
            case SDLK_DOWN:
                press_button(JOYPAD_DOWN);
                break;
            }
            break;

        case SDL_KEYUP:
            switch (_sdl->event.key.keysym.sym) {
            case SDLK_x:
                release_button(JOYPAD_B);
                break;
            case SDLK_z:
                release_button(JOYPAD_A);
                break;
            case SDLK_SPACE:
                release_button(JOYPAD_START);
                break;
            case SDLK_UP:
                release_button(JOYPAD_UP);
                break;
            case SDLK_RIGHT:
                release_button(JOYPAD_RIGHT);
                break;
            case SDLK_LEFT:
                release_button(JOYPAD_LEFT);
                break;
            case SDLK_DOWN:
                release_button(JOYPAD_DOWN);
                break;
            }
            break;
        }
    }
}

void JoyPad::release_button(JoyReg bit) {
    _joyp_state |= (0xFF & bit);
}

uint8_t JoyPad::read() {
    uint8_t value = 0xC0;
    value |= _select_bits;
    if ((_select_bits & 0x10) == 0) {
        value |= ((_joyp_state >> 4) & 0xF);
    }
    if ((_select_bits & 0x20) == 0) {
        value |= (_joyp_state & 0xF);
    }
    return value;
}

void JoyPad::press_button(JoyReg bit) {
    uint8_t prev = read() & 0x0F;
    _joyp_state &= ~(0xFF & bit);
    uint8_t curr = read() & 0x0F;
    if ((prev & ~curr) != 0) {
        _interrupt->request_interrupt(INTERRUPT_JOYPAD);
    }
}

void JoyPad::write(uint8_t value) {
    uint8_t prev = read() & 0x0F;
    _select_bits = value & 0x30;
    uint8_t curr = read() & 0x0F;
    if ((prev & ~curr) != 0) {
        _interrupt->request_interrupt(INTERRUPT_JOYPAD);
    }
}
