#ifndef DISPLAY_H
#define DISPLAY_H

#define WELCOME_PROMPT "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define FIRST_PROMPT "enseash % "
#define END_PROMPT "Bye Bye...\n"
#define COMMAND_NOT_FOUND "command not found\n"
#define CTRLD "\nCTRL+D detected. Closing shell\n"
#define EXIT_PROMPT_FORMAT "enseash [exit:%d] %% "
#define SIGNAL_PROMPT_FORMAT "enseash [sign:%d] %% "
#define MAX_PROMPT_SIZE 32
#define EXIT_PROMPT_FORMAT2 "enseash [exit:%d | %.2lfms] %% "
#define SIGNAL_PROMPT_FORMAT2 "enseash [sign:%d | %.2lfms] %% "
#define MAX_PROMPT_SIZE2 64
#define ERROR_REDIRECTION1 "Syntax error: expected file after <\n"
#define ERROR_REDIRECTION2 "Syntax error: expected file after >\n"

void display_welcome_prompt(void);
void display_first_prompt(void);
void display_second_prompt(int);
void display_third_prompt(int, struct timespec);
void display(char*);

#endif
