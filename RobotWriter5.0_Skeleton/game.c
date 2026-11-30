#include <stdio.h>
#include <stdlib.h>
#include "game.h"

void clearinput(void){
    int c;
    c=getchar(); //removes character from input buffer
    while (c != '\n' && c != EOF){ //loops until input buffer character is newline and end of line
        c=getchar(); //repeats getchar until so...
    }
    //while input c is not \n (enter) and doesnt end input
}


int shapeselection(int playerno, int count, int taken){
    
    int choice = 0; //sets the condition so its invalid and the loop starts
    while (choice <=0 || choice>count|| choice==taken+1){ //while any of these invalid conditions are true..
    printf("player %d, select a shape (from 1-%d)\n",playerno, count);//prompt the user
     
    if (scanf("%d",&choice)!=1){ //if characters are typed into scanf
        printf("invalid choice!\n");
        choice =0;
    }

    else if (choice <=0 || choice>count){ //if choice is less than/equal to 0 or if its outside shape count
        printf("invalid shape!, choose a number from 1-%d\n",count);
    }
    
    else if (choice == taken+1){ //if choice has already been taken
        printf("shape has been taken, try again!\n");
    }
    
    clearinput();

    }

return choice-1; //return the shape value
}

float sizegrid(void){
int gridsize=0;
while (gridsize<30||gridsize>100){
    
    printf("pick a gridsize between 30-100mm\n");
   
    if (scanf("%d",&gridsize)!=1){ //if characters are typed into scanf
        printf("invalid choice!\n");
        gridsize =0;
    }

    else if (gridsize<30||gridsize>100){ 
        printf("invalid sizing!, choose between 30-100mm\n");
    }
    clearinput();
    }

return(gridsize);
}