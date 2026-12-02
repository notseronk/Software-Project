#include <stdio.h>
#include "gcode.h"
#include "shapes.h"
#include "serial.h"
#include <windows.h>

int pen_is_down = 0; // tracks the pen: 0 = up, 1 = down. Starts up because the start-up commands send S0

void sendaline(char *str)
{
    PrintBuffer(str); // sends character string to serial
    WaitForReply();   // waits for controller to respond
    Sleep(100);
}

void penup(void)
{
    if (pen_is_down)
    {                      // only send S0 if the pen is currently down
        sendaline("S0\n"); // send gcode to put pen up
        pen_is_down = 0;   // set pen state to up
    }
}

void pendown(void)
{
    if (pen_is_down == 0)
    {                         // only send S1000 if the pen is currently up
        sendaline("S1000\n"); // send gcode to put pen down
        pen_is_down = 1;      // set pen state to down
    }
}

void moveto(float x, float y)
{
    char line[50];                           // define a character size 50 to write x and y floats to
    penup();                                 // puts the pen up
    sprintf(line, "G0 X%.3f Y%.3f\n", x, y); // writes x and y floats to string
    sendaline(line);                         // outputs string to serial
}

void lineto(float x, float y)
{
    char line[50];                           // define a character size 50 to write x and y floats to
    pendown();                               // puts the pen down
    sprintf(line, "G1 X%.3f Y%.3f\n", x, y); // writes x and y floats to string
    sendaline(line);                         // outputs string to serial
}

void drawgrid(float gridsize)
{
    float cellsize = gridsize / 3; // define grid division size
    moveto(cellsize, 0);           // draws grid with as little pen movement as possible
    lineto(cellsize, -gridsize);
    moveto(cellsize * 2, -gridsize);
    lineto(cellsize * 2, 0);
    moveto(gridsize, -cellsize);
    lineto(0, -cellsize);
    moveto(0, -cellsize * 2);
    lineto(gridsize, -cellsize * 2);
}

void drawshape(struct shape *shapes, int column, int row, float gridsize)
{
    float cellsize = gridsize / 3;
    float scale = (cellsize - 4) / 16;                     // scaled down so it meets 2mm clearance and 1 unit from 16
    float xposleft = ((column - 1) * cellsize);            // furthest side left from a column defined for columns 1,2 and 3
    float yposbottom = (-gridsize + (row - 1) * cellsize); // furthest side down from a row defined for rows 1,2 and 3

    moveto(xposleft + 2, yposbottom + 2); // starts at the bottom left corner for square and right angled triangle as they dont center, adds 2mm clearance from bottom and left edges

    for (int j = 0; j < (*shapes).no_of_pts; j++)
    { // for each gcode point on the shape

        float x = xposleft + 2 + (*shapes).points[j].x * scale;   // read each x position from shape struct and scale it, offsets each read point by 2 so it follows clearance requirements
        float y = yposbottom + 2 + (*shapes).points[j].y * scale; // read each y position from shape struct and scale it, offsets each read point by 2 so it follows clearance requirements

        if (((*shapes).points[j].pen) == 0)
        {                 // if a shapes gcode has pen set to zero...
            moveto(x, y); // only move
        }

        else
        {
            lineto(x, y); // otherwise (when it =1) put the pen down and draw
        }
    }
}
