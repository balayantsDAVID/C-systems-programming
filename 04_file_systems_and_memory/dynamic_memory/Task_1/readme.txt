gcc -c strcpy.c
ar rcs libtask1.a strcpy.o
gcc main.c -L. -ltask1
./a.out