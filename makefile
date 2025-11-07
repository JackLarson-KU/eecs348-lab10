CC=g++
CFLAGS=-c -Wall

all: lab10

lab10: lab10.o
	$(CC) lab10.o -o Lab10

%.o: %.cpp %.h
	$(CC) $(CFLAGS) $<

clean:
	rm -rf Lab10
	rm -rf *.o
