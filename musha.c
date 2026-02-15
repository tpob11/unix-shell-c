/*

File: musha.c
Author: Tanner Pobursky
Assignment: Writing Your Own Shell, Part A

*/

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER 1024

void trim(char *s);


int main(void)
{

    char userInput[BUFFER];

    while (1)
    {   
        printf("musha> ");
        fflush(stdout);

        if (fgets(userInput, BUFFER, stdin) == NULL) break;

        if (strchr(userInput, '\n') == NULL)
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
            {
                
            }
        }

        trim(userInput);
        
        if (userInput[0] == '\0') continue;

        if (strcmp(userInput, "quit") == 0)
        {
            break;
        }
        else 
        {
            printf("I don't yet know how to %s\n", userInput);
        }

    }

    return 0;
}

void trim(char *s)
{
    int begin = 0;
    int end = strlen(s);

    while (s[begin] && isspace((unsigned char)s[begin])) 
    {
        begin++;
    }

    while (end > begin && isspace((unsigned char)s[end - 1])) 
    {
        end--;
    }

    memmove(s, s + begin, end - begin);
    s[end - begin] = '\0';
}


