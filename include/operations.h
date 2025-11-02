#ifndef OPERATION_INCLUDE_H
#define OPERATION_INCLUDE_H
#include "file.h"
#include <stdlib.h>
#include <stdio.h>

void steganographyWrite(char** bufferSteganographedImage, char* bufferImage, char *bufferFile1, int qttBytesFile1, HeaderBMP headerBitmap);
void steganographyRead(char* bufferSteganographedImage, HeaderBMP headerBitmap, char**messageBytes, int qttMsgBytes);

#endif