CC = gcc
CFLAG = -Wall -g
SRC = source/*c
ARGS= asset/teste.txt asset/imagem.bmp

run: main
	./main $(ARGS)

main: clear
	$(CC) $(SRC) -Iinclude -o main

clear:
	rm -f *.o main