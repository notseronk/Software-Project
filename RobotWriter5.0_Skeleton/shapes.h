#ifndef SHAPES_H_INCLUDED
#define SHAPES_H_INCLUDED

#define charnamelength 50

struct point // defines structure of a point
{
    float x;
    float y;
    int pen;
};

struct shape // defines structure of a shape
{
    char name[charnamelength];
    int no_of_pts;
    struct point *points;
};

struct shape *loadshapes(char *filename, int *shapesread); // protoype function for loadingshapes
void freeshapes(struct shape *shapes, int count);          // gives back teh memory taken from the shapes (calloc)
void printlist(struct shape *shapes, int count);           // gives the name of the shapes to the user

#endif
