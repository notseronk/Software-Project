#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED

#include "gcode.h"
#include <windows.h>


void clearinput(void);
int shapeselection(int playerno, int count, int taken);
float sizegrid(void);
void getmove(int playerno, int board[3][3], int *col, int*row);
int checkwin(int board[3][3], int playerno);
void drawline(int winner, float gridsize);

#endif