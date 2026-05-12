prog: main.o joueur.o
	gcc main.o joueur.o -o prog -lSDL2 -lSDL2_image -lSDL2_ttf

main.o: main.c joueur.h
	gcc -c main.c

joueur.o: joueur.c joueur.h
	gcc -c joueur.c

clean:
	rm -f *.o prog
