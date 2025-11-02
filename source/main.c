#include <stdio.h>
#include <stdlib.h>
#include "../include/file.h"
#include "../include/operations.h"


int main(int qtdArgs, char*args[]){
    /* Processo para escrever arquivo esteganografado */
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
    

    /* Processo para ler arquivo esteganografao */
    FILE *textFileOutput = fopen("outputText.txt", "wb");
    FILE *imageFileOutputRead = fopen("output.bmp","r");

    char *bufferHiddenText;
    char *bufferSteganographedImage;
    
    HeaderBMP headerSteganographedImage;

    getMainImageBytes(&bufferSteganographedImage, imageFileOutputRead);    
    getHeaderBMP(bufferSteganographedImage, &headerSteganographedImage);
    steganographyRead(bufferSteganographedImage, headerSteganographedImage, &bufferHiddenText, qttBytesTextFile);

    char aux;
    int aux1= 0;

    fwrite(bufferHiddenText, sizeof(char), qttBytesTextFile, textFileOutput);

    freeBuffer(&bufferHiddenText);
    freeBuffer(&bufferSteganographedImage);
    freeBuffer(&steganographedImage);
    freeBuffer(&bufferText);
    freeBuffer(&bufferImage);
    fclose(textFileOutput);
    fclose(imageFileOutputRead);
    fclose(textFile);
    fclose(imageFile);
    fclose(imageFileOutput);
    return EXIT_SUCCESS;
}