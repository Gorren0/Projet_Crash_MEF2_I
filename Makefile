all : crashTech

main.o : main.c main.h
	gcc -o main.o -c main.c

year_data.o : year_data.c main.h
	gcc -o year_data.o -c year_data.c

age_data.o : age_data.c main.h
	gcc -o age_data.o -c age_data.c

crash_data.o : crash_data.c main.h
	gcc -o crash_data.o -c crash_data.c

verife.o : verifie.c main.h
	gcc -o verifie.o -c verifie.c

crashTech : main.o year_data.o age_data.o verifie.o crash_data.o
	gcc *.o -o crashTech

clean:
	rm -f *.o
