#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include "../Inc/redirection.h"
#include "../Inc/display.h"

void redirection(char* argv[]) {
	int i = 0;

	while (argv[i] != NULL) {
		if (strcmp(argv[i], "<") == 0) {
			if (argv[i + 1] == NULL) {
				display(ERROR_REDIRECTION1);
				exit(EXIT_FAILURE);
			}
			int fd = open(argv[i + 1], O_RDONLY);
			if (fd == -1) {
				perror("open <");
				exit(EXIT_FAILURE);
			}
			dup2(fd, STDIN_FILENO);
			close(fd);

			// On fait une boucle while pour retirer les éléments de redirection et garder uniquement la commande
			int j = i;
			while (argv[j + 2] != NULL) {
				argv[j] = argv[j + 2];
				j++;
			}
			argv[j] = NULL;
		}

		else if (strcmp(argv[i], ">") == 0) {
			if (argv[i + 1] == NULL) {
				display(ERROR_REDIRECTION2);
				exit(EXIT_FAILURE);
			}
			int fd = open(argv[i + 1], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
			if (fd == -1) {
				perror("open >");
				exit(EXIT_FAILURE);
			}
			dup2(fd, STDOUT_FILENO);
			close(fd);

			int j = i;
			while (argv[j + 2] != NULL) {
				argv[j] = argv[j + 2];
				j++;
			}
			argv[j] = NULL;
		}

		else{
			i++;
		}
	}
}
