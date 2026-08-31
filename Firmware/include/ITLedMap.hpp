#pragma once

#include "FastLED.h"

#ifndef LETTER_WIDTH
#define LETTER_WIDTH 20
#endif

#ifndef LETTER_HEIGHT
#define LETTER_HEIGHT 25
#endif

#ifdef THIN_LETTERS
/**
 * The LED strip is arranged to form IT letters. Here is the LED strip layout
 *
 * ExxxxxxxxxxF       IxxxxxxxxxxJ
 *      D                  H
 *      x                  x
 *      x                  x
 *      C                  G
 * BxxxxxxxxxxA
 *
 * Where B-A == F-E == J-I  (called LETTER_WIDTH)
 * and D-C == H-G           (called LETTER_HEIGHT)
 */

//2D screen dimension
#define SCREEN_WIDTH 2*LETTER_WIDTH
#define SCREEN_HEIGHT (LETTER_HEIGHT + 2)

#define NB_STRIP_LEDS ((3*LETTER_WIDTH) + (2*LETTER_HEIGHT))


#else

/**
 * The LED strip is arranged to form IT letters.
 * The LED strip is doubled
 *
 * KxxxxxxxxxxxL       SxxxxxxxxxxxT
 * IxxxxxxxxxxxJ       QxxxxxxxxxxxR
 *      F H                 N P
 *      x x                 x x
 *      x x                 x x
 *      E G                 x x
 * CxxxxxxxxxxD             x x
 * AxxxxxxxxxxB             M O
 *
 * Where B-A == D-C == J-I == L-k == R-Q == T-S  (called LETTER_WIDTH, a odd number)
 * and F-E == H-G == N-M = P-O  (called LETTER_HEIGHT)
 */

//2D screen dimension
#define SCREEN_WIDTH 2*LETTER_WIDTH
#define SCREEN_HEIGHT (LETTER_HEIGHT + 4)

#define NB_STRIP_LEDS ((6*LETTER_WIDTH) + (4*LETTER_HEIGHT))


#endif


#define NO_LED NB_STRIP_LEDS

class IT{
public:
    IT() = delete;
    ~IT() = delete;
    static fl::u16 itUserMapFunc(fl::u16 x, fl::u16 y, fl::u16 width, fl::u16 height);
    static void toXY(fl::u16 index, fl::u16& x, fl::u16& y);
};
