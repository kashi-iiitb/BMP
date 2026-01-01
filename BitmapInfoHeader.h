#ifndef BITMAP_INFO_HEADER_H
#define BITMAP_INFO_HEADER_H

#include <stdint.h>

#pragma pack(push, 1)
struct bitmapInfoHeader{
    uint32_t sizeInfoHeader;
    uint32_t widthInPixels;
    uint32_t heightInPixels;
    uint16_t planes;
    uint16_t bpp;
    uint32_t compression;
    uint32_t imgSize;
    uint32_t xPixelsPerMeter;
    uint32_t yPixelsPerMeter;
    uint32_t colorsUsed;
    uint32_t impColors;
};
#pragma pack(push)

#endif