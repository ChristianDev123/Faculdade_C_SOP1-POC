#include <stdio.h>
#include <stdlib.h>
#include "../include/file.h"

int main(int qtdArgs, char*args[]){
    FILE *textFile = fopen(args[1],"r");
    FILE *imageFile = fopen(args[2],"rb");
    char *bufferText;
    char *bufferImage;

    if(textFile == NULL){
        printf("[ERRO] Falha ao ler arquivo de texto!");
        return EXIT_FAILURE;
    }

    if(imageFile == NULL){
        printf("[ERRO] Falha ao ler arquivo de imagem!");
        return EXIT_FAILURE;
    }

    getFileText(bufferText, textFile);
    getImageBytes(bufferImage, imageFile);


    fclose(textFile);
    fclose(imageFile);
    return EXIT_SUCCESS;
}