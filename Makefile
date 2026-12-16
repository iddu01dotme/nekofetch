CC=gcc

nekofetch: main.c
	$(CC) main.c -o nekofetch
	./nekofetch
