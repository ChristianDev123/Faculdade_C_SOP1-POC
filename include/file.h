#ifndef FILE_INCLUDE_H
#define FILE_INCLUDE_H
#include <stdlib.h>
#include <stdio.h>

void getFileText(char* bufferText, FILE *file);
void getImageBytes(char *bufferBytes ,FILE* file_image);
void freeBuffer(char *buffer);
#endif