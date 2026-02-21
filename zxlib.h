#ifndef ZXLIB_H
#define ZXLIB_H

#include <stdint.h>

// screen functions
unsigned int printat(unsigned int x, unsigned int y, unsigned int ch);
unsigned int getChar(unsigned int x, unsigned int y);

// input functions
unsigned int inkeys(void);

// random number functions
void rand_seed_from_frames(void);
uint16_t rand_i(uint16_t i);

void init_zxlib(void);


#endif // ZXLIB_H
