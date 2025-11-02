#include "operations.h"
#include <string.h>

char* steganographyWrite(char* bufferImage, char *bufferFile1, int qttBytesFile1, HeaderBMP headerBitmap){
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

    return bufferImage;
}