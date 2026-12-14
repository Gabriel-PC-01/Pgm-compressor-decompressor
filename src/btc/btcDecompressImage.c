#include "../../include/btc.h"
#include <stddef.h>


void btcDecompressImage(bitmap *sourceMap, pgmImage *image){

    image->width = sourceMap->width;
    image->height = sourceMap->height;
    image->maxGrayValue = sourceMap->maxGrayValue;

    int blocksPerRow = (image->width + blockSize - 1) / blockSize;
    int blocksPerColumn = (image->height + blockSize - 1) / blockSize;
    int totalBlocks = blocksPerRow * blocksPerColumn;
    int pixelsPerBlock = blockSize * blockSize;
    size_t bitPosition = 0;

    for(int blockIndex = 0; blockIndex < totalBlocks; blockIndex++){

        int blockStartRow = (blockIndex / blocksPerRow) * blockSize;
        int blockStartColumn = (blockIndex % blocksPerRow) * blockSize;
        unsigned char highValue = 0;
        unsigned char lowValue = 0;

        for(int bitIndex = 0; bitIndex < 8; bitIndex++, bitPosition++){
            highValue = (highValue << 1) | ((sourceMap->bytes[bitPosition / 8] >> (7 - bitPosition % 8)) & 1);
        }

        for(int bitIndex = 0; bitIndex < 8; bitIndex++, bitPosition++){
            lowValue = (lowValue << 1) | ((sourceMap->bytes[bitPosition / 8] >> (7 - bitPosition % 8)) & 1);
        }

        for(int pixelIndex = 0; pixelIndex < pixelsPerBlock; pixelIndex++, bitPosition++){

            int pixelBit = (sourceMap->bytes[bitPosition / 8] >> (7 - bitPosition % 8)) & 1;
            int imageRow = blockStartRow + pixelIndex / blockSize;
            int imageColumn = blockStartColumn + pixelIndex % blockSize;

            if(imageRow < image->height && imageColumn < image->width){
                image->pixelData[imageRow * image->width + imageColumn] = pixelBit ? highValue : lowValue;
            }
        }
    }
}
