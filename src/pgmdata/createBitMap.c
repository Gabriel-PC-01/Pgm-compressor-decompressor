#include  "../../include/pgmdata.h"


bitmap* createBitMap(){

    bitmap *image;
    image = (bitmap*)malloc( sizeof(bitmap) );

    image->bytes=0;
    image->height = 0;
    image->maxGrayValue = 0;
    image->bytesSize= 0;
    image->width = 0;

    return image;
}
