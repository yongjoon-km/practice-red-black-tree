CC = gcc
CFLAGS = -Wall -g

TARGET = rbtree

all: $(TARGET)

$(TARGET): main.o rbtree.o
	$(CC) $(CFLAGS) -o $(TARGET) main.o rbtree.o

main.o: main.c rbtree.h
	$(CC) $(CFLAGS) -c main.c

rbtree.o: rbtree.c rbtree.h
	$(CC) $(CFLAGS) -c rbtree.c

clean:
	rm -f *.o $(TARGET)
