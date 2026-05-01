gcc -c main.c foo.c
ar rcs libfoo.a foo.o
gcc main.o -L. libfoo.a
./a.out 
