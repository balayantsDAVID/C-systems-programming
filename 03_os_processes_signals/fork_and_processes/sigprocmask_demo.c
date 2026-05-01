#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void print_mask (sigset_t* set);

int main(){
	sigset_t mask;

	printf("The programm is working!\n");

	if(sigfillset(&mask) == 0){
		printf("The sigset mask is filled!\n");
	}else{
		printf("The programm can't fill the mask!\n");
	}

	if(sigdelset(&mask, SIGKILL) == 0){
		printf("SIGKILL is deleted from mask!\n");
	}else{
		printf("SIGKILL can't be deleted!\n");
	}

	if(sigdelset(&mask, SIGSTOP) == 0){
		printf("SIGSTOP is deleted from mask!\n");
	}else{
		printf("SIGSTOP can't ba deleted!\n");
	}

	print_mask(&mask);

	return 0;
}

void print_mask (sigset_t* set){
	printf("mask: { ");
	
	for(int i = 1; i <= 64; ++i)
	{
		if(sigismember(set, i) == 1){
			printf("%d", i);
			printf(" ");
		}
	}
	
	printf("}");
	printf("\n");
}
