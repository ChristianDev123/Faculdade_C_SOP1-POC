#ifndef FILE_INCLUDE_H
#define FILE_INCLUDE_H
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    char typeFile[2];
    unsigned int qttTotalBytes;
    unsigned int startContentPointer; 
} HeaderBMP;

void getFileBytes(char **bufferBytes ,FILE* fileImage);
void getHeaderBMP(char *bufferBytes, HeaderBMP* headerBMP);
void freeBuffer(char **buffer);
#endif