#ifndef GET_INPUT_H
#define GET_INPUT_H

extern int should_run;

char **parse_input(char *input);
int built_in(char **command);
void init_history(void);
void add_to_history(char *command);
char *get_command(int n);
#endif
