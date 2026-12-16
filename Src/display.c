#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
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

	if (WIFEXITED(wait_status)){
		snprintf(prompt, sizeof(prompt), EXIT_PROMPT_FORMAT, WEXITSTATUS(wait_status));
	}
	else if (WIFSIGNALED(wait_status)){
		snprintf(prompt, sizeof(prompt), SIGNAL_PROMPT_FORMAT, WTERMSIG(wait_status));
	}
	display(prompt);
}

void display(char* command){
	write(STDOUT_FILENO, command, strlen(command));
}
