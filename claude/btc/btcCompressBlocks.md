# objetivo

 criar a função : 
void btcCompressImage(const pgmImage *image, bitmap *bitmap);

Ela comprime a imagem de acordo com o algoritmo btc e preenche 
a struct bitmap com o endereço da algoritmo de compressão
(neste caso é BTC_ADRESS) e junta os blocos de pixels em um único linguição de bits

#Definições


Você não deve fazer os .h e nem qualque outra função nem mesmo uma main,
pois eles já estão feitos.

Aqui está as definições das structs. Utilize oque for necessário apenas :

typedef struct{
    int formatType;
    int width;
    int height;
    int maxGrayValue;
    unsigned char *pixelData;
}pgmImage;

typedef struct{

    unsigned char *block;
    unsigned char highValue;
    unsigned char lowValue;
    unsigned char average;

}BtcMap;

typedef struct{

    int width;
    int height;
    unsigned char processAdress;
    unsigned char maxGrayValue;
    unsigned char *bytes;

}bitmap;

Não coloque comentários, utilize nomes espressivos em inglês.

Adicione a impressão de cada do bitmap na terminal só deve
ser imprimido se uma flag TEST for definida

Aqui está sua estrutura básica pra trabalha :

#include "../../include/btc.h"
#include <stdlib.h>


void btcCompressImage(const pgmImage *image, bitmap *bitmap){

    BtcBlock *blocks;

    blocks = malloc( (image->height /4) * (image->height /4) * sizeof(BtcBlock));  
    
    btcCreateBlocks(image, blocks);
    
}

btcCreateBlocks apenas preenche o campo block de btcMap e ele não faz malloc.

Aqui está com btcCreateBlocks faz para percorrer os blocos:

    int blocksPerRow = (image->width + BLOCK_SIZE - 1) / BLOCK_SIZE;
    int blocksPerColumn = (image->height + BLOCK_SIZE - 1) / BLOCK_SIZE;
    int totalBlocks = blocksPerRow * blocksPerColumn;
    int pixelsPerBlock = BLOCK_SIZE * BLOCK_SIZE;

    for(int blockIndex = 0; blockIndex < totalBlocks; blockIndex++){

Compress vai lidar apenas com imagens quadradas, não serão comrimidas imagens que
não sejam quadradas.

Caso exista a possibilidade de btcCreateBlocks ler demais ou ler de menos me diga.
