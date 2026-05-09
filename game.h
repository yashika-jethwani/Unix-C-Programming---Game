#ifndef GAME_H
#define GAME_H


#define BORDER '*'      
#define PLAYER 'P'      
#define GOAL 'G'        
#define WALL 'O'        
#define EMPTY ' '       

#define ENEMY_UP '^'    
#define ENEMY_RIGHT '>' 
#define ENEMY_DOWN 'v'  
#define ENEMY_LEFT '<'  

typedef struct
{
    int playerRow;      /* Current row position of player (0-based from map border) */
    int playerCol;      /* Current column position of player (0-based from map border) */
    char** map;         /* 2D array representing the game map */
    int rows;           /* Number of rows for playing (excluding borders) */
    int cols;           /* Number of columns for playing (excluding borders) */
    int gameOver;       /* Flag: 1 if game is finished, 0 if still playing */
    int won;            /* Flag: 1 if player won, 0 if player lost */
} GameState;

typedef struct
{
    int row;            /* Enemy's current row position */
    int col;            /* Enemy's current column position */
    char direction;     /* Enemy's facing direction (^, >, v, or <) */
} Enemy;


/* Game initialization and cleanup functions */
int init_Game(char* filename);          /* Initialize game from map file */
void runGame(void);                     /* Main game loop */
void cleanupGame(void);                 /* Free all allocated memory */

/* Display functions */
void printMap(void);                    /* This prints the latest game map */
void clearScreen(void);                 /* This clears the terminal screen */

/* Game mechanics functions */
int movePlayer(char direction);         /* Move player in specified direction */
void rotateEnemies(void);              /* Rotate all enemies 90 degrees clockwise */

/* Game condition checking functions */
int checkWinCondition(void);           /* Checks if player reached the goal */
int checkLoseCondition(void);          /* Checks if player touched an enemy */
int checkPlayerDetection(void);        /* Checks if any enemy can see the player */

void chase_Animation(int enemyIndex);   /* This is for enemy animation chasing the player */
void undo_Move(void);                   /* Undo */

#endif 
