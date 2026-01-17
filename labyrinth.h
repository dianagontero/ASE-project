#define ROWS 20
#define COLS 15
#define STANDARD_PILL 10
#define POWER_PILL 50
#define EMPTY 0
#define WALL -1

#include "LPC17xx.h"
#include "GLCD/GLCD.h" 
#include "TouchPanel/TouchPanel.h"
#include "timer/timer.h"

#define MAX_LIVES 5
#define START_TIMER 60

typedef struct {
    int x;
    int y;
    int direction;
} Pacman;

void initialize_labyrinth();
void draw_labyrinth();
void move_pacman();
void check_collision();
void update_score_and_lives();
void toggle_pause();
void game_over_screen();
void victory_screen();
void countdown_timer();