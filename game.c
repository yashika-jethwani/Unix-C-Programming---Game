#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "random.h"
#include "terminal.h"
#include "newSleep.h"
#include "linkedlist.h"

/* Global game variables */
static GameState game;
static Enemy* enemies;
static int enemy_count;
static LinkedList* undo_list;


static int gameInitialized = 0; /* to track if game is initialized */

int init_Game(char* filename)
{
    FILE* file;
    int i, j, value;
    char directions[] = {ENEMY_UP, ENEMY_RIGHT, ENEMY_DOWN, ENEMY_LEFT};
    
    
    file = fopen(filename, "r"); /* to open file */
    if (file == NULL)
    {
        return -1;
    }
    
    
    initRandom(); /* Initializing the random number generator */
    
    
    fscanf(file, "%d %d", &game.rows, &game.cols); /* This reads map dimensions */
    
    game.map = (char**)malloc((game.rows + 2) * sizeof(char*)); /* Allocating memory to map (including borders) */
    for (i = 0; i < game.rows + 2; i++)
    {
        game.map[i] = (char*)malloc((game.cols + 2) * sizeof(char));
    }
    
    
    for (i = 0; i < game.rows + 2; i++) /* Initializing borders */
    {
        for (j = 0; j < game.cols + 2; j++)
        {
            if (i == 0 || i == game.rows + 1 || j == 0 || j == game.cols + 1)
            {
                game.map[i][j] = BORDER;
            }
            else
            {
                game.map[i][j] = EMPTY;
            }
        }
    }
    
    enemy_count = 0; /* Counting enemies first */
    for (i = 1; i <= game.rows; i++)
    {
        for (j = 1; j <= game.cols; j++)
        {
            fscanf(file, "%d", &value);
            if (value == 4)
            {
                enemy_count++;
            }
        }
    }
    
    enemies = (Enemy*)malloc(enemy_count * sizeof(Enemy)); /* Allocating memory for enemies */
    
    fseek(file, 0, SEEK_SET); /* Reseting file position */
    fscanf(file, "%d %d", &game.rows, &game.cols);
    
    enemy_count = 0; /* Read map content */
    for (i = 1; i <= game.rows; i++)
    {
        for (j = 1; j <= game.cols; j++)
        {
            fscanf(file, "%d", &value);
            switch (value)
            {
                case 0:
                    game.map[i][j] = EMPTY;
                    break;
                case 1:
                    game.map[i][j] = PLAYER;
                    game.playerRow = i;
                    game.playerCol = j;
                    break;
                case 2:
                    game.map[i][j] = GOAL;
                    break;
                case 3:
                    game.map[i][j] = WALL;
                    break;
                case 4:
                    enemies[enemy_count].row = i;
                    enemies[enemy_count].col = j;
                    enemies[enemy_count].direction = directions[random_UCP(0, 3)];
                    game.map[i][j] = enemies[enemy_count].direction;
                    enemy_count++;
                    break;
            }
        }
    }
    
    fclose(file);
    
    game.gameOver = 0; /* Initializing game state */
    game.won = 0;
    
    undo_list = create_List(); /* Initializing undo list */
    
    gameInitialized = 1; /* Marking the game as it is initialized */
    
    return 0;
}

void runGame(void)
{
    char input;
    
    disableBuffer();
    
    while (!game.gameOver)
    {
        clearScreen();
        printMap();
        
        printf("Use W:move up, A:move left, S:move down, D:move right to move, U to undo: ");
        scanf(" %c", &input);
        
        switch (input)
        {
            case 'w':
            case 's':
            case 'a':
            case 'd':
                if (movePlayer(input))
                {
                    if (checkWinCondition())
                    {
                        game.gameOver = 1;
                        game.won = 1;
                    }
                    else
                    {
                        rotateEnemies();
                        if (checkPlayerDetection())
                        {
                            game.gameOver = 1;
                            game.won = 0;
                        }
                        else if (checkLoseCondition())
                        {
                            game.gameOver = 1;
                            game.won = 0;
                        }
                    }
                }
                else
                {
                    rotateEnemies();
                }
                break;
            case 'u':
                undo_Move();
                break;
            default:
                printf("Invalid key!\n");
                break;
        }
    }
    
    clearScreen();
    printMap();
    
    if (game.won)
    {
        printf("You win!\n");
    }
    else
    {
        printf("You lose!\n");
    }
    
    enableBuffer();
}

