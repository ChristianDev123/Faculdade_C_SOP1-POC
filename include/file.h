#ifndef FILE_INCLUDE_H
#define FILE_INCLUDE_H
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    char typeFile[2];
    unsigned int qttTotalBytes;
    unsigned int startContentPointer; 
    unsigned int bitsPerPixel;
} HeaderBMP;

void getMainImageBytes(char **bufferBytes ,FILE* fileImage);
void getFileBytes(char **bufferBytes, int* qttBytes, FILE* file);
void getHeaderBMP(char *bufferBytes, HeaderBMP* headerBMP);
void freeBuffer(char **buffer);
#endif