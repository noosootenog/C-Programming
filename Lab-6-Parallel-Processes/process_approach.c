#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

// Calculate_sum performs a sumple two number addition
void calculate_sum(int a , int b ,int id) {
	int total = a + b;
	printf("[CHild process %d] Math : %d +%d = %d\n",id,a,b,total);
}

int main() {
	pid_t pid1,pid2,pid3;
	printf("[parent process] Forking chidren to perform parallen calculations ...\n\n");

	// Process 1; Calculates 10 + 5
	pid1 = fork();
	if (pid1 == 0) {
		calculate_sum(10,5,1);
		return 0; // child 1 finishses and exits
	}
	
	//Process 2 : Calculates 50 + 25
	pid2 = fork();
	if (pid2 == 0) {
		calculate_sum(50,25,2);
		return 0; //child 2 finishes and exits
	}

	// process 3 : calculates 100+ 200
	pid3 = fork();
	if (pid3 == 0 ) {
		calculate_sum(100,200,3);
		return 0; //Child 3 finsihes and exits
	}

	// parent wait for al three childern to finish their math tasks
	wait(NULL);
        wait(NULL);
        wait(NULL);

	printf("\n [Parent process] All childern finshed their work. Exiting. \n");
	return 0;
}
