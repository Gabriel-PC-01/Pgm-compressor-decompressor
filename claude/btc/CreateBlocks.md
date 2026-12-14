#objetivo

Fazer a função : 

void btcCreateBlocks(const pgmImage *image ,BtcMap *map){

Ela pega os bytes da imagem e divide em blocos de tamanho 
BLOCK_SIZE x BLOCK_SIZE que é uma constante que está na biblioteca
btc.h . 


# Definições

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

    unsigned char *blocks;
    unsigned char highValue;
    unsigned char lowValue;
    unsigned char average;

}BtcMap;

Não coloque comentários, utilize nomes espressivos em inglês.

Adicione a impressão dos blocos de bits da imagem que só devem
ser imprimidos se uma flag TEST for definida

Aqui está sua estrutura básica pra trabalha :


#include "../../include/btc.h"



void btcCreateBlocks(const pgmImage *image ,BtcMap *map){


    


}

o arquivo que está o código é o src/btc/btcCreateBlocks.
