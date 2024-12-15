#include <stdlib.h>
#include <stdio.h>
#include <malloc.h>



typedef struct vert{
    float x,y,z;
}vert;
typedef struct{
    struct vert *vertices; 
}obj;


obj __init_object__(obj object){
    object.vertices = (struct vert*)malloc(sizeof(struct vert));
    return object;
};
struct vert* append_vert_to_obj(float x, float y, float z, obj object){
    
    struct vert appended_vert;
    appended_vert.x = x;
    appended_vert.y = y;
    appended_vert.z = z; 
    return (&appended_vert);
};


int main(){
    obj test;
    struct vert vertice;
    vertice.x = 1.2f;
    vertice.y = 2.3f;
    vertice.z = 3.4f;
    test.vertices = (&vertice);
    printf("%f, %f, %f\n", test.vertices->x, test.vertices->y, test.vertices->z);
    return 0;
}