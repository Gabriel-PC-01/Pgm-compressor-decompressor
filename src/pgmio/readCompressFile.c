#include "../../include/pgmio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void readCompressFile(bitmap *map, char *filePath){
 
    map->bytes = NULL;
    map->bytesSize = 0;
 
    size_t pathLength = strlen(filePath);
    int hasExtension = pathLength >= 5 && strcmp(filePath + pathLength - 5, ".comp") == 0;
    char compressedPath[FILENAME_MAX];
    snprintf(compressedPath, sizeof(compressedPath), "%s%s", filePath, hasExtension ? "" : ".comp");
 
    FILE *file = fopen(compressedPath, "rb");
 
    if(file == NULL){
        perror(compressedPath);
        return;
    }
 
    unsigned char header[4];
    long fileSize = -1;
 
    if(fread(header, 1, sizeof(header), file) == sizeof(header) && fseek(file, 0, SEEK_END) == 0){
        fileSize = ftell(file);
    }
 
    if(fileSize <= (long)sizeof(header) || fseek(file, sizeof(header), SEEK_SET) != 0){
        fprintf(stderr, "readCompressFile: invalid file %s\n", compressedPath);
        fclose(file);
        return;
    }
 
    size_t dataSize = (size_t)fileSize - sizeof(header);
    unsigned char *data = malloc(dataSize);
 
    if(data == NULL || fread(data, 1, dataSize, file) != dataSize){
        fprintf(stderr, "readCompressFile: could not read %s\n", compressedPath);
        free(data);
        fclose(file);
        return;
    }
 
    fclose(file);
 
    map->width = (header[0] << 8) | header[1];
    map->height = map->width;
    map->maxGrayValue = header[2];
    map->processAdress = header[3];
    map->bytes = data;
    map->bytesSize = dataSize;
}
 
