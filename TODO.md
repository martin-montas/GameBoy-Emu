# Project TODOs

---
This is the TLDR:
The ROM0 region (0000-3FFF):
has banks 0x4000 in size (so multiply the bank number by this to get the base offset)
when mode is 1 uses bank2 (shifted left by 5) as the bank number
when mode is 0, uses 0 as the bank number
Uses the address as the offset within that bank (technically & 0x3FFF but that's a noop)
The ROM1 region (4000-7FFF):
has banks 0x4000 in size
Uses bank2 (shifted left by 5) plus bank1 as the bank number, regardless of mode
Uses the address &0x3FFF (or alternatively the address minus 0x4000) as the offset within the bank
The RAM region (A000-BFFF):
If RAM is disabled, ignores writes and returns open bus for reads
has banks 0x2000 in size (so multiply the bank number by this to get the base offset)
when mode is 1 uses bank2 (unshifted) as the bank number
when mode is 0, uses 0 as the bank number
and uses the address &0x1FFF (or alternatively the address minus A000) as the offset within that bank

All accesses must be wrapped around the size of the region - it's possible to set bank numbers higher than the amount of memory in the cartridge and it just wraps. 
You can ignore the mode register and implement ROM0 as always using bank 0 and RAM as always using bank2, and it will only break tests.
Technically MBC1M multicarts use mode 1 too but those have a slightly different mapping so need implementing separately anyway

---
```
offset = address - 0xA000

Then:
physical index =
(RAM_bank 0x2000)+ offset

```

### fix immediately
---
- for now: write MBC1
- for now: write MBC0

- **ALSO**: check this out:
https://github.com/dtabacaru/SADGE/blob/main/Sadge.Core/LcdController.cpp

---

### Milestones:
- [X] CPU.
- [X] Finish bus.
- [X] Boot rom rendering.
- [X] Finish timer
- [X] Finish Interrupt
- [X] Dmg Acid2 test rom.
- [X] Finish PPU.
- [X] Implement DMA
- [X] Finish joypad.
- [ ] CPU-PPU-TIMER sync.
- [ ] Finish audio

---
