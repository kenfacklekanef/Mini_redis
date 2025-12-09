CC = gcc
CFLAGS = -Wall -pthread  # L'option -pthread est OBLIGATOIRE

all: server client

server: server.o hashtable.o
	$(CC) $(CFLAGS) -o server server.o hashtable.o

client: client.o
	$(CC) $(CFLAGS) -o client client.o

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o server client