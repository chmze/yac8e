# yac8e (CHIP-8 Emulator in a Weekend)

![gameplay](sample/gameplay.gif)

Another CHIP-8 emulator—built over a weekend.

This is a full implementation of a CHIP-8 emulator capable of loading and executing real applications and games through ROM files.
Created over a weekend, it features a fetch-execute loop and a graphical output handled via SDL3.

Tested on multiple ROMs, the emulator was able to execute all instructions correctly. However, a small subset of instructions has not been implemented, which includes sound. It is not essential to most games and can usually be ignored.

## Features

- [x] ROM file loading and execution
- [x] Registers
- [x] Opcode fetching/execution
- [x] Branch instructions
- [x] PRNG
- [x] Key input
- [x] Timers
- [x] Sprites
- [x] BCD numbers with fonts
- [x] Graphical output (via SDL3)

## Motivation and Learning

Avoiding the deep sea of intricacies while still learning and getting practical knowledge/experience in CPU design/architecture was the ultimate reason I chose to implement this idea.

Most microcontrollers, and even modern CPUs, build on the fundamentals in less surprising ways than it initially seems.
My goal was to implement this project by relying on technical documentation and preexisting skill to master the fundamentals.

Of course, CPUs have come a long way, but nearly all of the developments today come from related fields, not the ones directly associated with computing or computer architecture. These kinds of projects are great grounds for brushing up on the core knowledge before jumping further.

## Design

This project uses "C-ish" C++, and SDL3 for window and rendering management.

Writing C code is essential for such a project, however I decided to use C++ for reduced boilerplate and better integration with the Visual Studio workflow.
Even with the benefits of C++, the project's low-level nature makes the code look more C than C++.

SDL3 is a powerful but minimal rendering library, providing just enough without complicated setup or initialization steps, and therefore was a natural choice.

## Building

This project is developed with Visual Studio and therefore depends on it to compile and run.
Visual Studio is only available on Windows platforms.

Include and static library files must be placed in the **root of the project**, inside the `/include` and `/lib` subdirectories, respectively.
(That refers to the `*.vcxproj` directory, not the solution one.)

The only library that must be installed manually is SDL3. Any modern version should be compatible.
SDL3 also requires `SDL3.dll` to be present within the output directory.

## Running

A ROM file must be loaded for the emulator to start execution. By default, it looks for the file `rom.ch8` in the directory of the executable.
Optional command line argument `-f` can be provided to specify a custom path.

Example: `yac8e -f tetris.ch8`.

If the emulator is able to locate the file, it will try to read and execute it.

## Feedback

If you found a bug or want to suggest an improvement, please open an issue.
Contributions are not accepted as this is mostly a learning project.

## References

No tutorials or guides were used in implementing the project.
Most of the effort was put into reading the documentation, debugging, and applying preexisting knowledge.

- http://devernay.free.fr/hacks/chip8/C8TECH10.HTM - Documentation
- https://en.wikipedia.org/wiki/CHIP-8 - Wikipedia reference
- https://github.com/kripod/chip8-roms - ROMs to play-test with
