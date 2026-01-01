#ifndef BITMAP_FILE_HEADER_H
#define BITMAP_FILE_HEADER_H

#include <stdint.h>
#pragma pack(push, 1)

struct bitmapFileHeader{
    uint8_t fileSignature[2];
    uint32_t fileSize;
    uint32_t reserved;
    uint32_t dataOffset;
};
#pragma pack(pop)
#endif