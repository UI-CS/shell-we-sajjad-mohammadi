#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_HISTORY 100

// Static variables for history management
static char *history[MAX_HISTORY];
static int history_count = 0;
static int history_index = 0;

void init_history(void) {
    // Initialize history array
    for (int i = 0; i < MAX_HISTORY; i++) {
        history[i] = NULL;
    }
    history_count = 0;
    history_index = 0;
}

void add_to_history(char *command) {
    // Skip empty commands or whitespace-only commands
    if (command == NULL || strlen(command) == 0) {
        return;
    }
    
    // Skip '!!' commands to avoid infinite recursion
    if (strcmp(command, "!!") == 0) {
        return;
    }
    
    // Allocate memory for new history entry
    char *entry = strdup(command);
    if (entry == NULL) {
        return; // Memory allocation failed
    }
    
    // Add to history
    if (history_count < MAX_HISTORY) {
        // History not full yet
        if (history[history_count] != NULL) {
            free(history[history_count]);
        }
        history[history_count] = entry;
        history_count++;
    } else {
        // History is full, shift entries
        free(history[0]);
        for (int i = 0; i < MAX_HISTORY - 1; i++) {
            history[i] = history[i + 1];
        }
        history[MAX_HISTORY - 1] = entry;
    }
}

char *get_command(int n) {
    if (history_count == 0) {
        return NULL; // No commands in history
    }
    
    return history[history_count - n];
}
