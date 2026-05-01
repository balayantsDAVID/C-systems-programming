gcc -c func1.c
ar rcs libtask2.a func1.o
gcc main.c -L. -ltask2
./a.out 
