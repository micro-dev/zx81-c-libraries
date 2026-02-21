#include <ctype.h>      // tolower()
#include <conio.h>      // kbhit(), getch()
#include "zxlib.h"

// screen

// Add screen buffer didn't speed things up
unsigned char *dfbase = 0;
unsigned int lastYbase = 0;
unsigned int lastY = 255;

void init_zxlib() {
    dfbase = *(unsigned char**)0x400C+1;
}

void checkYbase(unsigned int y) {
    if (y != lastY) {
        lastYbase = dfbase + ((y << 5) + y);
        lastY = y;
    }
}

void invert_area(unsigned char top, unsigned char bottom, unsigned char left, unsigned char right) {
    for (unsigned char y = top; y <= bottom; y++) {
        for (unsigned char x = left; x <= right; x++) {
            unsigned int ch = getChar(x, y);
            if (ch >= 0) {
                printat(x, y, (ch + 128) % 256);
            }
        }
    }
}

unsigned int printat(unsigned int x, unsigned int y, unsigned int ch) // returns 0 on success, non-zero on error
{
    // Bounds checking
    if (x > 31) return 1;
    if (y > 23) return 2;
    if (ch == 118) return 3;   // avoid newline + terminator
    
    // add check to only print printable characters?

    checkYbase(y);
    unsigned char *df = lastYbase + x;   // y*33 using bit shift: (y*32)+y

    if (*df == 118) return 4;   // do not overwrite newline marker
    
    // checking different char didn't speed things up
    *df = ch;

    return 0;
}

unsigned int getChar(unsigned int x, unsigned int y)
{
    // Bounds checking
    if (x > 31) return -1;   // invalid column
    if (y > 23) return -1;   // invalid row

    // Read DFILE pointer from ZX81 system variables
    // Compute address inside the display file
    checkYbase(y);
    unsigned char *df = lastYbase + x;   // y*33 using bit shift: (y*32)+y

    // Return the raw ZX81 character byte
    return *df;
}


// inkeys

unsigned int inkeys(void)
{
    // doesn't seem to slow much on ZX81
    if (kbhit()) {
        unsigned int ch = tolower(getch());
        if (ch >= 'a' && ch <= 'z') { // could include other keys such as digits, punctuation, etc. with appropriate mapping
            ch = ch - 'a' + 38;
            return ch;
        }
    }
    return -1;
}


// rand

static uint16_t rng;
#define ZX81_FRAMES (*(uint16_t*)0x400E) // system variable for frame count

void rand_seed_from_frames()
{
    rng = ZX81_FRAMES | 1;   // avoid zero
}

uint16_t rand_i(uint16_t i)
{
    if (!i) return 0;

    rng ^= rng << 7;
    rng ^= rng >> 9;
    rng ^= rng << 8;

    return ((uint32_t)rng * i) >> 16;
}




