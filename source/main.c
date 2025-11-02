#include <stdio.h>
#include <stdlib.h>
#include "../include/file.h"
#include "../include/operations.h"


int main(int qtdArgs, char*args[]){
    FILE *textFile = fopen(args[1],"r");
    FILE *imageFile = fopen(args[2],"rb");
    char *bufferText;
    char *bufferImage;
    char *steganographedImage;
    HeaderBMP header;

    if(textFile == NULL){
        printf("[ERRO] Falha ao ler arquivo de texto!");
        return EXIT_FAILURE;
    }

    if(imageFile == NULL){
        printf("[ERRO] Falha ao ler arquivo de imagem!");
        return EXIT_FAILURE;
    }

    getFileBytes(&bufferText, textFile);
    getFileBytes(&bufferImage, imageFile);
    getHeaderBMP(bufferImage, &header);
    steganographedImage = steganographyWrite(bufferImage, bufferText, header);
    
    freeBuffer(&bufferText);
    freeBuffer(&bufferImage);
    fclose(textFile);
    fclose(imageFile);
    return EXIT_SUCCESS;
}