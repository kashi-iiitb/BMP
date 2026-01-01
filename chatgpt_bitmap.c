/*#include <stdio.h>
#include <stdlib.h>
#include <stdint.h> // For fixed-width integers

// Define BMP structures (packed to avoid padding issues)
#pragma pack(push, 1) // Push current packing alignment, then set to 1 byte

// BMP File Header
typedef struct {
    uint16_t bfType;        // "BM"
    uint32_t bfSize;        // File size in bytes
    uint16_t bfReserved1;   // Reserved
    uint16_t bfReserved2;   // Reserved
    uint32_t bfOffBits;     // Offset to pixel data
} BMPFILEHEADER;

// BMP Info Header
typedef struct {
    uint32_t biSize;            // Size of this header (40 bytes)
    int32_t  biWidth;           // Image width in pixels
    int32_t  biHeight;          // Image height in pixels
    uint16_t biPlanes;          // Number of color planes (must be 1)
    uint16_t biBitCount;        // Bits per pixel (e.g., 24 for 24-bit color)
    uint32_t biCompression;     // Compression type (0 for uncompressed)
    uint32_t biSizeImage;       // Size of raw pixel data
    int32_t  biXPelsPerMeter;   // Horizontal resolution
    int32_t  biYPelsPerMeter;   // Vertical resolution
    uint32_t biClrUsed;         // Number of colors in palette (0 for 24-bit)
    uint32_t biClrImportant;    // Number of important colors (0 for all)
} BMPINFOHEADER;

#pragma pack(pop) // Restore previous packing alignment

// Pixel structure (Blue, Green, Red)
typedef struct {
    uint8_t b;
    uint8_t g;
    uint8_t r;
} PIXEL;

int main() {
    const int width = 200;
    const int height = 150;
    const char* filename = "output.bmp";

    // Calculate padding for each row (BMP rows must be a multiple of 4 bytes)
    int padding = (4 - (width * sizeof(PIXEL)) % 4) % 4;
    int row_size = (width * sizeof(PIXEL)) + padding;
    uint32_t image_size = row_size * height;
    uint32_t file_size = sizeof(BMPFILEHEADER) + sizeof(BMPINFOHEADER) + image_size;

    // Initialize BMP File Header
    BMPFILEHEADER fileHeader = {
        .bfType = 0x4D42, // "BM" in little-endian
        .bfSize = file_size,
        .bfReserved1 = 0,
        .bfReserved2 = 0,
        .bfOffBits = sizeof(BMPFILEHEADER) + sizeof(BMPINFOHEADER)
    };

    // Initialize BMP Info Header
    BMPINFOHEADER infoHeader = {
        .biSize = sizeof(BMPINFOHEADER),
        .biWidth = width,
        .biHeight = height,
        .biPlanes = 1,
        .biBitCount = 24, // 24 bits per pixel
        .biCompression = 0, // No compression
        .biSizeImage = image_size,
        .biXPelsPerMeter = 0,
        .biYPelsPerMeter = 0,
        .biClrUsed = 0,
        .biClrImportant = 0
    };

    // Open file for writing in binary mode
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Write headers
    fwrite(&fileHeader, sizeof(BMPFILEHEADER), 1, fp);
    fwrite(&infoHeader, sizeof(BMPINFOHEADER), 1, fp);

    // Allocate memory for a row of pixels
    PIXEL* row_pixels = (PIXEL*)malloc(width * sizeof(PIXEL));
    if (row_pixels == NULL) {
        perror("Error allocating memory for pixels");
        fclose(fp);
        return 1;
    }

    // Write pixel data (bottom-up in BMP format)
    for (int y = height - 1; y >= 0; y--) { // Iterate from bottom to top row
        for (int x = 0; x < width; x++) {
            // Example: Create a gradient from blue to red
            row_pixels[x].b = (uint8_t)(255 - (255 * x / width));
            row_pixels[x].g = 0;
            row_pixels[x].r = (uint8_t)(255 * x / width);
        }
        fwrite(row_pixels, sizeof(PIXEL), width, fp);

        // Write padding bytes if necessary
        for (int i = 0; i < padding; i++) {
            uint8_t pad_byte = 0;
            fwrite(&pad_byte, sizeof(uint8_t), 1, fp);
        }
    }

    // Clean up
    free(row_pixels);
    fclose(fp);

    printf("BMP file '%s' created successfully.\n", filename);

    return 0;
}*/