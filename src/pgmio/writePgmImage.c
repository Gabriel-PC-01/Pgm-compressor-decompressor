#include "../../include/pgmio.h"
#include <stdio.h>
#include <stdlib.h>


void writePgmImage(pgmImage *image, char *fileName) {

    FILE *file;

    if (!(file = fopen(fileName, "wb"))) {
        perror("Error.");
        exit(1);
    }

    fprintf(file, "%s\n", "P5");
    fprintf(file, "%d %d\n", image->width, image->height);
    fprintf(file, "%d\n", 255);

    fwrite(image->pixelData, sizeof(unsigned char), image->width * image->height, file);

    fclose(file);
}
