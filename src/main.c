#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    FILE *stream = stdin;
    char buffer[256];
    const char *delims = " \t\n\r\v\f";

    printf("myshell> ");
    while (fgets(buffer, sizeof(buffer), stream) != NULL) {
        char *token = strtok(buffer, delims);

        char *tokens[10];
        
        int i = 0;
        while (token != NULL) {
            tokens[i++] = token;
            token = strtok(NULL, delims);
        }

        int pid_t = fork(); // one child process here
        if (pid_t < 0) {
            printf("Could not create child process.");
            exit(1);
        }
        
        if (pid_t == 0) {
            execvp(tokens[0], tokens);
            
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
        printf("myshell> ");
    }

    printf("\n");
    return 0;
}