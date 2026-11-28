CFLAGS=-ggdb3 -Og -Wall -Wextra

all: hello hello.i hello.s Makefile

hello.o: hello.c Makefile
	gcc $(CFLAGS) -Wa,-a=hello.lst -c hello.c

hello: hello.o Makefile
	gcc $(CFLAGS) -static -Wl,-Map=hello.map -o hello hello.o

hello.i: hello.c Makefile
	gcc -E hello.c >hello.i

hello.s: hello.c Makefile
	gcc -S hello.c

verbose: Makefile
	gcc -v $(CFLAGS) -c hello.c

clean:
	rm -f hello hello.i hello.s hello.o hello.lst hello.map
