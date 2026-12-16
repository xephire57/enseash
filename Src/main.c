#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../Inc/display.h"
#include "../Inc/command.h"

int main(){
	display_welcome_prompt();
	command();
	//faudra utiliser strtok pour commande complexe

	return EXIT_SUCCESS;
}

