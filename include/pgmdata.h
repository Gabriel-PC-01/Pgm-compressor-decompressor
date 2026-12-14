#ifndef PGMDATA_H
#define PGMDATA_H

#include <stdlib.h>
typedef struct{
    int formatType;
    int width;
    int height;
    int maxGrayValue;
    unsigned char *pixelData;
}pgmImage;

typedef struct{

    int width;
    int height;
    unsigned char processAdress;
    unsigned char maxGrayValue;
    unsigned char *bytes;
    unsigned char bytesSize; 

}bitmap;


pgmImage* createPgmImage();
bitmap* createBitMap();


#endif
