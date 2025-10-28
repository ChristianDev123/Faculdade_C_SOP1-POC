#include "../include/file.h"
#include <limits.h>
#include <string.h>

void getFileText(char* bufferText, FILE *file){
    char line[255];
    int index = 0, counter = 0;
    while((index = fgetc(file)) != EOF) counter++;
    bufferText = (char*)malloc(counter+1);
    rewind(file);
    while(fgets(line, sizeof(line), file) != NULL) strcat(bufferText, line);
}

void getImageBytes(char *bufferBytes ,FILE* file){
    fseek(file, 0, SEEK_END);
    char byte;
    int index = 0, 
        counter = ftell(file);
    bufferBytes = (char*)malloc(counter+1);
    rewind(file);
    // fread(buffer, qtd_bits_agrup, qtd_agrups_lidos,stream)
    while(fread(&byte, 1 ,1, file) == 1){
        bufferBytes[index++] = byte;
        bufferBytes[index] = '\0';
    }
}

void freeBuffer(char *buffer){
    if(buffer == NULL){
        printf("Buffer vazio!");
        return;
    }
    free(buffer);
}