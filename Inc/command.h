#ifndef COMMAND_H
#define COMMAND_H

#define MAX_COMMAND_SIZE 256
#define MAX_ARG_NB 32

void read_command_line(char*);
void execute_command_line(char*, int*, struct timespec);
void execute_command_line_with_arg (char* argv[MAX_ARG_NB], int* wait_status, struct timespec start);
void command(void);

#endif