void printMap(void)
{
    int i, j;
    
    for (i = 0; i < game.rows + 2; i++)
    {
        for (j = 0; j < game.cols + 2; j++)
        {
            printf("%c", game.map[i][j]);
        }
        printf("\n");
    }
}

void clearScreen(void) /* This function will clear the screen*/
{
    static int firstTime = 1;
    if (firstTime)
    {
        system("clear");     
        firstTime = 0;
    }

    system("tput cup 0 0");  
}

int movePlayer(char direction)
{
    int newRow = game.playerRow;
    int newCol = game.playerCol;
    GameState* state;
    int moved = 0;
    
    switch (direction) /* Calculating new position */
    {
        case 'w':
            newRow--;
            break;
        case 's':
            newRow++;
            break;
        case 'a':
            newCol--;
            break;
        case 'd':
            newCol++;
            break;
    }
    
    
    state = (GameState*)malloc(sizeof(GameState)); /* Saving the latest state before moving next step */
    state->playerRow = game.playerRow;
    state->playerCol = game.playerCol;
    insert_First(undo_list, state);
    
    
    if (game.map[newRow][newCol] != WALL && game.map[newRow][newCol] != BORDER) /* Checking if move is valid */
    {
        /* Check if moving to goal BEFORE updating the map */
        int movingToGoal = (game.map[newRow][newCol] == GOAL);
        
        game.map[game.playerRow][game.playerCol] = EMPTY; /* Updating the position of player */
        game.playerRow = newRow;
        game.playerCol = newCol;
        
        
        if (movingToGoal)
        {
            game.won = 1;  /* Set win condition immediately */
        }
        
        game.map[game.playerRow][game.playerCol] = PLAYER;
        moved = 1;
    }
    
    return moved;
}

void rotateEnemies(void)
{
    int i;
    char newDirection;
    
    for (i = 0; i < enemy_count; i++)
    {
        switch (enemies[i].direction) /* Rotating 90 degrees clockwise */
        {
            case ENEMY_UP:
                newDirection = ENEMY_RIGHT;
                break;
            case ENEMY_RIGHT:
                newDirection = ENEMY_DOWN;
                break;
            case ENEMY_DOWN:
                newDirection = ENEMY_LEFT;
                break;
            case ENEMY_LEFT:
                newDirection = ENEMY_UP;
                break;
        }
        
        enemies[i].direction = newDirection;
        game.map[enemies[i].row][enemies[i].col] = newDirection;
    }
}

int checkWinCondition(void)
{
    return game.won;
}

int checkLoseCondition(void)
{
    int i;
    
    for (i = 0; i < enemy_count; i++)
    {
        if (enemies[i].row == game.playerRow && enemies[i].col == game.playerCol)
        {
            return 1;
        }
    }
    
    return 0;
}

