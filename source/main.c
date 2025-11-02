#include <stdio.h>
#include <stdlib.h>
#include "../include/file.h"
#include "../include/operations.h"


int main(int qtdArgs, char*args[]){
    FILE *textFile = fopen(args[1],"r");
    FILE *imageFile = fopen(args[2],"rb");
    FILE *imageFileOutput = fopen("output.bmp","wb");
    
    int qttBytesTextFile = 0;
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

    if(imageFileOutput == NULL){
        printf("[ERRO] Falha ao criar arquivo de saída!");
        return EXIT_FAILURE;
    }

    getMainImageBytes(&bufferImage, imageFile);
    getFileBytes(&bufferText,&qttBytesTextFile, textFile);
    getHeaderBMP(bufferImage, &header);
    
    steganographyWrite(&steganographedImage, bufferImage, bufferText, qttBytesTextFile, header);
    fwrite(steganographedImage, 1, header.qttTotalBytes, imageFileOutput);
    



    freeBuffer(&steganographedImage);
    freeBuffer(&bufferText);
    freeBuffer(&bufferImage);
    fclose(textFile);
    fclose(imageFile);
    fclose(imageFileOutput);
    return EXIT_SUCCESS;
}