# Project TODOs
---
- make `dma` be handled inside bus objects. doing this you could prevent cpu to only access HRAM
- keep investigating about `DMA`
- do something like this: 
```c
What I mean is that **the CPU and DMA controller are two different bus clients**, and they don't have the same memory access permissions during DMA.

On the original Game Boy (DMG), when OAM DMA is active, the CPU is restricted to accessing HRAM (`0xFF80–0xFFFE`).

### **1. What happens to the CPU?**

Suppose your CPU executes:

```
LD A, ($C000)
```

Normally, it reads from WRAM.

But while DMA is active, the CPU cannot access WRAM. That access is blocked.

However, this instruction:

```
LD A, ($FF80)
```

can still access HRAM during DMA.

The general rule is:

| Memory region | CPU access during DMA |
| ------------- | --------------------- |
| ROM           | Restricted            |
| VRAM          | Restricted            |
| External RAM  | Restricted            |
| WRAM          | Restricted            |
| OAM           | Restricted            |
| I/O registers | Restricted            |
| HRAM          | Accessible            |
| IE (`0xFFFF`) | Restricted            |

### **2. What happens to the DMA controller?**

Here's the important distinction.

Imagine you start DMA by writing `0xC0` to `0xFF46`.

Your DMA controller must copy:

```
C000 → FE00
C001 → FE01
C002 → FE02
...
C09F → FE9F
```

Even though the CPU cannot access WRAM during DMA, the DMA controller must still be able to read WRAM.

Otherwise, DMA would never work!

That's why I recommend separating the access paths.

### **3. How to structure this in your emulator**

Conceptually, you could have:

```
// CPU memory access
uint8_t Bus::read8(uint16_t addr) {
    if (_dma_en && !is_hram(addr)) {
        return 0xFF;
    }

    return read_memory(addr);
}
```

And a separate internal memory access function:

```
// DMA memory access
uint8_t Bus::dma_read8(uint16_t addr) {
    return read_memory(addr);
}
```

Here, `read_memory()` performs the actual memory mapping without applying CPU DMA restrictions.

Your DMA controller would then use:

```
uint8_t data = bus->dma_read8(_dma_addr + _dma_count);
bus->dma_write_oam(_dma_count, data);
```

This keeps the responsibilities separate:

- CPU: subject to DMA bus restrictions.
- DMA: allowed to perform its transfer.
- Bus: responsible for memory mapping.

**The key concept:** DMA restricts the CPU's access to the bus; it doesn't prevent the DMA controller from accessing the memory it needs to transfer.
```

### fix immediately
---
- finish the joypad
- finish DMA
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
- [ ] Implement DMA
- [ ] Finish joypad.
- [ ] CPU-PPU-TIMER sync.
- [ ] Finish audio

---
