// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com

#include "joypad.hpp"

bool JoyPad::is_dpad_on() {
    bool dpad = !((_joy_buttons >> 4) & 1);
    if (dpad) {
        return true;
    }
    return false;
}

void JoyPad::check() {
    SDL_PollEvent(&_sdl->event);
    switch (_sdl->event.type) {
    case SDL_QUIT:
        _sdl->display_running = false;
        break;
    case SDL_KEYDOWN:
        switch (_sdl->event.key.keysym.sym) {
        case SDLK_x:
            set_select_buttons_bit();
            press_button(JOYPAD_B);
            break;
        case SDLK_z:
            set_select_buttons_bit();
            press_button(JOYPAD_A);
            break;
        case SDLK_SPACE:
            set_select_buttons_bit();
            press_button(JOYPAD_START);
            break;
        case SDLK_UP:
            set_pad_bit();
            press_button(JOYPAD_UP);
            break;
        case SDLK_RIGHT:
            set_pad_bit();
            press_button(JOYPAD_RIGHT);
            break;
        case SDLK_LEFT:
            set_pad_bit();
            press_button(JOYPAD_LEFT);
            break;
        case SDLK_DOWN:
            set_pad_bit();
            press_button(JOYPAD_DOWN);
            break;
        }
        break;

    case SDL_KEYUP:
        switch (_sdl->event.key.keysym.sym) {
        case SDLK_x:
            unset_select_buttons_bit();
            release_button(JOYPAD_B);
            break;
        case SDLK_z:
            unset_select_buttons_bit();
            release_button(JOYPAD_A);
            break;
        case SDLK_SPACE:
            unset_select_buttons_bit();
            release_button(JOYPAD_START);
            break;
        case SDLK_UP:
            unset_pad_bit();
            release_button(JOYPAD_UP);
            break;
        case SDLK_RIGHT:
            unset_pad_bit();
            release_button(JOYPAD_RIGHT);
            break;
        case SDLK_LEFT:
            unset_pad_bit();
            release_button(JOYPAD_LEFT);
            break;
        case SDLK_DOWN:
            unset_pad_bit();
            release_button(JOYPAD_DOWN);
            break;
        }
    }
}

void JoyPad::set_select_buttons_bit() {
    _joy_buttons &= ~(1 << 5);
}

void JoyPad::unset_select_buttons_bit() {
    _joy_buttons |= (1 << 5);
}

void JoyPad::set_pad_bit() {
    _joy_buttons &= ~(1 << 4);
}

void JoyPad::unset_pad_bit() {
    _joy_buttons |= (1 << 4);
}

bool JoyPad::is_select_keys_on() {
    bool select = !((_joy_buttons >> 5) & 1);
    if (select) {
        return true;
    }
    return false;
}

void JoyPad::press_button(uint8_t bit) {
    _joy_buttons &= ~(bit);
}

void JoyPad::release_button(uint8_t bit) {
    _joy_buttons |= (bit);
}

uint8_t JoyPad::read() {
    uint8_t joy_ret = 0;

    /* these  bits are always set */
    joy_ret |= (1 << 7);
    joy_ret |= (1 << 6);

    /* get bit 5-4 from CPU */
    joy_ret |= _joy_select;

    // TODO: you are here!!
    /* get the joypad values from the user */
    //
}

void JoyPad::write(uint8_t value) {
    _joy_select = value & 0x30;
}
