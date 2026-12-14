# Objetivo

Criar a função:

void btcDecompressImage(const pgmImage *image, bitmap *bitmap); 

Apartir do bitmap o decompress reconstruirá a imagem e fará um pgmImage.
o bitmap usado pelo decompress é é resultado de outros processos de decompress.
Então antes de decomprimir via btc talvez seja necessário decomprimir com huffman
e outros. Mas isso não deve ser uma preucupação, é apenas uma consideração.

# Considerações 

Já fiz o btc.h, as funçoes que criam uma imagem pgm. Essa função não deve de forma alguma
criar imagem pgm. Não é responsabilidade dela isso.

Essas são as structs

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

}bitmap;

E este é o btc.h

#ifndef BTC_H
#define BTC_H

#include "pgmdata.h"

unsigned char btcAdress = 'b';
unsigned char blockSize = 4;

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

(Todas as imagens serão quadradas, é uma limitação de uso)

No bitmap os bytes devem estar da seguinte forma :

cabeçalho : 2 bytes para altura que tambem é largura + 1byte de grau maximo de cinza + 1byte processAdress

bytes (bitmap) :  

Os blocos vêm um após o outro, da esquerda para a direita e de cima para baixo. Cada bloco grava, nesta ordem:

highValue (8 bits)
lowValue (8 bits)
Mapa de bits (BLOCK_SIZE * BLOCK_SIZE bits): um por pixel, também da esquerda para a direita e de cima para baixo dentro do bloco. É 1 se o pixel é maior ou igual à média do bloco, e 0 se é menor.

Com BLOCK_SIZE 4, cada bloco ocupa 4 bytes:

| byte 0    | byte 1   | byte 2        | byte 3         |
| highValue | lowValue | pixels 0 a 7  | pixels 8 a 15  |

Os bits são gravados do mais significativo para o menos significativo, então o pixel 0 é o bit 7 do byte 2.

A média, a largura, a altura e os outros campos da struct não entram em bytes. Se o total de bits não for múltiplo de 8 (o que depende do BLOCK_SIZE), os blocos seguem emendados sem espaços, e só os bits que sobram no último byte ficam em 0.


em pixelData de pgmImage ele considera uma sequencia linear de pixels. Então
é necessário colocar um pixel após o outro de cima para baixo da esquerda para direita.
Como se fosse juntar os blocos.
