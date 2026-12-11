all : crashTech

main.o : mainR.c main.h
	gcc -o main.o -c mainR.c

year_data.o : year_data.c main.h
	gcc -o year_data.o -c year_data.c

age_data.o : age_data.c main.h
	gcc -o age_data.o -c age_data.c

crash_data.o : crash_data.c main.h
	gcc -o crash_data.o -c crash_data.c

verife.o : verife.c main.h
	gcc -o verife.o -c verife.c

crashTech : main.o year_data.o age_data.o verife.o crash_data.o
	gcc *.o -o crashTech

clean:
	rm -f *.o
