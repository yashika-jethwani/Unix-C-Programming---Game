/* This is the main file which handle the main workflow of the program*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include "game.h"
#include "terminal.h"

void signalHandler(int signum) /* Signal handler used for cleanup */
{
    printf("\n\nCleaning up everything and exiting...\n");
    cleanupGame();
    enableBuffer(); /* this make sures that terminal is restored */
    exit(0);
}

int main(int argc, char* argv[])
{
    signal(SIGINT, signalHandler); /* signal handler set up for clean exit */
    
    /* This verifies that we have exactly one argument (the map filename) and also argc includes the program name, so we need exactly 2 arguments total */
    if (argc != 2)
    {
        printf("Usage: %s <map_file>\n", argv[0]);
        printf("Example: %s map.txt\n", argv[0]);
        return 1; /* this returns error code */
    }
    
    /* to run the game, initializing with the provided map file */
    if (init_Game(argv[1]) == 0) 
    {
        runGame(); /* if successful initialization of game - start the main game loop */
        
        cleanupGame(); /* This cleans up all allocated memory before exiting */
    }
    else
    {
        printf("Error - issue in opening the file  '%s'\n", argv[1]); /* If game initialization failed  */
        printf("Check that the file exists and is readable.\n");
        return 1; 
    }
    
    return 0;
}