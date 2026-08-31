#include "ITLedMap.hpp"

fl::u16 IT::itUserMapFunc(fl::u16 x, fl::u16 y, fl::u16 width, fl::u16 height)
{
    fl::u16 ret = NO_LED;
#ifdef THIN_LETTERS
//thin  letters
    if (y == 0) {
        if (x < LETTER_WIDTH) {
            // Bottom of the I
            ret = LETTER_WIDTH - 1 - x;
        }
    } else if (y == LETTER_HEIGHT + 1) {
        // Top row
        if (x < LETTER_WIDTH) {
            ret = LETTER_WIDTH + LETTER_HEIGHT + x;
        } else if (x < LETTER_WIDTH * 2) {
            ret =  LETTER_HEIGHT * 2 + LETTER_WIDTH + x;
        }
    } else if (x == LETTER_WIDTH / 2) {
        if (y <= LETTER_HEIGHT) {
            ret =  LETTER_WIDTH + y - 1;
        }
    } else if (x == LETTER_WIDTH + LETTER_WIDTH / 2) {
        if (y <= LETTER_HEIGHT) {
            ret =  LETTER_WIDTH * 2 + LETTER_HEIGHT + y - 1;
        }
    }
#else
    int ret = NO_LED;
    if((y == 0) && (x < LETTER_WIDTH)) {
        // Bottom of the I
        ret = x;
    }else if ((y==1) && (x < LETTER_WIDTH)) {
        // Bottom of the I
        ret = x + LETTER_WIDTH;
    } else if (y == LETTER_HEIGHT + 2){
        // Top second row
        if (x < LETTER_WIDTH) {
            ret = LETTER_WIDTH * 2 + LETTER_HEIGHT * 2 + x;
        } else if (x < LETTER_WIDTH * 2) {
            ret =  LETTER_HEIGHT * 4 + LETTER_WIDTH * 3 + x + 4 /*Add T bottom*/;
        }
    } else if (y == LETTER_HEIGHT + 3){
        // Top first row
        if (x < LETTER_WIDTH) {
            ret = LETTER_WIDTH * 3 + LETTER_HEIGHT * 2 + x;
        } else if (x < LETTER_WIDTH * 2) {
            ret =  LETTER_HEIGHT * 4 + LETTER_WIDTH * 4 + x + 4;
        }
    } else if (x == (LETTER_WIDTH / 2 - 1)) {
        //I first vertical bar
        ret =  LETTER_WIDTH*2 + y - 2;
    } else if (x == (LETTER_WIDTH / 2 + 1)) {
        //I first second vertical bar
        ret =  LETTER_WIDTH*2 + y - 2 + LETTER_HEIGHT;
    }else if(x == (LETTER_WIDTH +  LETTER_WIDTH / 2 - 1)) {
        //T first vertical bar
        ret = 4*LETTER_WIDTH + 2 * LETTER_HEIGHT + y;
    }else if(x == (LETTER_WIDTH +  LETTER_WIDTH / 2 + 1)) {
        //T second vertical bar
        ret = 4*LETTER_WIDTH + 3 * LETTER_HEIGHT + y + 2;
    }
    return ret;

#endif
    if(ret > NO_LED){
        ret = NO_LED;
    }
    return ret;
}

void IT::toXY(fl::u16 index, fl::u16& x, fl::u16& y)
{
#ifdef THIN_LETTERS
//thin  letters
    if(index < LETTER_WIDTH){
        y = 0;
        x = index;
    }else if(index < (LETTER_WIDTH + LETTER_HEIGHT)){
        x = LETTER_WIDTH / 2;
        y = index - LETTER_WIDTH + 1;
    }else if(index < (LETTER_WIDTH *2 + LETTER_HEIGHT)){
        y = LETTER_HEIGHT + 1;
        x = index - LETTER_WIDTH - LETTER_HEIGHT;
    }else if(index < (LETTER_WIDTH *2 + LETTER_HEIGHT*2)){
        y = index - (LETTER_WIDTH *2 + LETTER_HEIGHT) + 1;
        x = LETTER_WIDTH + LETTER_WIDTH / 2;
    }else{
        y = LETTER_HEIGHT + 1;
        x = index - 2*LETTER_HEIGHT - LETTER_WIDTH;
    }
#else
    if(index < LETTER_WIDTH) {
        //I bottom row 1
        y = 0;
        x = index;
    }else if(index < (LETTER_WIDTH * 2)) {
        //I bottom row 2
        y = 1;
        x = index - LETTER_WIDTH;
    }else if(index < (LETTER_WIDTH * 2 + LETTER_HEIGHT)) {
        //I vertical bar 1
        y = index - LETTER_WIDTH * 2 + 2;
        x = LETTER_WIDTH / 2 - 1;
    }else if(index < (LETTER_WIDTH * 2 + LETTER_HEIGHT * 2)) {
        //I vertical bar 1
        y = index - LETTER_WIDTH * 2 - LETTER_HEIGHT + 2;
        x = LETTER_WIDTH / 2 + 1;
    }else if(index < (LETTER_WIDTH * 3 + LETTER_HEIGHT * 2)) {
        //I top bar 2
        y = LETTER_HEIGHT + 2;
        x = index - LETTER_WIDTH * 2 - LETTER_HEIGHT * 2;
    }else if(index < (LETTER_WIDTH * 4 + LETTER_HEIGHT * 2)) {
        //I top bar 1
        y = LETTER_HEIGHT + 3;
        x = index - LETTER_WIDTH * 3 - LETTER_HEIGHT * 2;
    }else if(index < (LETTER_WIDTH * 4 + LETTER_HEIGHT * 3 + 2)) {
        //T vertical bar 1
        y = index - LETTER_WIDTH * 4 - LETTER_HEIGHT * 2;
        x = LETTER_WIDTH + LETTER_WIDTH/2 - 1;
    }else if(index < (LETTER_WIDTH * 4 + LETTER_HEIGHT * 4 + 4)) {
        //T vertical bar 2
        y = index - LETTER_WIDTH * 4 - LETTER_HEIGHT * 3 - 2;
        x = LETTER_WIDTH + LETTER_WIDTH/2 + 1;
    }else if(index < (LETTER_WIDTH * 5 + LETTER_HEIGHT * 4 + 4)) {
        //T horizontal bar 1
        y = LETTER_HEIGHT + 2;
        x = index - LETTER_HEIGHT * 4 - LETTER_WIDTH * 3 - 4;
    }else if(index < (LETTER_WIDTH * 6 + LETTER_HEIGHT * 4 + 4)) {
        //T horizontal bar 2
        y = LETTER_HEIGHT + 3;
        x = index - LETTER_HEIGHT * 4 - LETTER_WIDTH * 4 - 4;
    }

#endif
}