#include <stdlib.h>
#include <stdio.h>
#include <malloc.h>



typedef struct vert{
    float x,y,z;
}vert;
typedef struct{
    unsigned int vertex_count;
    vert *vertices; 
}obj;


obj __init_object__(obj object){
    object.vertices = (vert*)malloc(sizeof(vert));
    object.vertices = NULL;
    printf("%f, %f, %f\n", object.vertices[0].x, object.vertices[0].y, object.vertices[0].z);
    object.vertex_count = 0;
    return object;
};
obj append_vert_to_obj(float x, float y, float z, obj object){
    struct vert appended_vert;
    appended_vert.x = x;
    appended_vert.y = y;
    appended_vert.z = z;
    object.vertices = (vert*)realloc(object.vertices, (object.vertex_count+1)*sizeof(vert));
    object.vertices[object.vertex_count] = appended_vert;
    object.vertex_count =+ 1;
    return object;
};


int main(){
    obj cube;
    __init_object__(cube);
    printf("%f, %f, %f\n", cube.vertices[0].x, cube.vertices[0].y, cube.vertices[0].z);
    append_vert_to_obj(1.2f, 3.4f, 4.5f, cube);
    free(cube.vertices);
    return 0;
}