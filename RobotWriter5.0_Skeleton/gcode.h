#ifndef GCODE_H_INCLUDED
#define GCODE_H_INCLUDED

#include "shapes.h"

void sendaline(char *str);
void penup(void);
void pendown(void);
void moveto(float x, float y);
void lineto(float x, float y);
void drawgrid(float gridsize);
void drawshape(struct shape *,int column, int row, float gridsize);

#endif