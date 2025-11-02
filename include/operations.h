#ifndef OPERATION_INCLUDE_H
#define OPERATION_INCLUDE_H
#include "file.h"
#include <stdlib.h>
#include <stdio.h>

char* steganographyWrite(char* bufferImage, char *bufferFile1, int qttBytesFile1, HeaderBMP headerBitmap);
void steganographyRead(char* bufferImage, HeaderBMP headerBitmap);

#endif