// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com

#include "joypad.hpp"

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
    if ((_joy_buttons & 0xFF) == 15) {
        l_bits_set = true;
    } else if ((l_bits_set) && ((_joy_buttons & 0xFF) < 15)) {
        l_bits_set = false;
        _interrupt->request_interrupt(INTERRUPT_JOYPAD);
    }
}

void JoyPad::press_button(uint8_t bit) {
    _joy_buttons &= ~(bit);
}

void JoyPad::release_button(uint8_t bit) {
    _joy_buttons |= (bit);
}

uint8_t JoyPad::read() {
    uint8_t joy_ret = 0xC0;
    /* get selection bits */
    joy_ret |= _joy_select;
    /* action buttons selected */
    if (!(_joy_select & (1 << 5))) {
        joy_ret &= (_joy_buttons & 0x0F);
    }
    /* direction buttons selected */
    if (!(_joy_select & (1 << 4))) {
        joy_ret &= ((_joy_buttons >> 4) & 0x0F);
    }
    return joy_ret;
}

void JoyPad::write(uint8_t value) {
    if ((_joy_buttons & 0x0F) < 15) {
        _interrupt->request_interrupt(INTERRUPT_JOYPAD);
    }
    _joy_select = value & 0x30;
    _interrupt->request_interrupt(INTERRUPT_JOYPAD);
}
