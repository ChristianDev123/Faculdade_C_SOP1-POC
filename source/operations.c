#include "operations.h"
#include <string.h>

void printBinary(unsigned char byte) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (byte >> i) & 1);
    }
}


void steganographyWrite(char** bufferSteganographedImage,char* bufferImage, char *bufferFile1, int qttBytesFile1, HeaderBMP headerBitmap){
    *bufferSteganographedImage = (char*)malloc(headerBitmap.qttTotalBytes);
    
    int indexImage = headerBitmap.startContentPointer,
        qttBitsF1 = qttBytesFile1 * 8,
        indexBit = 0,
        indexFile = 0;
    
    unsigned char byteI,bit;
    
    while(indexBit < qttBitsF1 && indexImage < headerBitmap.qttTotalBytes){
        byteI = bufferImage[indexImage];
        byteI = (byteI & 0xFE); //zerando ultimo bit
        bit = (bufferFile1[indexFile] >> (indexBit%8)) & 1; // pegando n bit do byte do arquivo 
        byteI = byteI | bit; // soma de binário para pegar o bit e colocar no ultimo bit do byte da imagem
        
        bufferImage[indexImage] = byteI;
        
        indexBit++;
        if(indexBit % 8 == 0) indexFile++;
        indexImage++;
    }
    
    memcpy(*bufferSteganographedImage, bufferImage, headerBitmap.qttTotalBytes); //copiando o buffer alterado para o buffer de output
}


void steganographyRead(char* bufferSteganographedImage, HeaderBMP headerBitmap, char**messageBytes, int qttMsgBytes){
    *messageBytes = (char*)malloc(headerBitmap.qttTotalBytes);
    
    int indexImage = headerBitmap.startContentPointer,
        qttBitsF1 = qttMsgBytes * 8,
        indexBit = 0,
        indexFile = 0;

    char byteMsg = 0;
    
    while(indexBit < qttBitsF1 && indexImage < headerBitmap.qttTotalBytes){
        byteMsg |= (bufferSteganographedImage[indexImage] & 1) << (indexBit % 8); // pegando o LSB de cada Byte da Imagem e posicionando no byte de output
        indexBit++;

        if(indexBit % 8 == 0){
            (*messageBytes)[indexFile++] = byteMsg;
            byteMsg = 0;
        }
        indexImage++;
    }
}