int checkPlayerDetection(void)
{
    int i, row, col;
    int detected = 0;
    int detectedEnemyIndex = -1;
    
    for (i = 0; i < enemy_count && !detected; i++)
    {
        int can_See = 0;
        
        switch (enemies[i].direction) /* This checks if player is in line of sight */
        {
            case ENEMY_UP:
                if (enemies[i].col == game.playerCol && enemies[i].row > game.playerRow)
                {
                    can_See = 1;
                    
                    for (row = enemies[i].row - 1; row > game.playerRow; row--) /* This checks for walls between enemy and player */
                    {
                        if (game.map[row][game.playerCol] == WALL)
                        {
                            can_See = 0;
                            break;
                        }
                    }
                }
                break;
            case ENEMY_DOWN:
                if (enemies[i].col == game.playerCol && enemies[i].row < game.playerRow)
                {
                    can_See = 1;
                    for (row = enemies[i].row + 1; row < game.playerRow; row++)
                    {
                        if (game.map[row][game.playerCol] == WALL)
                        {
                            can_See = 0;
                            break;
                        }
                    }
                }
                break;
            case ENEMY_LEFT:
                if (enemies[i].row == game.playerRow && enemies[i].col > game.playerCol)
                {
                    can_See = 1;
                    for (col = enemies[i].col - 1; col > game.playerCol; col--)
                    {
                        if (game.map[game.playerRow][col] == WALL)
                        {
                            can_See = 0;
                            break;
                        }
                    }
                }
                break;
            case ENEMY_RIGHT:
                if (enemies[i].row == game.playerRow && enemies[i].col < game.playerCol)
                {
                    can_See = 1;
                    for (col = enemies[i].col + 1; col < game.playerCol; col++)
                    {
                        if (game.map[game.playerRow][col] == WALL)
                        {
                            can_See = 0;
                            break;
                        }
                    }
                }
                break;
        }
        
        if (can_See)
        {
            detected = 1;
            detectedEnemyIndex = i;
        }
    }
    
    if (detected)
    {
        chase_Animation(detectedEnemyIndex);
    }
    
    return detected;
}

void chase_Animation(int enemyIndex)
{
    int enemyRow = enemies[enemyIndex].row;
    int enemyCol = enemies[enemyIndex].col;
    
    while (enemyRow != game.playerRow || enemyCol != game.playerCol)
    {
        game.map[enemyRow][enemyCol] = EMPTY; /* Clearing enemy's current position */
        
        if (enemyRow < game.playerRow) /* Moving the enemy towards player */
        {
            enemyRow++;
        }
        else if (enemyRow > game.playerRow)
        {
            enemyRow--;
        }
        
        if (enemyCol < game.playerCol)
        {
            enemyCol++;
        }
        else if (enemyCol > game.playerCol)
        {
            enemyCol--;
        }
        
        
        game.map[enemyRow][enemyCol] = enemies[enemyIndex].direction; /* Updating enemy position */
        
        
        clearScreen(); /* Updating the map and sleep */
        printMap();
        newSleep(0.5);
    }
}

void undo_Move(void)
{
    GameState* state;
    int i;
    
    if (!is_Empty(undo_list))
    {
        state = (GameState*)remove_First(undo_list);
        
        game.map[game.playerRow][game.playerCol] = EMPTY; /* To restore player position */
        game.playerRow = state->playerRow;
        game.playerCol = state->playerCol;
        game.map[game.playerRow][game.playerCol] = PLAYER;
        
        
        game.won = 0;
        
        
        for (i = 0; i < enemy_count; i++) /* To rotate enemies counter-clockwise */
        {
            switch (enemies[i].direction)
            {
                case ENEMY_UP:
                    enemies[i].direction = ENEMY_LEFT;
                    break;
                case ENEMY_RIGHT:
                    enemies[i].direction = ENEMY_UP;
                    break;
                case ENEMY_DOWN:
                    enemies[i].direction = ENEMY_RIGHT;
                    break;
                case ENEMY_LEFT:
                    enemies[i].direction = ENEMY_DOWN;
                    break;
            }
            game.map[enemies[i].row][enemies[i].col] = enemies[i].direction;
        }
        
        free(state);
    }
}

void cleanupGame(void)
{
    int i;
    
    if (!gameInitialized) /* This only cleans up if game was already initialized */
    {
        return;
    }
    
    if (game.map != NULL) /* Freeing map memory */
    {
        for (i = 0; i < game.rows + 2; i++)
        {
            if (game.map[i] != NULL)
            {
                free(game.map[i]);
                game.map[i] = NULL;
            }
        }
        free(game.map);
        game.map = NULL;
    }
    
    if (enemies != NULL) /* Freeing enemies array */
    {
        free(enemies);
        enemies = NULL;
    }
    
    if (undo_list != NULL) /* Freeing undo list */
    {
        free_List(undo_list);
        undo_list = NULL;
    }
    
    gameInitialized = 0; /* Marking it  as cleaned up */
}