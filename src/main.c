#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

void processCommand(char **tokens) {
    int pid_t = fork(); // one child process here
    if (pid_t < 0) {
        printf("Could not create child process.");
        exit(1);
    }
    
    if (pid_t == 0) {
        execvp(*tokens, tokens); // execute command line
        perror("execvp failed");
        exit(EXIT_FAILURE);
    } else {
        int status;
        int pid_w = waitpid(pid_t, &status, 0);

        if (pid_w < 0) {
            printf("Wait failed: %d", WEXITSTATUS(status));
            exit(1);
        }
    }
}

char** getCommandLine(char *cmd) {
    const char *delims = " \t\n\r\v\f";
    int cmdParams = 4;
    char **tokens = malloc(cmdParams * sizeof(char*));
    if (tokens == NULL) {
        perror("malloc, reserving string list");
        exit(1);
    } 

    char **start = tokens;
    char **tmp = tokens; // want a temporary reference to the address
    int count = 0;
    while (cmd != NULL) {
        if (count == cmdParams) {
            int newCap = cmdParams * 2;
            char **increaseCmdListSize = realloc(tokens, newCap * sizeof(*tokens));
            if (increaseCmdListSize == NULL) { 
                perror("realloc");
                exit(1);
            }
            tokens = increaseCmdListSize;
            cmdParams = newCap;
        }
        *tmp = malloc(strlen(cmd) + 1);
        if (*tmp == NULL) {
            perror("malloc, reserving string");
            exit(1);
        }
        strCopy(*tmp, cmd);
        tmp++;
        count++;
        cmd = strtok(NULL, delims);
    }

    return start;
}

void freeTokens(char **token) {

}

int main() {
    FILE *stream = stdin;
    char buffer[256];

    printf("myshell> ");
    while (fgets(buffer, sizeof(buffer), stream) != NULL) {
        char *cmd = strtok(buffer, delims);
        char **tokens = getCommandLine();
        processCommand(tokens);
        freeTokens(tokens);

        printf("myshell> ");
    }

    printf("\n");
    return 0;
}