
#include <zx81.h>
#include <stdint.h>
#include <conio.h>    // kbhit(), getch(), cprintf()
#include <ctype.h>    // tolower()

#include "zxlib.h"
#include "zxlibASM.h"
#include "mazogs_data.h"

void drawSprite(unsigned char x, unsigned char y, const uint8_t* sprite) {
    for (unsigned char j = 0; j < 5; j++) {
        for (unsigned char i = 0; i < 6; i++) {
            printatASM(x + i, y + j, sprite[j * 6 + i]);
        }
    }
}

int main(void)
{
    init_zxlib();

    fillScreenASM(8);

    drawSprite(1, 3, block);
    drawSprite(7, 3, treasure1);
    drawSprite(13, 3, block);
    drawSprite(19, 3, block);
    drawSprite(25, 3, block);

    drawSprite(1, 8, thisWay);
    drawSprite(7, 8, thisWay);
    drawSprite(13, 8, corridor);
    drawSprite(19, 8, mazog1);
    drawSprite(25, 8, block);

    drawSprite(1, 13, block);
    drawSprite(7, 13, thisWay);
    drawSprite(13, 13, prisoner1);
    drawSprite(19, 13, corridor);
    drawSprite(25, 13, block);

    drawSprite(1, 18, mazog2);
    drawSprite(7, 18, thisWay);
    drawSprite(13, 18, block);
    drawSprite(19, 18, sword);
    drawSprite(25, 18, block);

    /*
    for (int y = 0; y < 24; y++) {
       printat(0, y, 8);
       printat(31, y, 8);
    }

    
    for (unsigned int x1 = 0; x1 < 32; x1++) {
       printat(x1, 0, 8);
       printat(x1, 1, 8);
       printat(x1, 2, 8);
       printat(x1, 23, 8);
    }*/

    int toggle = 0;
    while(1==1) {
        toggle = !toggle;
        if (toggle) {
           drawSprite(1, 18, mazog1);
           drawSprite(19, 8, mazog2);
           drawSprite(7, 3, treasure1);
           drawSprite(13, 13, prisoner1);
        } else {
            drawSprite(1, 18, mazog2);
            drawSprite(19, 8, mazog1);
            drawSprite(7, 3, treasure2);
            drawSprite(13, 13, prisoner2);
        }
        for (unsigned int i = 0; i < 1000; i++) {
            // delay
        }
        
    }
}