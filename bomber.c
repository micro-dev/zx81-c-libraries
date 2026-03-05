
#include <zx81.h>
#include <stdint.h>
#include <conio.h>    // kbhit(), getch(), cprintf()
#include <ctype.h>    // tolower()

#include "zxlib.h"
#include "zxlibASM.h"
#include "bomber_data.h"

unsigned int bomber[] = {3, 10, 151, 146, 3, 10, 151, 150};
unsigned int boom[] = {39, 52, 52, 50};

unsigned int bomberState = 0;
unsigned int bomberX = 29;
unsigned int bomberY = 1;

// Forward declarations
void zx81_refresh(void);

void displaySpash(const uint8_t* data, size_t size)
{
    // Clear screen
    clrscr();

    // Display the splash data
    unsigned int x = 0;
    unsigned int y = 0;
    for (size_t i = 0; i < size; i++) {
        unsigned int ch = data[i];
        unsigned int error = printat(x, y, ch);
        if (error != 0) {
            // Handle error (optional)
            cprintf("Error %d at (%d,%d)\n", error, x, y);
            break;
        }

        x++;
        if (x >= 32) {
            x = 0;
            y++;
        }

        if (y >= 14) { // dont need all rows
            break; // Stop if we exceed screen height
        }
    }
}

void delayLoop(unsigned int x) {
    // this is a very rough delay loop and won't perfrorm consistently across different hardware
    for(unsigned int i = 0; i < x * 10; i++) {
        // Busy wait
        unsigned int q=0;
    }
}

void flashSplash() {
    for (unsigned int i = 0; i < 15; i++) {
        //invert_areaASM(7-1, 15-1, 6-1, 27-1);
        flipBlockASM(20, 9, 6, 6);
        for (unsigned int j = 0; j < 300; j++) {
            // delay
        }
        //zx81_refresh();
    }
}

void fillScreen(unsigned char ch) {
    for (unsigned char y = 0; y < 24; y++) {
        for (unsigned char x = 0; x < 32; x++) {
            printat(x, y, ch);
        }
    }
}

void addStars() {
    for (unsigned int x = 1; x <= 10 + rand_i(20); x++) {
        printat(rand_i(32), rand_i(20)+1, 155);
        //zx81_refresh();
    }
}

void drawCity() {
    unsigned int chSet[] = {8, 136, 6, 14, 137, 138, 10, 9};
    for (unsigned int x=0; x<=32;x++) 
    {
        unsigned int ch = chSet[rand_i(sizeof(chSet)/sizeof(chSet[0]))];
        unsigned int hgt = rand_i(9) +5;
        for (unsigned int y=23; y>=24 - hgt; y--) {
            printat(x, y, ch);
        }
        //zx81_refresh();
    }
}

void drawBomber() {

    for (unsigned int i = 0; i < 4; i++) {
        unsigned int bx = bomberX + i;
        printat(bx, bomberY, 128); // clear previous
    }

    bomberX--;
    for (unsigned int i = 0; i < 4; i++) {
        unsigned int bx = bomberX + i;
        printat(bx, bomberY, bomber[i + 4 * bomberState]);
    }
    if (bomberX==0) {
        for (unsigned int i = 0; i < 4; i++) {
            unsigned int bx = bomberX + i;
            printat(bx, bomberY, 128); // clear previous
        }
        bomberX = 29;
    }
    bomberState = (bomberState + 1) % 2;
}

void displayBoom() {
    for (unsigned int ix=0; ix<15; ix++) {
        unsigned int bx = rand_i(24)+2;
        unsigned int by = rand_i(15)+1;
        if (bx < 28 && by < 20) {
            for (unsigned int j=0; j<4; j++) {
                printat(bx+j, by, boom[j]);
            }
        }
        //zx81_refresh();

        delayLoop(5);
    }
}

void zx81_refresh(void) {
    // Next not updating screen correctly, eighty one ok
    // TODO some method to add to allow Next to catch up
}

// main

int main(void)
{
    init_zxlib();
    rand_seed_from_frames();

    while(1==1) {;

        bomberX = 29;

        displaySpash(bomber_data, BOMBER_DATA_SIZE);
        //zx81_refresh();

        flashSplash();
        while (!kbhit()) { }

        fillScreen(128);
        addStars();
        drawCity();

        while(kbhit()) { getch(); } // clear input buffer

        unsigned int flying = 1;
        while(flying==1) {
            // game loop
            drawBomber();
            if (kbhit()) {
                flying = 0;
            }
            delayLoop(15);
            //zx81_refresh();
        }
        displayBoom(); 

        while(kbhit()) { getch(); } // clear input buffer
        delayLoop(150);
    }
}

