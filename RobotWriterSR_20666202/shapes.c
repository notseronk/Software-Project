#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "shapes.h"
#include "serial.h"
#include "rs232.h"

struct shape *loadshapes(char *filename, int *count) //introduces loadshapes parameters including number of shapes and name of file
{
    FILE *shapeloader = fopen(filename, "r");//opens file

    if (shapeloader == NULL) //if file is empty...
    {
        printf("error! Shape could not be read!\n");
        return 0; //end script
    }

    int numshapes = 0, i, j; //introduce number of shapes set initially to 0, i and j for "for" loops

    fscanf(shapeloader, "NumShapes %d", &numshapes); //reads header and writes it to numshapes
    if (numshapes <= 0) //if header is invalid
    {
        printf("invalid header!\n");
        fclose(shapeloader); //closes file
        return 0;
    }
    struct shape *shapes = calloc(numshapes, sizeof(struct shape)); //allocates empty shape array for each shape to be filled in

    if (shapes == NULL) //if calloc doesnt allocate correctly..
    {
        printf("shapes couldnt be allocated to memory!\n");
        fclose(shapeloader); //closes file
        return 0;
    }

    for (i = 0; i < numshapes; i++) //loop until i is 1-numshapes
    {
        fscanf(shapeloader, "%49s %d", shapes[i].name, &shapes[i].no_of_pts); //reads name and number of points for each shape header

        if (shapes[i].no_of_pts <= 0)
        {
            printf("invalid shape!\n");
            freeshapes(shapes, numshapes); //for every error after shapes have been allocated memory freeshapes must be used to clear memory
            fclose(shapeloader); //closes file
            return 0;
        }
        //because number of shapes and points from the headers is given starting from 1 (e.g. 1,2,3,4...) i/j<parameter is given instead of <=
        shapes[i].points = malloc(shapes[i].no_of_pts * sizeof(struct point)); //mallocs number of points per shape to each shape struct

        if (shapes[i].points == 0) //if there are no points for a shape for a given shape[i]
        {
            printf("memory allocation failed!\n");
            freeshapes(shapes, numshapes); //for every error after shapes have been allocated memory freeshapes must be used to clear memory
            fclose(shapeloader); //closes file
            return 0;
        }

        for (j = 0; j < shapes[i].no_of_pts; j++) //nested for loop for each shapes number of points
        {
            if (fscanf(shapeloader, "%f %f %d", &shapes[i].points[j].x, &shapes[i].points[j].y, &shapes[i].points[j].pen) != 3) //read points from each file and write to malloced point arrays for each shape
            {//if the outputs isnt equal to 3
                printf("Error! could not read value for %s at point %d\n", shapes[i].name, j + 1); //value could not be read for j+1
                freeshapes(shapes, numshapes); //for every error after shapes have been allocated memory freeshapes must be used to clear memory
                fclose(shapeloader); //closes file
                return 0;
            }
        }
    }

    fclose(shapeloader); //closes file after shapes have been loaded
    *count = numshapes; //external count in main.c is set to numshapes
    return shapes; //returns the shape structsdd back to main.c
}

void printlist(struct shape *shapes, int count) //print list function
{ // gives the name of the shapes to the user
    printf("Shapes available\n");
    for (int i = 0; i < count; i++)
    {
        printf("(%d) %s\n", i + 1, shapes[i].name); // for each shape, list name and number of points
    }
}

void freeshapes(struct shape *shapes, int count)
{
    if (shapes == NULL)
    {
        return;
    }

    else
    {

        for (int i = 0; i < count; i++)
        {
            free(shapes[i].points);
        }

        free(shapes);
    }
}