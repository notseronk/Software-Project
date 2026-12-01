#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include "rs232.h"
#include "serial.h"
#include "shapes.h"
#include "gcode.h"
#include "game.h"

#define bdrate 115200 /* 115200 baud */

int main()
{
    int count; //initialises count
    int board[3][3] = {0}; //sets a 3x3 board array all set to 0
    int player = 1; //player 1 starts
    int col, row; //column and row variables initialised for row/column selection
    struct shape *shapes; //intialises shape structure with pointer to starting shape
    int moves = 0; //moves initialsed
    int winner = 0; //winner has been initialised
    shapes = loadshapes("ShapeStrokeData.txt", &count); //load shapes from file
    if (shapes == 0) //if there are no shapes...
    {
        printf("ERROR, no shapes!\n");
        freeshapes(shapes, count); //free calloced memory
        return 1; //end program
    }

    printlist(shapes, count); //print list of all shapes
    int p1shape = shapeselection(1, count, -1); //shape selection for player 1 (set to -1 as there is no taken shape for player 1)
    int p2shape = shapeselection(2, count, p1shape); //shape selection for player 2 with taken shape selected
    printf("Player 1: %s, Player 2: %s\n", shapes[p1shape].name, shapes[p2shape].name); //displays each players shapes
    float size = sizegrid(); //grid sized by user

    char buffer[100];

    // If we cannot open the port then give up immediatly
    if (CanRS232PortBeOpened() == -1)
    {
        printf("\nUnable to open the COM port (specified in serial.h) ");
        freeshapes(shapes, count);
        exit(1);
    }

    // Time to wake up the robot
    printf("\nAbout to wake up the robot\n");

    // We do this by sending a new-line
    sprintf(buffer, "\n");
    // printf ("Buffer to send: %s", buffer); // For diagnostic purposes only, normally comment out
    PrintBuffer(&buffer[0]);
    Sleep(100);

    // This is a special case - we wait  until we see a dollar ($)
    WaitForDollar();

    printf("\nThe robot is now ready to draw\n");

    // These commands get the robot into 'ready to draw mode' and need to be sent before any writing commands
    sprintf(buffer, "G1 X0 Y0 F1000\n");
    sendaline(buffer);
    sprintf(buffer, "M3\n");
    sendaline(buffer);
    sprintf(buffer, "S0\n");
    sendaline(buffer);

    // draws the grid out and the players chosen moves.
    drawgrid(size);
    moveto(0, 0);
    while (winner == 0 && moves < 9) //while htere is no winner and the moves<9
    {

        getmove(player, board, &col, &row); //gets desired move from player 1 reading from row and col
        board[row - 1][col - 1] = player; //puts player number into row/col array (reads 0-2 but inputted as 1-3 therefore code subtracts 1)

        if (player == 1) //if player 1..
        {
            drawshape(&shapes[p1shape], col, row, size); //player 1 shape is drawn
        }

        else
        {
            drawshape(&shapes[p2shape], col, row, size); //otherwise player 2 shape is drawn
        }

        moves++; //adds to mvoe counter

        int line = checkwin(board, player); //checks if a win has been reached
        if (line != 0) //if winner has been reached (line!=0)
        {
            winner = 1; //sets winner counter to 1
            printf("player %d wins!\n", player); //prints whichever player wins
            drawline(line, size); //draws line based on win condition thats been returned by checkwin
        }
        else //otherwise...
        {

            if (player == 1) //if player is player 1
            {
                player = 2; //change to player 2
            }

            else
            {
                (player = 1); //otherwise switch to player 1
            }
        }
    } // end of game loop

    if (winner == 0) //if winner counter never goes up (moves<9)
    {
        printf("its a draw!\n"); //tell user that a draw has been reached
    }

    moveto(0, 0); //move to 0,0 on the grid

    freeshapes(shapes, count); //free shapes from memory

    // Before we exit the program we need to close the COM port
    CloseRS232Port();
    printf("Com port now closed\n");

    return (0);/
}

// Send the data to the robot - note in 'PC' mode you need to hit space twice
// as the dummy 'WaitForReply' has a getch() within the function.

