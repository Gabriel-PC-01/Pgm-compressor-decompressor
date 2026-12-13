/*Aluna: Lohane Leonel de Castro
Matricula:20261045050442
Avaliacao 04: Trabalho Final
04.505.23- 2026.2 - Prof. Daniel Ferreira
Compilador: gcc versão 16.2.0
*/


#include "../include/pgmio.h" 
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned char a;       
    unsigned char b;       
    unsigned short mapa_P; 
} BlocoAMBTC;

BlocoAMBTC processar_bloco(pgmImage *img, int bx, int by) {
    BlocoAMBTC bloco;
    int soma_total = 0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            int pos = (by + i) * img->width + (bx + j);
            soma_total += *(img->pixelData + pos);
        }
    }
    float media = soma_total / 16.0f;

    int q = 0;
    int soma_alto = 0, soma_baixo = 0;
    bloco.mapa_P = 0;

    int bit_pos = 15; 
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            int pos = (by + i) * img->width + (bx + j);
            unsigned char val = *(img->pixelData + pos);

            if (val >= media) {
                bloco.mapa_P |= (1 << bit_pos); 
                soma_alto += val;
                q++;
            } else {
                soma_baixo += val; 
            }
            bit_pos--;
        }
    }

   
    if (q == 16 || q == 0) { 
        bloco.a = (unsigned char) (media + 0.5f);
        bloco.b = bloco.a;
    } else {
        bloco.a = (unsigned char) ((float)soma_alto / q + 0.5f);
        bloco.b = (unsigned char) ((float)soma_baixo / (16 - q) + 0.5f);
    }

    return bloco;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Uso correto: %s <entrada.pgm> <saida.bin>\n", argv);
        return 1;
    }

    pgmImage img;
    readPgmImage(&img, argv[1]);

    FILE *fp_out = fopen(argv[2], "wb");
    if (!fp_out) {
        perror("Erro ao criar o arquivo binario");
        free(img.pixelData);
        return 1;
    }

    unsigned short width = (unsigned short) img.width;
    unsigned short height = (unsigned short) img.height;
    unsigned char tam_bloco = 4;

    fwrite(&width, sizeof(unsigned short), 1, fp_out);
    fwrite(&height, sizeof(unsigned short), 1, fp_out);
    fwrite(&tam_bloco, sizeof(unsigned char), 1, fp_out);

    for (int y = 0; y < img.height; y += 4) {
        for (int x = 0; x < img.width; x += 4) {
            BlocoAMBTC bloco = processar_bloco(&img, x, y);

            fwrite(&bloco.a, sizeof(unsigned char), 1, fp_out);
            fwrite(&bloco.b, sizeof(unsigned char), 1, fp_out);
            fwrite(&bloco.mapa_P, sizeof(unsigned short), 1, fp_out);
        }
    }

    fclose(fp_out);
    free(img.pixelData);

    printf("Imagem comprimida com sucesso em '%s'!\n", argv);
    return 0;
}




