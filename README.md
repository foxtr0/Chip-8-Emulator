# CHIP-8 Emulator

A CHIP-8 interpreter written in C++17, with graphics, keyboard input, and sound rendered through [raylib](https://github.com/raysan5/raylib).

I built this as a learning project to understand how a CPU works: fetch, decode, execute, memory, registers, timers, and the display.

![Space Invaders (David Winter)](preview/menu.png)
![](preview/ingame.png)
![Particle Demo (zeroZshadow)](preview/particles.png)

## Features

- Full CHIP-8 instruction set
- 64x32 monochrome display, scaled up to a 640x320 window
- Keyboard input mapped to the CHIP-8 hex keypad
- Delay and sound timers running at 60 Hz
- Square-wave beep driven by the sound timer

## Keypad mapping

The CHIP-8 keypad is mapped onto the left side of a QWERTY keyboard:

```
CHIP-8        Keyboard
1 2 3 C       1 2 3 4
4 5 6 D       Q W E R
7 8 9 E       A S D F
A 0 B F       Z X C V
```

## Building

Requirements:

- CMake 3.15 or newer
- A C++17 compiler (tested with MinGW-w64 on Windows)
- Internet access on the first configure, since raylib is downloaded with `FetchContent`

```bash
cmake -B build
cmake --build build
```

No system-wide install of raylib is needed.

## Running

1. Get a CHIP-8 ROM (see below).
2. Run the executable from the folder that contains the ROM, or set the working directory accordingly.

```bash
cd build
./Chip_8
```

> **Note:** the ROM path is currently set in `main.cpp`. Change it to point at your ROM file before running. Taking the path from the command line is planned.

### Where to get ROMs

No ROMs are included in this repository. Good sources of freely distributable ROMs:

- [Timendus's CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite), useful for checking instruction behaviour (IBM logo, corax+, flags, quirks)
- [CHIP-8 Archive](https://github.com/chip-8/chip-8-database) for games

## Test ROMs

Run these first to find remaining bugs:

| ROM | What it checks |
|---|---|
| `2-ibm-logo.ch8` | Basic display and drawing |
| `3-corax+.ch8` | Most opcodes |
| `4-flags.ch8` | VF behaviour for arithmetic and shift instructions |
| `5-quirks.ch8` | Interpreter behaviour choices |

## References

- [Cowgod's CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
- [Timendus's CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite)
- [raylib](https://www.raylib.com/)

## Status

Work in progress. The IBM logo, the keypad test, and some games run. Remaining work:

- Take the ROM path from the command line
- Run the full Timendus test suite and fix failing opcodes
- Remove debug output

## License

MIT
