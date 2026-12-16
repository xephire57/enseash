#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../Inc/display.h"
#include "../Inc/command.h"



void read_command_line(char* buff_command){
	int total_read_byte = read(STDIN_FILENO, buff_command, MAX_COMMAND_SIZE-1);

	if (total_read_byte == -1){
		perror("Error reading command line");
		exit(EXIT_FAILURE);
	}

	// Ctrl+D envoie le signal End Of File (EOF). Donc après Ctrl+D, la command read renvoie 0 ou ce qu'il y a dans la ligne de commande avec aucun caractère de fin contrairement à entrée qui ajoute \n
	if (total_read_byte == 0 || buff_command[total_read_byte - 1] != '\n') {
		display(CTRLD);
		display(END_PROMPT);
		exit(EXIT_SUCCESS);
	}

	buff_command[total_read_byte-1]=0;
}


void execute_command_line(char* buff_command, int* wait_status, struct timespec start){
	if (strcmp(buff_command, "exit") == 0) {
		display(END_PROMPT);
		exit(EXIT_SUCCESS);
	}

	if (strcmp(buff_command, "") == 0){
		//display_first_prompt();
		//display_second_prompt(*wait_status);
		display_third_prompt(*wait_status, start);
		return;
	}

	pid_t pid = fork();

	if (pid == -1) {
		perror("fork");
		//display_first_prompt();
		//display_second_prompt(*wait_status);
		display_third_prompt(*wait_status, start);
		return;
	}

	if (pid==0){
		execlp(buff_command, buff_command, NULL);
		display(COMMAND_NOT_FOUND);
		exit(EXIT_FAILURE);
	}

	wait(wait_status);
	//display_first_prompt();
	//display_second_prompt(*wait_status);
	display_third_prompt(*wait_status, start);
}


void command(){
	char buff_command[MAX_COMMAND_SIZE];
	int wait_status;
	struct timespec start;

	while(1){
		read_command_line(buff_command);
		clock_gettime(CLOCK_REALTIME, &start);
		execute_command_line(buff_command, &wait_status, start);
	}
}
