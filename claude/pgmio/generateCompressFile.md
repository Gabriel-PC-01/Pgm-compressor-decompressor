# Objetivo

Criar a função :

void readCompressFile(bitmap *map, char *filePath);
void writeCompressFile(bitmap *map, char *filePath);

Ela cria um arquivo binário com extensão .comp

A sequência de informações deve ser essa :

Todas as imagens são quadradas sem exceção

cabeçalho : 2bytes de largura e altura + 1byte grau máximo de cinza + 1byte process adress 

O resto pode ser jogado em bytes da struct bitmap

# Considerações

a Estrutura utilizada

typedef struct{

    int width;
    int height;
    unsigned char processAdress;
    unsigned char maxGrayValue;
    unsigned char *bytes;

}bitmap;

é importante que a escrita siga a estrutura dita acima. Caso contrário o programa
não funcionará. E a leitura leve em conta essa estrutra para monta o bitmap

Se precisar de mais informações me diga e não faça mais nada
