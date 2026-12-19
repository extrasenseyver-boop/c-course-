all: progTemp

progTemp: main.o temp_functions.o
	gcc -o progTemp main.o temp_functions.o
main.o: main.c temp_functions.h
	gcc -c -o main.o main.c
temp_functions.o: temp_functions.c temp_functions.h
	gcc -c -o temp_functions.o temp_functions.c
clean:
	rm -rf *.o progTemp