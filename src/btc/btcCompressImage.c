#include "../../include/btc.h"
#include <stdio.h>
#include <stdlib.h>


void btcCompressImage(const pgmImage *image, bitmap *bitmap){

    bitmap->width = image->width;
    bitmap->height = image->height;
    bitmap->processAdress = btcAdress;
    bitmap->maxGrayValue = image->maxGrayValue;
    bitmap->bytes = NULL;
    bitmap->bytesSize = 0;

    int blocksPerRow = (image->width + blockSize - 1) / blockSize;
    int blocksPerColumn = (image->height + blockSize - 1) / blockSize;
    int totalBlocks = blocksPerRow * blocksPerColumn;
    int pixelsPerBlock = blockSize * blockSize;
    int bitsPerBlock = 16 + pixelsPerBlock;
    size_t totalBits = (size_t)totalBlocks * bitsPerBlock;
    size_t totalBytes = (totalBits + 7) / 8;

    BtcBlock *blocks = malloc(totalBlocks * sizeof(BtcBlock));
    unsigned char *blockPixels = malloc((size_t)totalBlocks * pixelsPerBlock);
    unsigned char *compressedData = calloc(totalBytes, 1);

    if(blocks == NULL || blockPixels == NULL || compressedData == NULL){
        free(blocks);
        free(blockPixels);
        free(compressedData);
        return;
    }

    for(int blockIndex = 0; blockIndex < totalBlocks; blockIndex++){
        blocks[blockIndex].block = blockPixels + (size_t)blockIndex * pixelsPerBlock;
    }

    btcCreateBlocks(image, blocks);

    size_t bitPosition = 0;

    for(int blockIndex = 0; blockIndex < totalBlocks; blockIndex++){

        BtcBlock *currentBlock = &blocks[blockIndex];
        int pixelSum = 0;
        int highSum = 0;
        int highCount = 0;

        for(int pixelIndex = 0; pixelIndex < pixelsPerBlock; pixelIndex++){
            pixelSum += currentBlock->block[pixelIndex];
        }

        for(int pixelIndex = 0; pixelIndex < pixelsPerBlock; pixelIndex++){
            if(currentBlock->block[pixelIndex] * pixelsPerBlock >= pixelSum){
                highSum += currentBlock->block[pixelIndex];
                highCount++;
            }
        }

        int lowCount = pixelsPerBlock - highCount;

        currentBlock->average = pixelSum / pixelsPerBlock;
        currentBlock->highValue = highSum / highCount;
        currentBlock->lowValue = lowCount > 0 ? (pixelSum - highSum) / lowCount : currentBlock->highValue;

        for(int bitIndex = 0; bitIndex < bitsPerBlock; bitIndex++){

            int bitValue;

            if(bitIndex < 8){
                bitValue = (currentBlock->highValue >> (7 - bitIndex)) & 1;
            } else if(bitIndex < 16){
                bitValue = (currentBlock->lowValue >> (15 - bitIndex)) & 1;
            } else {
                bitValue = currentBlock->block[bitIndex - 16] * pixelsPerBlock >= pixelSum;
            }

            compressedData[bitPosition / 8] |= bitValue << (7 - bitPosition % 8);
            bitPosition++;
        }
    }

    bitmap->bytes = compressedData;
    bitmap->bytesSize = totalBytes;

#ifdef TEST
    for(size_t bitIndex = 0; bitIndex < totalBits; bitIndex++){

        printf("%d", (bitmap->bytes[bitIndex / 8] >> (7 - bitIndex % 8)) & 1);

        size_t positionInBlock = (bitIndex + 1) % bitsPerBlock;

        if(positionInBlock == 0){
            printf("\n");
        } else if(positionInBlock == 8 || positionInBlock == 16){
            printf(" ");
        }
    }
#endif

    free(blockPixels);
    free(blocks);
}
