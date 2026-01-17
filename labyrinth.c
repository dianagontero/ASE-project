#include "labyrinth.h"

int labyrinth[ROWS][COLS];

void initialize_labyrinth(){
		int i,j;
		for (i = 0; i < ROWS; i++) {
				for (j = 0; j < COLS; j++) {
						//if (/* condition for walls */) {
						//		labyrinth[i][j] = WALL;
						//} else {
								labyrinth[i][j] = STANDARD_PILL;
						//}
				}
		}
		// Place random Power Pills
		for (i = 0; i < 6; i++) {
				int x = rand() % ROWS;
				int y = rand() % COLS;
				if (labyrinth[x][y] == STANDARD_PILL) {
						labyrinth[x][y] = POWER_PILL;
				}
		}
}