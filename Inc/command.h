#ifndef COMMAND_H
#define COMMAND_H

#define MAX_COMMAND_SIZE 256

void read_command_line(char*);
void execute_command_line(char*, int*, struct timespec);
void command(void);

#endif

