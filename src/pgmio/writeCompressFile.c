#include "../../include/pgmio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void writeCompressFile(bitmap *map, char *filePath){

    if(map->bytes == NULL || map->width <= 0 || map->width > 0xFFFF){
        fprintf(stderr, "writeCompressFile: invalid bitmap\n");
        return;
    }
 
    size_t pathLength = strlen(filePath);
    int hasExtension = pathLength >= 5 && strcmp(filePath + pathLength - 5, ".comp") == 0;
    char compressedPath[FILENAME_MAX];
    snprintf(compressedPath, sizeof(compressedPath), "%s%s", filePath, hasExtension ? "" : ".comp");
 
    FILE *file = fopen(compressedPath, "wb");
 
    if(file == NULL){
        perror(compressedPath);
        return;
    }
 
    unsigned char header[4] = {
        (map->width >> 8) & 0xFF,
        map->width & 0xFF,
        map->maxGrayValue,
        map->processAdress
    };
 
    int writeFailed = fwrite(header, 1, sizeof(header), file) != sizeof(header)
        || fwrite(map->bytes, 1, map->bytesSize, file) != map->bytesSize;
 
    if(fclose(file) != 0 || writeFailed){
        fprintf(stderr, "writeCompressFile: could not write %s\n", compressedPath);
    }
}
