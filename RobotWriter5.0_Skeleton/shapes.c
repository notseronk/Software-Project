#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "shapes.h"
#include "serial.h"
#include "rs232.h"

struct shape *loadshapes(char *filename, int *count){ 
    FILE *shapeloader = fopen(filename, "r");
    
    if (shapeloader == NULL){
        printf("error!");
        return 0;
    }
    
    int numshapes, i, j;
    
    fscanf(shapeloader, "NumShapes %d", &numshapes);
    struct shape *shapes = calloc(numshapes,sizeof(struct shape));

    for (i=0; i<numshapes; i++)
    {
       fscanf(shapeloader, "%49s %d",shapes[i].name, &shapes[i].no_of_pts);
       shapes[i].points=malloc(shapes[i].no_of_pts*sizeof(struct point)); 
       for (j=0; j<shapes[i].no_of_pts; j++)
       {
            fscanf(shapeloader,"%f %f %d",&shapes[i].points[j].x,&shapes[i].points[j].y,&shapes[i].points[j].pen);
       }

    
    }

    fclose(shapeloader);
    *count = numshapes;
    return shapes;
}

void printlist(struct shape *shapes, int count){ //gives the name of the shapes to the user

    for (int i = 0; i < count ; i++){
    printf("%s (%d points)\n", shapes[i].name, shapes[i].no_of_pts); //for each shape, list name and number of points

        for (int j = 0; j<shapes[i].no_of_pts;j++){ 
        printf (" %.1f x, %.1f y, %d pen\n", shapes[i].points[j].x,shapes[i].points[j].y,shapes[i].points[j].pen);//for each point list x,y, and pen
        }
    }
}

void freeshapes(struct shape *shapes, int count){
    if (shapes==NULL){
    return;}

    else{
        
        for(int i=0;i<count-1; i++){
        free(shapes[i].points);
        }

        free(shapes);


    }
}