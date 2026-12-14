#ifndef BTC_H
#define BTC_H

#include "pgmdata.h"

static unsigned char btcAdress = 'b';
static unsigned char blockSize = 4;

typedef struct{

    unsigned char *block;
    unsigned char highValue;
    unsigned char lowValue;
    unsigned char average;

}BtcBlock;


void btcCompressImage(const pgmImage *image, bitmap *bitmap);
void btcDecompressImage(bitmap *sourceMap, pgmImage *image); 
void btcCreateBlocks(const pgmImage *image, BtcBlock *map);

#endif
