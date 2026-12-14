#include "include/pgmdata.h"
#include "include/pgmio.h"
#include "include/btc.h"
#include <stdio.h>
#include <stdlib.h>


int main(int argc, char ** argv){

    pgmImage *image = createPgmImage();
    bitmap *compressedImage = createBitMap();

    if(argc < 2){

        printf("Format : <image.pgm>\n");
        exit(1);

    }

    readPgmImage(image, argv[1]);
    btcCompressImage(image, compressedImage);
    writeCompressFile(compressedImage, argv[1]);


    printf("Image compressed\n");

}
