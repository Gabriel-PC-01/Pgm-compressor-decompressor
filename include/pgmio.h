#ifndef PGMIO_H
#define PGMIO_H

 
typedef struct{
    int formatType;
    int width;
    int height;
    int maxGrayValue;
    unsigned char *pixelData;
}pgmImage;


void readPgmImage(pgmImage *image, char *fileName);
void writePgmImage(pgmImage *image, char *fileName); 


#endif // !PGMIO_H
