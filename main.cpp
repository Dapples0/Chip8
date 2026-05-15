#include <iostream>
using namespace std;

#include "Chip8.h"
#include "Display.h"

#include <chrono>
#include <thread>
#include <vector>


int main(void) {

    Chip8 chip8;
    vector<const char *> roms = {"testroms/1-chip8-logo.ch8", "testroms/2-ibm-logo.ch8", "testroms/6-keypad.ch8", "testroms/5-quirks.ch8"};
    int romIndex = 0;
    int numRoms = roms.size() - 1;
    chip8.load(roms[romIndex]);
    // 3-corax+.ch8 4-flags.ch8 5-quirks.ch8 6-keypad.ch8 Pong (1 player) (1).ch8 Tetris [Fran Dachille, 1991].ch8, br8kout.ch8
    Display display;

    // Command Loop
    bool running = true;
    SDL_Event event;
    bool reset = false;
    bool poll = false;
    while (running) {

        // Polls any events
        while (SDL_PollEvent(&event)) {
            // Quits SDL window on close press
            if(event.type == SDL_QUIT) {
                running = false;
            }
            switch(event.type) {
                case SDL_KEYDOWN:
                    switch(event.key.keysym.sym) {
                        case SDLK_1:
                            chip8.key[0x1] = 1;
                            break;
                        case SDLK_2:
                            chip8.key[0x2] = 1;
                            break;
                        case SDLK_3:
                            chip8.key[0x3] = 1;
                            break;
                        case SDLK_4:
                            chip8.key[0xC] = 1;
                            break;
                        case SDLK_q:
                            chip8.key[0x4] = 1;
                            break;
                        case SDLK_w:
                            chip8.key[0x5] = 1;
                            break;
                        case SDLK_e:
                            chip8.key[0x6] = 1;
                            break;
                        case SDLK_r:
                            chip8.key[0xD] = 1;
                            break;
                        case SDLK_a:
                            chip8.key[0x7] = 1;
                            break;
                        case SDLK_s:
                            chip8.key[0x8] = 1;
                            break;
                        case SDLK_d:
                            chip8.key[0x9] = 1;
                            break;
                        case SDLK_f:
                            chip8.key[0xE] = 1;
                            break;
                        case SDLK_z:
                            chip8.key[0xA] = 1;
                            break;
                        case SDLK_x:
                            chip8.key[0x0] = 1;
                            break;
                        case SDLK_c:
                            chip8.key[0xB] = 1;
                            break;
                        case SDLK_v:
                            chip8.key[0xF] = 1;
                            break;
                        case SDLK_LEFT:
                            if (!poll && romIndex != 0) {
                                romIndex = max(0, --romIndex);
                                poll = true;
                            }
                            
                            break;
                        case SDLK_RIGHT:
                            if (!poll && romIndex != numRoms) {
                                romIndex = min(numRoms, ++romIndex);
                                poll = true;
                            }
                            break;
                        case SDLK_UP:
                            reset = true;
                            break;
                        }
                
                break;

                case SDL_KEYUP: 
                    uint8_t keyPress = 0xFF;
                    switch(event.key.keysym.sym) {
                        case SDLK_1:
                            chip8.key[0x1] = 0;
                            keyPress = 0x1;
                            break;
                        case SDLK_2:
                            chip8.key[0x2] = 0;
                            keyPress = 0x2;
                            break;
                        case SDLK_3:
                            chip8.key[0x3] = 0;
                            keyPress = 0x3;
                            break;
                        case SDLK_4:
                            chip8.key[0xC] = 0;
                            keyPress = 0xC;
                            break;
                        case SDLK_q:
                            chip8.key[0x4] = 0;
                            keyPress = 0x4;
                            break;
                        case SDLK_w:
                            chip8.key[0x5] = 0;
                            keyPress = 0x5;
                            break;
                        case SDLK_e:
                            chip8.key[0x6] = 0;
                            keyPress = 0x6;
                            break;
                        case SDLK_r:
                            chip8.key[0xD] = 0;
                            keyPress = 0xD;
                            break;
                        case SDLK_a:
                            chip8.key[0x7] = 0;
                            keyPress = 0x7;
                            break;
                        case SDLK_s:
                            chip8.key[0x8] = 0;
                            keyPress = 0x8;
                            break;
                        case SDLK_d:
                            chip8.key[0x9] = 0;
                            keyPress = 0x9;
                            break;
                        case SDLK_f:
                            chip8.key[0xE] = 0;
                            keyPress = 0xE;
                            break;
                        case SDLK_z:
                            chip8.key[0xA] = 0;
                            break;
                        case SDLK_x:
                            chip8.key[0x0] = 0;
                            keyPress = 0x0;
                            break;
                        case SDLK_c:
                            chip8.key[0xB] = 0;
                            keyPress = 0xB;
                            break;
                        case SDLK_v:
                            chip8.key[0xF] = 0;
                            keyPress = 0xF;
                            break;
                        case SDLK_LEFT:
                            if (poll) {
                                reset = true;
                                poll = false;
                            }
                            
                            break;
                        case SDLK_RIGHT:
                            if (poll) {
                                poll = false;
                                reset = true;
                            }
                            break;
                        }
                        chip8.handleKeyPause(keyPress);
                break;

            }
        }

        if (reset) {
            chip8.reset();
            chip8.load(roms[romIndex]);
            reset = false;
            continue;
        }

        for (int i = 0; i < 11; i++) {
            chip8.emulateCycle();
            if (chip8.getDrawFlag()) { 
                chip8.toggleWaitFlag();
                break; 
            }
        }

        chip8.updateTimers();
        
        if (chip8.getDrawFlag()) {
            display.draw(chip8.gfx);
            chip8.toggleDrawFlag();
        }


        std::this_thread::sleep_for(std::chrono::duration<double, std::milli>(1000.0 / 60.0));
    }


    return 0;

}