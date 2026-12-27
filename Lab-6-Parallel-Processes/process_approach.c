#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

// Calculate_sum performs a simple two number addition
void calculate_sum(int a , int b ,int id) {
	int total = a + b;
	printf("[Child process %d] Math : %d +%d = %d\n",id,a,b,total);
}

int main() {
	pid_t pid1,pid2,pid3;
	printf("[parent process] Forking children to perform parallel calculations ...\n\n");

	// Process 1; Calculates 10 + 5
	pid1 = fork();
	if (pid1 == -1) {
		perror("fork");
		return 1;
	}
	if (pid1 == 0) {
		calculate_sum(10,5,1);
		return 0; // child 1 finishes and exits
	}
	
	//Process 2 : Calculates 50 + 25
	pid2 = fork();
	if (pid2 == -1) {
		perror("fork");
		return 1;
	}
	if (pid2 == 0) {
		calculate_sum(50,25,2);
		return 0; //child 2 finishes and exits
	}

	// process 3 : calculates 100+ 200
	pid3 = fork();
	if (pid3 == -1) {
		perror("fork");
		return 1;
	}
	if (pid3 == 0 ) {
		calculate_sum(100,200,3);
		return 0; //Child 3 finishes and exits
	}

	// parent wait for all three children to finish their math tasks
	wait(NULL);
        wait(NULL);
        wait(NULL);

	printf("\n [Parent process] All children finished their work. Exiting. \n");
	return 0;
}
