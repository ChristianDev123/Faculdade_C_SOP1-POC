#include "operations.h"
#include <string.h>

char* steganographyWrite(char* bufferImage, char *bufferFile1, HeaderBMP headerBitmap){
    char response [headerBitmap.qttTotalBytes];
    
    int indexImage = 0,
        lengthBF1 = 0,
        indexBit = 0,
        indexFile = 0,
        indexInitContentImage = headerBitmap.startContentPointer-1;
    
    char byteI, 
        byteBF=bufferFile1[indexFile++], 
        bit;
    while(byteBF = '\n') byte = bufferFile1[lengthBF1++];

    while((indexFile + indexInitContentImage) < headerBitmap.qttTotalBytes && indexFile < lengthBF1){
        byteI = bufferImage[indexInitContentImage + indexImage++];
        byteI = (byte & 0xFE); //zerando ultimo bit
        bit = (byteBF << indexBit++) & 1; // pegando n bit do byte do arquivo 
        byteI = byteI | bit; // soma de binário para pegar o bit e colocar no ultimo bit do byte da imagem
        if(indexBit == 8){
            indexBit = 0;
            byteBF = bufferFile1[indexFile++];
            strcat(response, byte);
        }
    }
    return response;
}