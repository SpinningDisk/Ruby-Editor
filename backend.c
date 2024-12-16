#include <stdlib.h>
#include <stdio.h>
#include <malloc.h>
#include <string.h>



typedef struct vert{
    float x,y,z;
}vert;
typedef struct{
    unsigned int vertex_count;
    vert *vertices; 
}obj;


obj __init_object__(obj object){
    object.vertices = (vert*)malloc(sizeof(vert));
    vert base_vert;
    base_vert.x = 0.0f;
    base_vert.y = 0.0f;
    base_vert.z = 0.0f;
    object.vertices[0] = base_vert;
    object.vertex_count = 0;
    return object;
};
obj append_vert_to_obj(float x, float y, float z, obj object){
    vert appended_vert;
    appended_vert.x = x;
    appended_vert.y = y;
    appended_vert.z = z;
    vert* new_verts = (vert*)realloc(object.vertices, (object.vertex_count+1)*sizeof(vert));
    object.vertices = new_verts;
    object.vertices[object.vertex_count] = appended_vert;
    object.vertex_count++;
    return object;
};
obj append_vert_to_obj_by_vert(vert new_vert, obj object){
    vert* new_verts = (vert*)realloc(object.vertices, (object.vertex_count+1)*sizeof(vert));
    object.vertices = new_verts;
    object.vertices[object.vertex_count] = new_vert;
    object.vertex_count++;
    return object;
}
obj change_vertex(unsigned int index, float new_x, float new_y, float new_z, obj object){
    vert new_vert;
    new_vert.x = new_x;
    new_vert.y = new_y;
    new_vert.z = new_z;
    object.vertices[index] = new_vert;
    return object;
}
obj change_vertex_by_vert(unsigned int index, vert new_vert, obj object){
    object.vertices[index] = new_vert;
    return object;
}
void debug_obj(obj object){
    printf("debuger:    \n");
    printf("        vertices:\n");
    for (int i=0; i<object.vertex_count+1; i++){
        printf("            %f, %f, %f\n", object.vertices[i].x, object.vertices[i].y, object.vertices[i].z);
    };
    printf("        vertex_count:\n");
    printf("            %d\n", object.vertex_count);
}

typedef struct{
    obj *objects;
    unsigned int obj_count;
}scene;
scene __init_scene__(scene Scene){
    Scene.objects = (obj*)malloc(sizeof(obj));
    obj base_cube;
    base_cube = __init_object__(base_cube);
    vert vert1;
    vert1.x = -0.5f;
    vert1.y = -0.5f;
    vert1.z = -0.5f;
    vert vert2;
    vert2.x = 0.5f;
    vert2.y = -0.5f;
    vert2.z = -0.5f;
    vert vert3;
    vert3.x = -0.5f;
    vert3.y = 0.5f;
    vert3.z = -0.5f;
    vert vert4;
    vert4.x = 0.5f;
    vert4.y = 0.5f;
    vert4.z = -0.5f;
    vert vert5;
    vert5.x = -0.5f;
    vert5.y = -0.5f;
    vert5.z = 0.5f;
    vert vert6;
    vert6.x = 0.5f;
    vert6.y = -0.5f;
    vert6.z = 0.5f;
    vert vert7;
    vert7.x = -0.5f;
    vert7.y = 0.5f;
    vert7.z = 0.5f;
    vert vert8;
    vert8.x = 0.5f;
    vert8.y = 0.5f;
    vert8.z = 0.5f;

    base_cube = change_vertex_by_vert(0, vert1, base_cube);
    base_cube = append_vert_to_obj_by_vert(vert2,  base_cube);
    base_cube = append_vert_to_obj_by_vert(vert3, base_cube);
    base_cube = append_vert_to_obj_by_vert(vert4, base_cube);
    base_cube = append_vert_to_obj_by_vert(vert5, base_cube);
    base_cube = append_vert_to_obj_by_vert(vert6, base_cube);
    base_cube = append_vert_to_obj_by_vert(vert7, base_cube);
    base_cube = append_vert_to_obj_by_vert(vert8, base_cube);

    Scene.obj_count++;

    return Scene;
}


int main(){
    printf("entered main\n");
    scene Scene;
    Scene = __init_scene__(Scene);
    printf("returned to main\n");
    debug_obj(Scene.objects[0]);                // segfault here; no clue why; try: Scene.objects[0].vertex_count; maybe ¯\_(ツ)_/¯
    return 0;
/*    while(1){
        char action[] = "";
        printf(">> ");
        scanf("%s", &action);
        if(strcmp("create", action)==0){
            
        }else if(strcmp("mov_vert", action)==0){
            printf("moving vertex...\n");
        }else if(strcmp("mov_object", action)==0){
            printf("moving entire object by vector...\n");
        }else if(strcmp("create_vert", action)==0){
            printf("appending vertex to object...\n");
        }else if(strcmp("exit", action)==0){
            break;
        }else if(strcmp("reload", action)==0){
            printf("deleting everything...\n");
        }else if(strcmp("del_object", action)==0){
            printf("deleting object");
        };
    };
    return 0;*/
}