output: main.o library.o sync.o
	gcc main.o library.o sync.o -o output -lpthread


main.o: main.c
	gcc -c main.c


library.o: library.c
	gcc -c library.c


sync.o: sync.c
	gcc -c sync.c


clean:
	rm -f *.o output


run: output
	./output
