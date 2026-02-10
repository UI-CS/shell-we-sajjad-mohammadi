#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <readline/readline.h>
#include "shell.h"
#include <signal.h>
#include "history.c"

int should_run=1;

void sigchld_handler(int sig) {
    pid_t pid;
    int status;
    
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status)) {
            printf("[%d] Done\n", pid);
        } else if (WIFSIGNALED(status)) {
            printf("[%d] Terminated by signal %d\n", pid, WTERMSIG(status));
        }
        fflush(stdout);
    }
}

int main() {
    char **command;
    char *input;
    pid_t child_pid;
    int stat_loc;
    int background = 0;
    init_history();

    signal(SIGCHLD, sigchld_handler);

    while (should_run) {
        input = readline("unixsh> ");
        fflush(stdout);

        if (input == NULL) {
            printf("\n");
            continue;
        }

        if (strlen(input) == 0 ) {
            free(input);
            continue;
        }
        add_to_history(input);
        if (strcmp(input, "!!") == 0) {
                input = get_command(1);
                if (input == NULL){
                    printf("History is empty!!");
                }
                if (strcmp(input, "!!") == 0){
                    printf("!!");
                }
                char *ch = strtok( input,"");
                //TODO...
                //if (strcmp(&ch[0], "!") == 0 && str(&ch[0]){
                //printf("%c", );
                //}
                //continue;
            }

        command = parse_input(input);

        // Find if there's a pipe '|' and where it is
        int pipe_index = -1;
        for (int i = 0; command[i] != NULL; i++) {
            if (strcmp(command[i], "|") == 0) {
                pipe_index = i;
                break;
            }
        }

        int argc = 0;
        while (command[argc] != NULL) {
            argc++;
        }
        // detect '&'
        if (argc > 1 && strcmp(command[argc - 1], "&") == 0) {
            command[argc - 1] = NULL; // Remove '&' from arguments
            background = 1;
        }else {
            background = 0;
        }

        if (pipe_index != -1) {
            // Handle the pipe case with two commands
            // Split into cmd1 before | and cmd2 after |
            command[pipe_index] = NULL;  // Null out the | to end cmd1
            char **cmd1 = command;       // cmd1 starts from beginning
            char **cmd2 = &command[pipe_index + 1];  // cmd2 starts right after

            // Create the pipe
            int pipefd[2];
            if (pipe(pipefd) < 0) {
                perror("pipe failed");
                free(input);
                free(command);
                continue;
            }

            // Fork first child for cmd1 (writes to pipe)
            pid_t pid1 = fork();
            if (pid1 < 0) {
                perror("Fork failed");
                continue;
            }
            if (pid1 == 0) {
                // In child1: send output to pipe instead of screen
                dup2(pipefd[1], STDOUT_FILENO);  // STDOUT now goes to pipe write end
                close(pipefd[0]);  // Don't need read end
                close(pipefd[1]);  // Close after dup

                // Check if cmd1 is built-in, run it instead of exec
                if (built_in(cmd1)) {
                    exit(0);  // Done, exit child
                } else {
                    if (execvp(cmd1[0], cmd1) == 0){
                        printf("Command not found: %s\n", cmd1[0]);
                        exit(1);
                    };
                }
            }

            // Fork second child for cmd2 (reads from pipe)
            pid_t pid2 = fork();
            if (pid2 < 0) {
                perror("Fork failed");
                continue;
            }
            if (pid2 == 0) {
                // In child2: get input from pipe instead of keyboard
                dup2(pipefd[0], STDIN_FILENO);  // STDIN now comes from pipe read end
                close(pipefd[0]);  // Close after dup
                close(pipefd[1]);  // Don't need write end

                // Check if cmd2 is built-in, run it instead of exec
                if (built_in(cmd2)) {
                    exit(0);
                } else {
                    if(execvp(cmd2[0], cmd2) == -1){
                        printf("Command not found: %s\n", cmd2[0]);
                        exit(1);
                    };

                }
            }

            close(pipefd[0]);
            close(pipefd[1]);

            if (!background) {
                waitpid(pid1, &stat_loc, WUNTRACED);
                waitpid(pid2, &stat_loc, WUNTRACED);
            } else {
                printf("[%d][%d] %s | %s running in background\n", pid1, pid2, cmd1[0], cmd2[0]);
                fflush(stdout);
            }

        }else{

            if (built_in(command)) {
                free(input);
                free(command);
                continue;
            }

            child_pid = fork();
            if (child_pid < 0) {
                perror("Fork failed");
                continue;
            }
            if (child_pid == 0) {
                /* Never returns if the call is successful */
                if(execvp(command[0], command) == -1){
                    printf("Command not found: %s\n", command[0]);
                    exit(1);
                };
            } else {
                if (!background) {
                    waitpid(child_pid, &stat_loc, WUNTRACED);
                } else {
                    printf("[%d] %s running in background\n", child_pid, command[0]);
                    fflush(stdout);
                }
            }
        }


        free(input);
        free(command);
    }

    return 0;
}

