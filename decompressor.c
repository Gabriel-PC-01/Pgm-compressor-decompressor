#include "include/pgmdata.h"
#include "include/pgmio.h"
#include "include/btc.h"
#include <stdio.h>
#include <stdlib.h>


int main(int argc, char ** argv){

    bitmap *compressedImage = createBitMap();
    pgmImage *image = createPgmImage();

    if(argc < 2){

        printf("Format : <imageCompressed.comp>\n");
        exit(1);

    }

    readCompressFile(compressedImage, argv[1]);

    btcDecompressImage(compressedImage, image);

    writePgmImage(image,  "deucerto.pgm");

    printf("Image decompressed\n");

}
