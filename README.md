# yac8e (CHIP-8 Emulator in a Weekend)

![gameplay](sample/gameplay.gif)

It's another CHIP-8 emulator!

This project was created in a weekend, and contains all features of a typical CHIP-8 interpreter, except the sound system and a few miscellaneous instructions.
Even in that state, it's very usable, as most ROMs tested did not require the unimplemented instructions, including sound.

That is, features include:
- ROM file loading and execution
- Registers
- Opcode fetching/execution loop
- Branch instructions
- PRNG
- Key input
- Timers
- Sprites
- BCD numbers with fonts
- Graphical output (via SDL3)

## Beginning for Me

Not having to drown in intricacies, yet still be able to learn and get practical knowledge/experience in CPU design and architecture, was the ultimate reason I chose to implement this idea.

Most microcontrollers, and even modern CPUs, build on the fundamentals in less surprising ways than most developers believe.
Implementing this kind of emulator, without excessive Googling or using AI, is a solid way to test the fundamentals and even advanced designing and programming. At least in my opinion.

Of course, CPUs have come a long way, but nearly all of the developments today come from related fields, but not the ones directly associated with computing or computer architecture. These kinds of projects are great grounds for brushing up on the fundamentals before jumping further.

## Development

This project uses "C-ish" C++, and SDL3 for window and rendering management.

Writing C code is essential for such simple project, however I wanted to use C++ since it adds enhancing features and works better with Visual Studio workflow.
Due to the low-level nature of the project, the code still ended up looking more C than C++.

SDL3 is a powerful but minimal rendering library, providing enough without complicated setup or initialization steps, and therefore was a natural choice.

## Building

This project was made using Visual Studio, and therefore depends on it to build and run.
Visual Studio can only be installed on Windows platforms.

Includes and static library files must be placed inside of the **root of the project**, in the `/include` and `/lib` subdirectories respectively.
That is the `*.vcxproj` directory, not the solution one.
The only library that must be installed manually is SDL3. Any modern version should be compatible.
SDL3 also requires `SDL3.dll` to be present within the output directory.

## Running

Put the ROM you wish to load in the relative directory (to the executable), and change the code to reflect the filename.

If done correctly, the emulator should automatically start executing instructions.

## References

No "tutorials" or "guides" were used in implementing the project.
Most of the effort was put into reading the documentation, debugging, and prerequisite knowledge, of course.

- http://devernay.free.fr/hacks/chip8/C8TECH10.HTM - Documentation
- https://en.wikipedia.org/wiki/CHIP-8 - Wikipedia reference
- https://github.com/kripod/chip8-roms - ROMs to play-test with
