#include <zx81.h>
#include <stdint.h>
#include <conio.h>    // kbhit(), getch(), cprintf()
#include <ctype.h>    // tolower()


#include "zxlib.h"

// main

void main(void)
{
    init_zxlib();
    rand_seed_from_frames();

    int stop = 0; // can use to exit loop if needed
    int c = 0;

    while (stop == 0) { 
        uint16_t x = rand_i(32);
        uint16_t y = rand_i(24);

        if ((x >= 32) || (y >= 24)) { // check position on screen
            continue;
        }

        int  ch = inkeys();
        if (ch < 0 || ch > 127) {
            ch = rand_i(8)+29+128;
        }
        
        int current = getChar(x, y);
        if (current == 118) { // check for newline marker 
            // skip this position
            // stop = 1;
        }
        else {

            if (current >= 128) {
                ch = ch - 128; // flip back to normal char
            }

            if (ch != 0) {
                printat(x, y, ch);
            }
        }

        c++;
        //if (c>300) {
        //    stop = 1;
        //}
    }

    while(1) {};
}

