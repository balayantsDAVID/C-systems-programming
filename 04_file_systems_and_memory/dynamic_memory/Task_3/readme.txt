gcc -c main.c foo.c
ar rcs libfoo.a foo.o
gcc main.c -L. libfoo.a
./a.out 
