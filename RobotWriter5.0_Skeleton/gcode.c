#include<stdio.h>
#include"gcode.h"
#include "serial.h"

int pen_is_down = 0; //tracks the pen: 0 = up, 1 = down. Starts up because the start-up commands send S0

void sendaline(char *str){
PrintBuffer(str);
WaitForReply();
}

void penup(void){
    if (pen_is_down){ //only send S0 if the pen is currently down
        sendaline("S0\n");
        pen_is_down = 0;
    }
}

void pendown(void){
    if (pen_is_down==0){ //only send S1000 if the pen is currently up
        sendaline("S1000\n");
        pen_is_down = 1;
    }
}

void moveto(float x,float y){
char line[50];
penup();
sprintf(line, "G0 X%.3f Y%.3f\n", x,y);
sendaline(line);
}

void lineto(float x,float y){
char line[50];
pendown();
sprintf(line, "G1 X%.3f Y%.3f\n", x,y);
sendaline(line);
}

void drawgrid(float gridsize){
float cellsize=gridsize/3;
moveto(cellsize,0);
lineto(cellsize,-gridsize);
moveto(cellsize*2,-gridsize);
lineto(cellsize*2,0);
moveto(gridsize,-cellsize);
lineto(0,-cellsize);
moveto(0,-cellsize*2);
lineto(gridsize,-cellsize*2);
moveto(0,0);
}

void drawshape(struct shape *,int column, int row, float gridsize){


    
}
