#ifndef BITMAP_H
#define BITMAP_H

#include <stdint.h>
#include "BitmapFileHeader.h"
#include "BitmapInfoHeader.h"

struct bitmapFile{
    struct bitmapFileHeader bFH;
    struct bitmapInfoHeader bIH;
    uint8_t *ptrData;
};

struct pixel{
    uint8_t blue;
    uint8_t green;
    uint8_t red;
};

#endif