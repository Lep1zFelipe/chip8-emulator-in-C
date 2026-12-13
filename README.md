# CHIP-8 Emulator

An interpreter for the CHIP-8 virtual machine, written in C99 with SDL2 for graphics, input and audio.

CHIP-8 is an interpreted language from the 1970s, originally run on the RCA COSMAC VIP. This project implements the full original instruction set and runs classic programs such as Pong, Tetris and Brix.

## Screenshots

| Pong | Brix | Tetris |
| :---: | :---: | :---: |
| <img src="docs/screenshots/PONG.png" alt="Pong" width="300"> | <img src="docs/screenshots/BRIX.png" alt="Brix" width="300"> | <img src="docs/screenshots/TETRIS.png" alt="Tetris" width="300"> |

## Features

- Complete implementation of the 35 original CHIP-8 instructions
- 64x32 monochrome display rendered through an SDL2 streaming texture, with a configurable scale factor
- Fixed 60 Hz main loop that drives rendering and the delay and sound timers
- CPU throughput of roughly 800 instructions per second, decoupled from the frame rate
- 440 Hz square-wave tone generated in an SDL2 audio callback while the sound timer is active
- 16-key hexadecimal keypad mapped to a QWERTY keyboard
- ROM and window scale selected from the command line
- Tested with Timendus' CHIP-8 test suite

## Architecture

The emulator core is independent of the platform layer. `chip8.c` contains only the machine state and the fetch-decode-execute cycle, and has no SDL dependency. Rendering, audio and input are handled in separate modules.

| Module | Responsibility |
| --- | --- |
| `src/chip8.c` | Machine state, ROM loading, instruction decoding and execution |
| `src/display.c` | SDL2 window, renderer and conversion of the 1-bit framebuffer to RGBA |
| `src/audio.c` | SDL2 audio device and square-wave oscillator |
| `src/main.c` | Command-line options, main loop, timing, input handling and timer updates |

### Machine specification

| Component | Implementation |
| --- | --- |
| Memory | 4 KB; programs loaded at `0x200`, font sprites at `0x000` |
| Registers | Sixteen 8-bit registers `V0`-`VF`, 16-bit index register `I` |
| Stack | 16 levels for subroutine return addresses |
| Timers | 8-bit delay and sound timers, decremented at 60 Hz |
| Display | 64x32 pixels, sprites drawn with XOR and collision detection in `VF` |
| Input | 16-key hexadecimal keypad |

### Timing

Each iteration of the main loop corresponds to one 60 Hz frame (about 16.67 ms):

1. Process SDL input and window events.
2. Execute a batch of CPU cycles (instructions per second divided by 60).
3. Upload the framebuffer to the GPU and present it.
4. Decrement the delay and sound timers.
5. Start or pause the audio device according to the sound timer.
6. Sleep for the remainder of the frame.

## Building

### Dependencies

- GCC
- GNU Make
- SDL2 development libraries

```bash
# Debian / Ubuntu
sudo apt install build-essential libsdl2-dev

# Arch Linux
sudo pacman -S base-devel sdl2

# Fedora
sudo dnf install gcc make SDL2-devel
```

### Compilation

```bash
make        # build the emulator (produces ./main)
make clean  # remove the binary
```

The project compiles cleanly with `-Wall -Wextra -Werror`.

## Usage

```bash
./main [--rom <path>] [--scale <factor>]
```

| Option | Description | Default |
| --- | --- | --- |
| `--rom <path>` | Path to the CHIP-8 program to load | `games/PONG` |
| `--scale <factor>` | Size of each CHIP-8 pixel on screen; the window is 64x32 multiplied by this value | `20` (1280x640) |

Examples:

```bash
./main                                # Pong at the default size
./main --rom games/TETRIS             # Tetris
./main --rom games/BRIX --scale 10    # Brix in a 640x320 window
./main --rom games/tests/3-corax+.ch8 # run a test ROM
```

Programs are provided in the `games/` directory.

### Controls

| CHIP-8 keypad | Keyboard |
| --- | --- |
| `1` `2` `3` `C` | `1` `2` `3` `4` |
| `4` `5` `6` `D` | `Q` `W` `E` `R` |
| `7` `8` `9` `E` | `A` `S` `D` `F` |
| `A` `0` `B` `F` | `Z` `X` `C` `V` |

## Testing

The emulator is tested with [Timendus' CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite), included in `games/tests/`:

| ROM | Coverage |
| --- | --- |
| `1-chip8-logo.ch8` | Basic execution and drawing |
| `2-ibm-logo.ch8` | Minimal instruction subset |
| `3-corax+.ch8` | Correctness of individual instructions |
| `4-flags.ch8` | Arithmetic and `VF` flag behavior |
| `5-quirks.ch8` | Platform-specific behavior |
| `6-keypad.ch8` | Keyboard input instructions |
| `7-beep.ch8` | Sound timer and audio output |

## Project structure

```
.
├── src/
│   ├── main.c
│   ├── chip8.c
│   ├── display.c
│   ├── audio.c
│   └── includes/
├── games/
│   └── tests/
├── docs/
├── Makefile
└── LICENSE
```

## References

- [Cowgod's CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
- [Timendus' CHIP-8 Test Suite](https://github.com/Timendus/chip8-test-suite)
- [SDL2 Documentation](https://wiki.libsdl.org/SDL2/FrontPage)
- RCA COSMAC VIP Instruction Manual, included in `docs/`

## License

Released under the MIT License. See [LICENSE](LICENSE).
