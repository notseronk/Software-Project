#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "gcode.h"
#include <windows.h>

void clearinput(void)
{
    int c;
    c = getchar(); // removes character from input buffer
    while (c != '\n' && c != EOF)
    {                  // loops until input buffer character is newline and end of line
        c = getchar(); // repeats getchar until so...
    }
    // while input c is not \n (enter) and doesnt end input
}

int shapeselection(int playerno, int count, int taken)
{

    int choice = 0; // sets the condition so its invalid and the loop starts
    while (choice <= 0 || choice > count || choice == taken + 1)
    {                                                                        // while any of these invalid conditions are true..
        printf("player %1d, select a shape (from 1-%d)\n", playerno, count); // prompt the user

        if (scanf("%d", &choice) != 1)
        { // if characters are typed into scanf
            printf("invalid choice!\n");
            choice = 0;
        }

        else if (choice <= 0 || choice > count)
        { // if choice is less than/equal to 0 or if its outside shape count
            printf("invalid shape!, choose a number from 1-%d\n", count);
        }

        else if (choice == taken + 1)
        { // if choice has already been taken
            printf("shape has been taken, try again!\n");
        }

        clearinput();
    }

    return choice - 1; // return the shape value
}

float sizegrid(void)
{
    int gridsize = 0;
    while (gridsize < 30 || gridsize > 100)
    {

        printf("pick a gridsize between 30-100mm\n");

        if (scanf("%d", &gridsize) != 1)
        { // if characters are typed into scanf
            printf("invalid choice!\n");
            gridsize = 0;
        }

        else if (gridsize < 30 || gridsize > 100)
        {
            printf("invalid sizing!, choose between 30-100mm\n");
        }
        clearinput();
    }

    return (gridsize);
}

void getmove(int playerno, int board[3][3], int *col, int *row)
{
    int r = 0, c = 0; //initialised row and column variables
    int used = 0; //for initialises variable for while loops end condition

    while (used == 0) //while loop for coord selection
    {
        printf("player %d, enter your selected row and column to play x-axis(1-3) and  y-axis(1-3)row\n", playerno); //prompts player
        if (scanf("%1d %1d", &c, &r) != 2) //reads 2 single digit inputs from player and ensures its only  2 inputs
        {
            printf("please enter 2 numbers!"); //if =! to 2 inputs print error and repeat loop
        }
        else if (r < 1 || r > 3 || c < 1 || c > 3) //if inputted values are greater than specified parameters
        {
            printf("row and column must be (1-3)!");
        }
        else if (board[r - 1][c - 1] != 0) //if a value that is not zero (a used space) is taken on the array...
        {
            printf("space is taken!");
        }

        else
        {
            used = 1; //successfull selection ends the loop by setting used to 1
        }

        clearinput(); //clear input buffer
    }

    *col = c; //column and row inputted are saved
    *row = r;
}

int checkwin(int board[3][3], int playerno)
{
    for (int r = 0; r < 3; r++)
    {
        if (board[r][0] == playerno && board[r][1] == playerno && board[r][2] == playerno)
        {
            return r + 1;
        }
    }
    for (int c = 0; c < 3; c++)
    {
        if (board[0][c] == playerno && board[1][c] == playerno && board[2][c] == playerno)
        {
            return c + 4;
        }
    }

    if (board[0][0] == playerno && board[1][1] == playerno && board[2][2] == playerno)
    {
        return 7;
    }

    if (board[0][2] == playerno && board[1][1] == playerno && board[2][0] == playerno)
    {
        return 8;
    }

    return 0;
}

void drawline(int winner, float gridsize)
{

    int startcol = 0, endcol = 0, startrow = 0, endrow = 0;

    switch (winner)
    { // pick the start and end cells (column, row 1-3) of the winning line

    case 1:
        printf("bottom row!\n");
        startcol = 1, endcol = 3, startrow = 1, endrow = 1;
        break;

    case 2:
        printf("middle row!\n");
        startcol = 1, endcol = 3, startrow = 2, endrow = 2;
        break;

    case 3:
        printf("top row!\n");
        startcol = 1, endcol = 3, startrow = 3, endrow = 3;
        break;

    case 4:
        printf("left column!\n");
        startcol = 1, endcol = 1, startrow = 1, endrow = 3;
        break;

    case 5:
        printf("middle column!\n");
        startcol = 2, endcol = 2, startrow = 1, endrow = 3;
        break;

    case 6:
        printf("right column!\n");
        startcol = 3, endcol = 3, startrow = 1, endrow = 3;
        break;

    case 7:
        printf("L bot to R top diagonal!\n");
        startcol = 1, endcol = 3, startrow = 1, endrow = 3;
        break;

    case 8:
        printf("R bot to L top diagonal!\n");
        startcol = 3, endcol = 1, startrow = 1, endrow = 3;
        break;

    default:
        return; // not a valid winning line, so draw nothing
    }

    // convert rows/cols into coords and draw the line!
    float cellsize = gridsize / 3; //individual square size
    float startX = (startcol - 0.5f) * cellsize; //centre of each column found (with scaling)
    float startY = -gridsize + (startrow - 0.5f) * cellsize; //centre of each row found (with scaling)
    float endX = (endcol - 0.5f) * cellsize;
    float endY = -gridsize + (endrow - 0.5f) * cellsize;
    moveto(startX, startY);
    lineto(endX, endY);
}