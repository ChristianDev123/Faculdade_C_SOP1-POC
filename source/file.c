#include "../include/file.h"
#include <limits.h>
#include <string.h>

void getMainImageBytes(char **bufferBytes, FILE* fileImage){
    fseek(fileImage, 0, SEEK_END); // aponta para o fim do arquivo
    int teste=0,counter = ftell(fileImage);// conta quantos bytes tinha do início até o fim do arquivo
    *bufferBytes = (char*)malloc(counter);
    rewind(fileImage);// retorna ao início do arquivo
    // fread(buffer, qtd_bits_agrup, qtd_agrups_lidos,stream) 
    fread(*bufferBytes,1,counter, fileImage); //copia os bytes para um array
}

void getFileBytes(char **bufferBytes, int* qttBytes, FILE* file){
    fseek(file, 0, SEEK_END); // aponta para o fim do arquivo
    int teste=0,counter = ftell(file);// conta quantos bytes tinha do início até o fim do arquivo
    *bufferBytes = (char*)malloc(counter);
    rewind(file);// retorna ao início do arquivo
    *qttBytes = counter;
    // fread(buffer, qtd_bits_agrup, qtd_agrups_lidos,stream) 
    fread(*bufferBytes,1,counter, file); //copia os bytes para um array
}

void getHeaderBMP(char *bufferBytes, HeaderBMP* headerBMP){
    unsigned char bytesArr[4];
    unsigned int value;
    int i=0,j=0;

    (*headerBMP).typeFile[0] = (char)bufferBytes[i++];
    (*headerBMP).typeFile[1] = (char)bufferBytes[i++];
    
    for(;i<=6;i++) 
        bytesArr[j++] = bufferBytes[i];
    memcpy(&value, bytesArr, sizeof(value));
    (*headerBMP).qttTotalBytes = value; 

    j=0;
    for(i=10; i<14;i++)
        bytesArr[j++] = bufferBytes[i];
    memcpy(&value, bytesArr, sizeof(value));
    (*headerBMP).startContentPointer = value;
    
    j=0;
    for(i=28;i<30;i++)
        bytesArr[j++] = bufferBytes[i];
    memcpy(&value, bytesArr, sizeof(value));
    (*headerBMP).bitsPerPixel = value;
}

void freeBuffer(char **buffer){
    if(*buffer == NULL){
        printf("Buffer vazio!");
        return;
    }
    free(*buffer);
}

