all : crashTech

main.o : mainR.c main.h
	gcc -o main.o -c mainR.c

year_data.o : year_data.c main.h
	gcc -o year_data.o -c year_data.c

crashTech : main.o year_data.o
	gcc *.o -o crashTech
