#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
#include "../Inc/display.h"

void display_welcome_prompt(){
	write(STDOUT_FILENO, WELCOME_PROMPT, strlen(WELCOME_PROMPT));
	write(STDOUT_FILENO, FIRST_PROMPT, strlen(FIRST_PROMPT));
}

void display_first_prompt(){
	write(STDOUT_FILENO, FIRST_PROMPT, strlen(FIRST_PROMPT));
}

void display_second_prompt(int wait_status){
	char prompt[MAX_PROMPT_SIZE] = FIRST_PROMPT;

	//On vérifie le code de fin d'éxécution du fils pour vérifier s'il s'est terminé ou s'il a été interrompu
	if (WIFEXITED(wait_status)){
		snprintf(prompt, sizeof(prompt), EXIT_PROMPT_FORMAT, WEXITSTATUS(wait_status));
	}
	else if (WIFSIGNALED(wait_status)){
		snprintf(prompt, sizeof(prompt), SIGNAL_PROMPT_FORMAT, WTERMSIG(wait_status));
	}
	display(prompt);
}

void display_third_prompt(int wait_status, struct timespec start){
        struct timespec end;
	clock_gettime(CLOCK_REALTIME, &end);

	double time = (end.tv_sec - start.tv_sec)*1000.0 + (end.tv_nsec - start.tv_nsec)/1000000.0;

	char prompt[MAX_PROMPT_SIZE2] = FIRST_PROMPT;

	//On vérifie le code de fin d'éxécution du fils pour vérifier s'il s'est terminé ou s'il a été interrompu
	if (WIFEXITED(wait_status)){
                snprintf(prompt, sizeof(prompt), EXIT_PROMPT_FORMAT2, WEXITSTATUS(wait_status), time);
        }
        else if (WIFSIGNALED(wait_status)){
                snprintf(prompt, sizeof(prompt), SIGNAL_PROMPT_FORMAT2, WTERMSIG(wait_status), time);
        }
        display(prompt);
}


void display(char* command){
	write(STDOUT_FILENO, command, strlen(command));
}
