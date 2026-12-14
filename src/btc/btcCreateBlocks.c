#include "../../include/btc.h"
#include <stdio.h>

void btcCreateBlocks(const pgmImage *image, BtcBlock *map){

    int blocksPerRow = (image->width + blockSize - 1) / blockSize;
    int blocksPerColumn = (image->height + blockSize - 1) / blockSize;
    int totalBlocks = blocksPerRow * blocksPerColumn;
    int pixelsPerBlock = blockSize * blockSize;

    for(int blockIndex = 0; blockIndex < totalBlocks; blockIndex++){

        int blockStartRow = (blockIndex / blocksPerRow) * blockSize;
        int blockStartColumn = (blockIndex % blocksPerRow) * blockSize;


        for(int pixelIndex = 0; pixelIndex < pixelsPerBlock; pixelIndex++){

            int imageRow = blockStartRow + pixelIndex / blockSize;
            int imageColumn = blockStartColumn + pixelIndex % blockSize;

            if(imageRow >= image->height){
                imageRow = image->height - 1;
            }

            if(imageColumn >= image->width){
                imageColumn = image->width - 1;
            }

            map[blockIndex].block[pixelIndex] = image->pixelData[imageRow * image->width + imageColumn];
        }

#ifdef TEST
        int pixelSum = 0;

        for(int pixelIndex = 0; pixelIndex < pixelsPerBlock; pixelIndex++){
            pixelSum += map[blockIndex].blocks[pixelIndex];
        }

        printf("Block %d:\n", blockIndex);

        for(int pixelIndex = 0; pixelIndex < pixelsPerBlock; pixelIndex++){

            int pixelBit = map[blockIndex].blocks[pixelIndex] * pixelsPerBlock >= pixelSum;

            printf("%d ", pixelBit);

            if((pixelIndex + 1) % blockSize == 0){
                printf("\n");
            }
        }

        printf("\n");
#endif
    }
}
