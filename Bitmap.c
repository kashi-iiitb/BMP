/*****************************************************************************************

AUTHOR: KASHINATH CHILLAL 
DATE: 11TH NOV 2025 
AIM: To create a Program that can write ".bmp" file from scratch
DESCRIPTION:

COMPILE:    gcc -o Bitmap Bitmap.c 
EXECUTE:    ./Bitmap <width> <height>
            e.g. ./Bitmap 640 480

'width' and 'height' in pixels are passed as command line arguments
OUTPUT: "image1.bmp" file generated
*******************************************************************************************/
#include <stdlib.h>
#include <stdio.h>
#include <malloc.h>
#include "Bitmap.h"

uint16_t gWidth = 0;
uint16_t gHeight = 0;

int setPixel(struct pixel *imgStartPtr, uint16_t row, uint16_t col,
                uint8_t red, uint8_t green, uint8_t blue) {
    if(row > gHeight || col > gWidth){
        printf("Error: Invalid pixel location on the image!!");
        return -1;
    }
    imgStartPtr[row*gWidth + col].red = red;
    imgStartPtr[row*gWidth + col].green = green;
    imgStartPtr[row*gWidth + col].blue = blue;
    return 0;
}

int main(int argc, char* argv[]){
    int width=0;
    int height=0;
    if(argc != 3){
        printf("Incorrect number of arguments!!\n");
        printf("programName <width> <height>\n");
        return -1;
    }
    width = atoi(argv[1]); 
    height = atoi(argv[2]);
    uint8_t padding = (4 - (width*sizeof(struct pixel)) % 4) % 4;
    int row_size = (width*sizeof(struct pixel)) + padding;
    uint32_t image_size = row_size * height;
    

    //keeping a copy of width and height as global variables
    //this is used in setPixel() function
    gWidth = width;
    gHeight = height;
    //Initialize bitmapFileHeader
    struct bitmapFileHeader img1FH;
    img1FH.fileSignature[0]='B';
    img1FH.fileSignature[1]='M';
    img1FH.fileSize= image_size + sizeof(struct bitmapFileHeader) + sizeof(struct bitmapInfoHeader);
    img1FH.reserved=0;
    img1FH.dataOffset=sizeof(struct bitmapFileHeader) + sizeof(struct bitmapInfoHeader);

    //Initialize bitmapInfoHeader
    struct bitmapInfoHeader img1IH;
    img1IH.sizeInfoHeader = sizeof(struct bitmapInfoHeader);
    img1IH.widthInPixels = width;
    img1IH.heightInPixels = height;
    img1IH.planes = 1;
    img1IH.bpp = 24;
    img1IH.compression = 0;
    img1IH.imgSize = image_size;
    img1IH.xPixelsPerMeter = 0;
    img1IH.yPixelsPerMeter = 0;
    img1IH.colorsUsed = 0;
    img1IH.impColors = 0;

    struct bitmapFile img1;
    img1.bFH = img1FH;
    img1.bIH = img1IH;
    //img1.ptrData = (uint8_t *)calloc(row_size*height, sizeof(uint8_t));

    FILE *filePtr;
    filePtr = fopen("image1.bmp","wb");
    if(!filePtr){
        printf("Error opening the file for writing!!\n");
        return -1;
    }

    fwrite(&img1FH,sizeof(struct bitmapFileHeader), 1, filePtr);
    fwrite(&img1IH,sizeof(struct bitmapInfoHeader), 1, filePtr);

    struct pixel *rowPixelData = (struct pixel *) malloc(width*height*sizeof(struct pixel));

    for(int j=0; j<height; j++){
        for(int i=0; i<width; i++){
            rowPixelData[j*width+i].blue = 0;
            rowPixelData[j*width+i].green = 255;
            rowPixelData[j*width+i].red = 255;
        }
        //fwrite(rowPixelData, sizeof(struct pixel), width, filePtr);
    }
    /*setPixel(rowPixelData, 50, 50, 255, 255, 255);
    setPixel(rowPixelData, 50, 150, 255, 255, 255);
    setPixel(rowPixelData, 150, 50, 255, 255, 255);
    setPixel(rowPixelData, 150, 150, 255, 255, 255);*/
    //setPixel(rowPixelData, height/2, (width)/2, 255, 255, 255);
    fwrite(rowPixelData, sizeof(struct pixel), width*height, filePtr);
    fclose(filePtr);

    /*double xFractal=0;
    double yFractal=0;
    for(int i=0; i<width; i++){
            xFractal = (i-(double)width/2.0)*(2.0/width);
            printf("%f \n", xFractal);
    }
    for(int j=0; j<height; j++){
        yFractal = (j-(double)height/2.0)*(2.0/height);
        printf("%f \n", yFractal);
    }*/

    
}