#include  "../../include/pgmdata.h"

pgmImage* createPgmImage(){

    pgmImage *image;
    image = (pgmImage*)malloc( sizeof(pgmImage) );

    image->formatType =0;
    image->height = 0;
    image->maxGrayValue = 0;
    image->pixelData = 0;
    image->width = 0;

    return image;
}
