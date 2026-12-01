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

void SendCommands(char *buffer);

int main()
{
    int count;
    int board[3][3] = {0};
    int player = 1;
    int col, row;
    struct shape *shapes;
    int moves = 0;
    int winner = 0;
    shapes = loadshapes("ShapeStrokeData.txt", &count);
    if (shapes == 0)
    {
        printf("ERROR, no shapes!\n");
        freeshapes(shapes, count);
        return 1;
    }

    printlist(shapes, count);
    int p1shape = shapeselection(1, count, -1);
    int p2shape = shapeselection(2, count, p1shape);
    printf("Player 1: %s, Player 2: %s\n", shapes[p1shape].name, shapes[p2shape].name);
    float size = sizegrid();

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
    SendCommands(buffer);
    sprintf(buffer, "M3\n");
    SendCommands(buffer);
    sprintf(buffer, "S0\n");
    SendCommands(buffer);

    // draws the grid out and the players chosen moves.
    drawgrid(size);
    moveto(0, 0);
    while (winner == 0 && moves < 9)
    {

        getmove(player, board, &col, &row);
        board[row - 1][col - 1] = player;

        if (player == 1)
        {
            drawshape(&shapes[p1shape], col, row, size);
        }

        else
        {
            drawshape(&shapes[p2shape], col, row, size);
        }

        moves++;

        int line = checkwin(board, player);
        if (line != 0)
        {
            winner = 1;
            printf("player %d wins!\n", player);
            drawline(line,size);
        }
        else
        {

            if (player == 1)

            {
                player = 2;
            }

            else

            {
                (player = 1);
            }
        }
    } // end of game loop

    if (winner == 0)
    {
        printf("its a draw!");
    }

    moveto(0, 0);
    
    freeshapes(shapes, count);

    // Before we exit the program we need to close the COM port
    CloseRS232Port();
    printf("Com port now closed\n");

    return (0);
}

// Send the data to the robot - note in 'PC' mode you need to hit space twice
// as the dummy 'WaitForReply' has a getch() within the function.
void SendCommands(char *buffer)
{
    // printf ("Buffer to send: %s", buffer); // For diagnostic purposes only, normally comment out
    PrintBuffer(&buffer[0]);
    WaitForReply();
    Sleep(100); // Can omit this when using the writing robot but has minimal effect
    // getch(); // Omit this once basic testing with emulator has taken place
}
