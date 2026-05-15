# Chip8 Emulator

## About
CHIP-8 emulator written in C++. Currently does not have sound support. This emulator passes most Chip8 test suites. 

## How to run
 ***(before compiling be sure to install all required dependencies i.e. SDL2)***

In the root directory, compile the program by running:
```
make
```
Then
```
./chip8
```
To run the program.
## Controls
CHIP-8 uses the following key mapping,
```
1 2 3 C 
4 5 6 D 
7 8 9 E 
A 0 B F 
```
These keys are mapped to the keyboard as,
```
1 2 3 4
Q W E R
A S D F
Z X C V
```
ROMs can be cycled between by pressing the left and right arrows on the keyboard.
## Adding ROMs

ROMS can be added by adding the rom path to the ***"roms"*** list found in main.cpp,
```
vector<const char *> roms = {"rom0", "rom1", ..., "romN"};
```
and compiling the program again with
```
make
```
