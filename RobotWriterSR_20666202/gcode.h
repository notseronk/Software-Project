#ifndef GCODE_H_INCLUDED
#define GCODE_H_INCLUDED

#include "shapes.h"

void sendaline(char *str); //sends a line
void penup(void); //moves pen up
void pendown(void); //moves pen down
void moveto(float x, float y); //moves pen to x, y
void lineto(float x, float y); //draws line to x, y
void drawgrid(float gridsize); //draws a grid from inputted size
void drawshape(struct shape *,int column, int row, float gridsize); //draws shape from inputted grid size, column and row

#endif