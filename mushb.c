/*
 * File: mushb.c
 * Author: Tanner Pobursky
 * Assignment: Writing Your Own Shell, Part B
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define BUFFER 1024

pid_t Fork(void);
void Execvp(char *file, char *const argv[]);
pid_t Waitpid(pid_t pid, int *wstatus, int options);

void trim(char *s);

int main(void)
{
    char userInput[BUFFER];
    char *argv[128];
    char *token;
    int tokenCounter;
    int bg;

    while (1)
    {
        printf("mushb> ");
        fflush(stdout);

        if (fgets(userInput, BUFFER, stdin) == NULL) break;

        // Overflow handling
        if (strchr(userInput, '\n') == NULL) 
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) 
            {

            }
        }

        trim(userInput);

        if (userInput[0] == '\0') continue;

        // Tokenizing
        tokenCounter = 0;
        token = strtok(userInput, " \t\n");

        if (token == NULL) continue;

        while (token != NULL && tokenCounter < 127) 
        {
            argv[tokenCounter++] = token;
            token = strtok(NULL, " \t\n");
        }
        argv[tokenCounter] = NULL;

        // 'Quit' user input check
        if (strcmp(argv[0], "quit") == 0) break;

        // Check for background job
        bg = 0;
        if (tokenCounter > 0 && strcmp(argv[tokenCounter - 1], "&") == 0) 
        {
            bg = 1;
            argv[tokenCounter - 1] = NULL;
            tokenCounter--;
            argv[tokenCounter] = NULL;
        }

        if (argv[0] == NULL) continue;

        // Fork, creating the parent/child
        pid_t pid = Fork();

        if (pid == 0) 
        {
            Execvp(argv[0], argv);
        } 
        else 
        {
            if (bg) 
            {
                printf("(%d) %s", pid, argv[0]);
                for (int i = 1; argv[i] != NULL; i++) 
                {
                    printf(" %s", argv[i]);
                }
                printf(" &\n");
                fflush(stdout);
            } 
            else 
            {
                int status;
                Waitpid(pid, &status, 0);
            }
        }
    }

    return 0;
}

// Helpers
void trim(char *s)
{
    int begin = 0;
    int end = strlen(s);

    while (s[begin] && isspace((unsigned char)s[begin]))
        begin++;

    while (end > begin && isspace((unsigned char)s[end - 1]))
        end--;

    memmove(s, s + begin, end - begin);
    s[end - begin] = '\0';
}

pid_t Fork(void)
{
    pid_t result = fork();
    if (result < 0) {
        printf("fork error: %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    return result;
}

void Execvp(char *file, char *const argv[])
{
    execvp(file, argv);
    printf("exec error: %s\n", strerror(errno));
    exit(EXIT_FAILURE);
}

pid_t Waitpid(pid_t pid, int *wstatus, int options)
{
    pid_t result = waitpid(pid, wstatus, options);
    if (result == -1) {
        printf("waitpid error: %s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    return result;
}
