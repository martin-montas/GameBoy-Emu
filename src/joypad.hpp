// Copyright 2022 Robot Locomotion Group @ CSAIL. All rights reserved.
// All components of this software are licensed under the GNU License.
// Author: Martin Montas, martinmontas1@gmail.com
#ifndef JOYPAD_HPP_
#define JOYPAD_HPP_

#include <cstdint>
#include <stdint.h>
#include "interface-interrupt.hpp"
#include "./sdl-utils.hpp"

// $FF00
// Bit 5 = P15 = select button group
// Bit 4 = P14 = select direction group
//
// Bit 3 = Down / Start
// Bit 2 = Up   / Select
// Bit 1 = Left / B
// Bit 0 = Right / A

enum JoyReg {
    JOYPAD_A      = (1 << 0),
    JOYPAD_B      = (1 << 1),
    JOYPAD_SELECT = (1 << 2),
    JOYPAD_START  = (1 << 3),

    JOYPAD_RIGHT = (1 << 4),
    JOYPAD_LEFT  = (1 << 5),
    JOYPAD_UP    = (1 << 6),
    JOYPAD_DOWN  = (1 << 7),
};

class IInterrupt;
class JoyPad {
    uint8_t     _joypad;         /* main joypad register */
    IInterrupt* _interrupt;      /* pointer to interrupt object */
    SDL*        _sdl;            /* pointer to sdl object */
    uint8_t     _joyp_state;     /* distinguish between direction/other key type */
    uint8_t     _joyp_selection; /* distinguish between direction/other key type */
    uint8_t     _joyp_select;    /* holds bit 4-5 after a write by cpu */
    bool        l_bits_set;      /* checks lower bits for requesting interrupts */

  public:
    explicit JoyPad(SDL* sdl, IInterrupt* interrupt)
        : _sdl(sdl), _joyp_select(0), _joypad(0xFF), _interrupt(interrupt), l_bits_set(false) {};
    void    release_button(JoyReg bit);
    void    press_button(JoyReg bit);
    uint8_t read();
    void    write(uint8_t value);
    void    set_button();
    void    check_register();
    bool    is_dpad_on();
    bool    is_select_keys_on();
    void    check();
    void    set_select_buttons_bit();
    void    unset_select_buttons_bit();
    void    set_pad_bit();
    void    interrupt_handler();

    void unset_pad_bit();
};

#endif // !JOYPAD_HPP_
