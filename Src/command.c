#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../Inc/display.h"
#include "../Inc/command.h"
#include "../Inc/redirection.h"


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

	// On retire le dernier caractère de la chaîne de caractère de la commande : le \n apparau lorsque l'on presse entrée
	buff_command[total_read_byte-1]=0;
}


void execute_command_line(char* buff_command, int* wait_status, struct timespec start){
	if (strcmp(buff_command, "exit") == 0) {
		display(END_PROMPT);
		exit(EXIT_SUCCESS);
	}

	if (strcmp(buff_command, "") == 0){
		/*display_first_prompt();
		display_second_prompt(*wait_status);*/
		display_third_prompt(*wait_status, start);
		return;
	}

	pid_t pid = fork();

	if (pid == -1) {
		perror("fork");
		/*display_first_prompt();
		display_second_prompt(*wait_status);*/
		display_third_prompt(*wait_status, start);
		return;
	}

	// On exécute seulement la commande dans le fils
	if (pid==0){
		execlp(buff_command, buff_command, NULL);
		display(COMMAND_NOT_FOUND);
		exit(EXIT_FAILURE);
	}

	wait(wait_status);
	/*display_first_prompt();
	display_second_prompt(*wait_status);*/
	display_third_prompt(*wait_status, start);
}

void execute_command_line_with_arg (char* argv[MAX_ARG_NB], int* wait_status, struct timespec start){
        if (argv[0] == NULL){
                display_third_prompt(*wait_status, start);
                return;
        }


	if (strcmp(argv[0], "exit") == 0) {
		display(END_PROMPT);
		exit(EXIT_SUCCESS);
	}

	pid_t pid = fork();

	if (pid == -1) {
		perror("fork");
		display_third_prompt(*wait_status, start);
		return;
	}

	// on exécute seulement la commande dans le fils
	if (pid==0){
		redirection(argv);

		// On vérifie que la commande ne soit pas vide après avoir utilisé et donc retiré les éléments nécessaire à la redirection
		if (argv[0] == NULL) {
			exit(EXIT_SUCCESS);
		}

		execvp(argv[0], argv);
		display(COMMAND_NOT_FOUND);
		exit(EXIT_FAILURE);
	}

	wait(wait_status);
	display_third_prompt(*wait_status, start);
}

void command(){
	char buff_command[MAX_COMMAND_SIZE];
	int wait_status;
	struct timespec start;
	char*  argv[MAX_ARG_NB];
	int i =0;

	while(1){
		read_command_line(buff_command);
		clock_gettime(CLOCK_REALTIME, &start);
		/*execute_command_line(buff_command, &wait_status, start);*/
		char* token = strtok(buff_command, " ");

		while (token != NULL){
			argv[i] = token;
			i++;
			token = strtok(NULL, " ");
		}

		argv[i] = NULL;
		i = 0;
		execute_command_line_with_arg(argv, &wait_status, start);
	}
}
