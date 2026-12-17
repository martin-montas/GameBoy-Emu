// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com

#include "joypad.hpp"

uint8_t _select_bits;

void JoyPad::check() {
    while (SDL_PollEvent(&_sdl->event)) {
        switch (_sdl->event.type) {
        case SDL_QUIT:
            _sdl->display_running = false;
            break;
        case SDL_KEYDOWN:
            switch (_sdl->event.key.keysym.sym) {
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
        }
    }
}

void JoyPad::interrupt_handler() {
    if (_joyp_state) {
        _joypad     = _joyp_state;
        _joyp_state = 0;
        _interrupt->request_interrupt(INTERRUPT_JOYPAD);
    }
}

void JoyPad::press_button(JoyReg bit) {
    _joyp_state &= ~(0xFF & bit);
}

void JoyPad::release_button(JoyReg bit) {
    _joyp_state |= (0xFF & bit);
}

uint8_t JoyPad::read() {
    uint8_t value = 0xCF;
    value |= (_select_bits & 0x30);
    value &= (0xF0 | _button_state);
    return value;
}

void JoyPad::write(uint8_t value) {
    _select_bits = value & 0x30;
}
