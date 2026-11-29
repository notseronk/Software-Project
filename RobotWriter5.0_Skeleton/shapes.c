#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include "shapes.h"
#include "serial.h"
#include "rs232.h"

struct shape *loadshapes(char *filename, int *count){ 
    FILE *shapeloader = fopen(filename, "r");
    
    if (shapeloader == NULL){
        printf("error! Shape could not be read!\n");
        return 0;
    }
    
    int numshapes=0, i, j;
    
    fscanf(shapeloader, "NumShapes %d", &numshapes);
    if (numshapes<=0){
        printf("invalid header!\n");
        fclose(shapeloader);
        return 0;
    }
    struct shape *shapes = calloc(numshapes,sizeof(struct shape));

    if (shapes==NULL){
        printf("shapes couldnt be allocated to memory!\n");
        fclose(shapeloader);
        return 0;

    }

    for (i=0; i<numshapes; i++)
    {
       fscanf(shapeloader, "%49s %d",shapes[i].name, &shapes[i].no_of_pts);

       if(shapes[i].no_of_pts<=0){
        printf("invalid shape!\n");
        freeshapes(shapes,numshapes);
        fclose(shapeloader);
        return 0;
       }

       shapes[i].points=malloc(shapes[i].no_of_pts*sizeof(struct point)); 

       if (shapes[i].points ==0){
       printf("memory allocation failed!\n");
       freeshapes(shapes,numshapes);
       fclose(shapeloader);
       return 0;
       }

       for (j=0; j<shapes[i].no_of_pts; j++)
       {
        if  (fscanf(shapeloader,"%f %f %d",&shapes[i].points[j].x,&shapes[i].points[j].y,&shapes[i].points[j].pen)!=3){
            printf("Error! could not read value for %s at point %d\n", shapes[i].name, j+1);
            freeshapes(shapes,numshapes);
            fclose(shapeloader);
            return 0;

        }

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
        
        for(int i=0;i<count; i++){
        free(shapes[i].points);
        }

        free(shapes);


    }
}