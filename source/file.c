#include "../include/file.h"
#include <limits.h>
#include <string.h>

void getFileBytes(char **bufferBytes, FILE* fileImage){
    fseek(fileImage, 0, SEEK_END);
    char byte;
    int index = 0, 
        counter = ftell(fileImage);
    *bufferBytes = (char*)malloc(counter+1);
    rewind(fileImage);
    // fread(buffer, qtd_bits_agrup, qtd_agrups_lidos,stream)
    while(fread(&byte, 1 ,1, fileImage) == 1){
        (*bufferBytes)[index++] = byte;
        (*bufferBytes)[index] = '\0';
    }
}

void getHeaderBMP(char *bufferBytes, HeaderBMP* headerBMP){
    char bytesArr[4];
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
}

void freeBuffer(char **buffer){
    if(*buffer == NULL){
        printf("Buffer vazio!");
        return;
    }
    free(*buffer);
}