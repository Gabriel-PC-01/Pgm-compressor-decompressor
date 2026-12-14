#ifndef PGMIO_H
#define PGMIO_H

#include "pgmdata.h"
 


void readPgmImage(pgmImage *image, char *fileName);
void writePgmImage(pgmImage *image, char *fileName); 
void writeCompressFile(bitmap *map, char *filePath);
void readCompressFile(bitmap *map, char *filePath);


#endif // !PGMIO_H
