#include "../../include/pgmio.h"
#include <stdio.h>
#include <stdlib.h>


void readPgmImage(pgmImage *image, char *fileName) {

    FILE *file;
    char currentChar;

    if (!(file = fopen(fileName, "rb"))) {
        perror("Error.");
        exit(1);
    }

    if ((currentChar = getc(file)) != 'P') {
        puts("The provided image is not in PGM format");
        exit(2);
    }

    image->formatType = getc(file) - 48;

    fseek(file, 1, SEEK_CUR);

    while ((currentChar = getc(file)) == '#') {
        while ((currentChar = getc(file)) != '\n');
    }

    fseek(file, -1, SEEK_CUR);

    fscanf(file, "%d %d", &image->width, &image->height);
    if (ferror(file)) {
        perror(NULL);
        exit(3);
    }
    fscanf(file, "%d", &image->maxGrayValue);
    fseek(file, 1, SEEK_CUR);

    image->pixelData = (unsigned char *) malloc(image->height * image->width * sizeof(unsigned char));

    switch (image->formatType) {
        case 2:
            puts("Reading PGM image (text data)");
            for (int pixelIndex = 0; pixelIndex < (image->height * image->width); pixelIndex++) {
                fscanf(file, "%hhu", image->pixelData + pixelIndex);
            }
            break;
        case 5:
            puts("Reading PGM image (binary data)");
            fread(image->pixelData, sizeof(unsigned char), image->height * image->width, file);
            break;
        default:
            puts("Not implemented");
    }

    fclose(file);
}
