/*
shell.c 

This file is the main interface, it let's you use all the functions we were implmenting acorss
the diff files.

the current supported commands are the following:
 - exit, which leaves the shell 
 - help, which prints existing commands 
 - run, runs chosen program

if a non existing command is written into the terminal then a string saying unknown command will print.


*/
#include "mmu.h"
#include <stdio.h>
#include <string.h>


#define MAX_LINE 100

int main(void){

    char line[MAX_LINE]; // set max size for command line input 

    // While true to stay in terminal, exit with command "exit".
    while (1){
        printf("> "); // the thing in terminals
        fflush(stdout);

        // Read line (user input) and save as "line"
        if(fgets(line, sizeof(line), stdin) == NULL)
            break;

        // Get first word and auto assign to cmd, and second word to arg, ignore rest
        char *cmd = strtok(line, " \n");
        char *arg = strtok(NULL, " \n");

        // pressed enter with no input
        if(cmd == NULL)
            continue;
        
        // exit command
        else if(strcmp(cmd, "exit") == 0)
            break;

        // help command 
        else if(strcmp(cmd, "help") == 0)
            printf("commands: run, help, mem, exit\n");

        // run command 
        else if(strcmp(cmd, "run") == 0){
            if(arg == NULL)
                printf("could not find %s\n", arg);
            else
                printf("running %s\n", arg);
        }

        else if(strcmp(cmd, "mem") == 0){
            mmu_print_stats();
        }

        // input is a command that is not supported
        else
            printf("non existant command %s\n", cmd);

    }

    return 0;
}
