# Project TODOs
---

- better implement `JOYPAD` now
---


```c
const double TARGET_FPS = 60.0;
const double FRAME_TIME = 1.0 / TARGET_FPS;

Uint64 frequency = SDL_GetPerformanceFrequency();
Uint64 last_time = SDL_GetPerformanceCounter();

double accumulator = 0.0;

while (running) {
    Uint64 current_time = SDL_GetPerformanceCounter();
    double delta_time =
        (double)(current_time - last_time) / frequency;
    last_time = current_time;
    accumulator += delta_time;
    while (accumulator >= FRAME_TIME) {
        update();
        accumulator -= FRAME_TIME;
    }
    render();
}





```



---
Alright, so what you have is an instruction stepped CPU that returns T cycles. In your emulator frame loop, you probably 
take the returned value from cpu.step() and use it to step things like the PPU, assuming that you PPU is dot stepped 
(1 T cycle = 1 PPU dot).

In your frame loop, apart from using that number to step the other components, you need to accumulate elapsed cycles in some 
kind of elapsedTCycles field. Then, your frame loop will consist of a while (elapsedTCycles < T_CYCLES_PER_FRAME) {} 
where T_CYCLES_PER_FRAME is, as the name suggests, 70224. 

After that while loop exits, you need to reset and prepare your accumulator for the next frame. You do it by elapsedTCycles -= 
T_CYCLES_PER_FRAME. Notice that we don't simply set the value to 0. This is because an instruction stepped CPU may not finish 
its last instruction of the frame on a clean T-cycle boundary between instructions. You are more likely to have overshot by a 
couple T-cycles. This extra work that your CPU did on this frame has to be subtracted from the following frame in order to 
keep your whole system running in real time instead of slowly fast forwarding your GameBoy compared to the real hardware or a 
well timed emulator, relative to the host.

That whole frame loop is typically wrapped in another function, let's call it `executeFrame()`, that is called 60 times per 
second for 60 FPS. To make sure that you do this, you need to sync the emulated system to 60fps by waiting out the remaining 
1/60th period after returning from that function. The easiest thing to do is to sync to wall clock time, where you take the 
current millis before and after the function call and then you sleep the thread for 16.6ms minus the difference. More 
advanced techniques involve syncing to video (VSYNC) or syncing to audio.

After that `executeFrame()` function returns, the host system pulls the generated audio sample frame from the core and 
pushes it to the audio line to keep it nice and fed, and updates the visible frame buffer with new data sent by the core. 

In the particular case of the GameBoy, where the PPU can be turned on and off at any moment, this means that emulated 
video frames will almost always not align with host frames. If you simply take whatever is in the PPU frame buffer at 
the end of the frame to update the window, you are most likely going to get tearing, where a section of the screen 
shows data from the previous frame, and the other shows data for the new frame.

To solve this I recommend letting the PPU itself send new framebuffer data to the host via a push API, that the host 
then uses to update the window. The moment that this occurs would be at VBLANKs in the PPU, or when it is turned off 
(to properly show the off color without a VBLANK trigger). `Whatever logic you currently have for stepping your system 
goes in the body of the while loop (referred to as the frame loop)`. So you can think of each iteration as 
performing one instruction's worth of work (which is a variable amount, so you need to return that T cycles counter from the CPU).

ok I get it. I appreciate taking the time for this 
what do you mean by wall clock time?

ArkoSammy12 [EMU],  — 6:12 PM

Your programming language probably has some function in its standard library that lets you get the current time in 
milliseconds since the program has started, or a way to get some date timestamp. That is what I mean by "wall clock" time
ArkoSammy12 [EMU],  — 6:13 PM

These values are only useful for us when we take the difference between 2 of these values to measure elapsed time between 
2 moments in time, represented by the places where you call the corresponding function
If you call it once before executeFrame() and then again afterwards, you can subtract the result of the second call 
with the first to get how long executeFrame() took to execute

```

---



### fix immediately
---
- finish DMA
- finish the joypad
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
