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
    char *name;
}obj;


obj __init_object__(obj object, char Name[30]){
    object.vertices = (vert*)malloc(sizeof(vert));
    object.name = (char*)malloc(strlen(Name)*sizeof(char));
    for(int i=0; i<strlen(Name); i++){
        object.name[i] = Name[i];
    };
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
    printf("obj-debuger:    \n");
    printf("    debuggin: '%s'\n", object.name);
    printf("        vertices:\n");
    for (int i=0; i<object.vertex_count+1; i++){
        printf("            %f, %f, %f\n", object.vertices[i].x, object.vertices[i].y, object.vertices[i].z);
    };
    printf("        vertex_count:\n");
    printf("            %d\n", object.vertex_count+1);
}

typedef struct{
    obj *objects;
    unsigned int obj_count;
    char *name;
}scene;
scene __init_scene__(scene Scene, char name[30]){
    Scene.objects = (obj*)malloc(sizeof(obj));
    Scene.name = (char*)malloc(strlen(name)*sizeof(char));
    for(int i=0; i<strlen(name); i++){
        Scene.name[i] = name[i];
    };
    obj base_cube;
    char base_cube_name[30] = "cube";
    base_cube = __init_object__(base_cube, base_cube_name);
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

    Scene.objects[0] = base_cube;


    Scene.obj_count=1;

    return Scene;
}
scene append_obj_to_scene_by_object(scene Scene, obj Object){
    Scene.objects = (obj*)realloc(Scene.objects, sizeof(obj)*(Scene.obj_count+1));
    Scene.objects[Scene.obj_count] = Object;
    Scene.obj_count++;
    return Scene;
}
void debug_scn(scene Scene){
    printf("scn-debugger:\n");
    printf("    debugging: '%s'\n", Scene.name);
    printf("        obj-amount: %d\n", Scene.obj_count);
    for(int i=0; i<Scene.obj_count; i++){
        printf("        obj-debuger:    \n");
        printf("            debuggin: '%s'\n", Scene.objects[Scene.obj_count-1-i].name);
        printf("                vertices:\n");
        for (int j=0; j<Scene.objects[Scene.obj_count-1-i].vertex_count+1; j++){
            printf("                    %f, %f, %f\n", Scene.objects[Scene.obj_count-1-i].vertices[j].x, Scene.objects[Scene.obj_count-1-i].vertices[j].y, Scene.objects[Scene.obj_count-1-i].vertices[j].z);
        };
        printf("                vertex_count:\n");
        printf("                    %d\n", Scene.objects[Scene.obj_count-1-i].vertex_count+1);    }
    return;
}


int main(scene prev_Scene){
    scene Scene;
    if(prev_Scene.obj_count!=0){
        char test_name[30] = "this is a test";
        Scene = __init_scene__(Scene, test_name);
    }else{
        Scene = prev_Scene;
    };
    while(1){
        char action[16] = "";
        printf(">> ");
        scanf("%15s", &action);                         
        printf("%d\n", strlen(action));
        if(strlen(action)>=15){
            printf("no such action found;\n\tplease try again!\n\tand because this program is stupid, \n\twe have decided to just exit it now!\n");
            break;
        };
        if(strcmp("create", action)==0){
            obj new_obj;
            char new_obj_name[30];
            printf("----------------|            please enter object name (max 29 signs)          |----------------\n>>");
            scanf("%29s", &new_obj_name);
            if(strlen(new_obj_name)==29){
                printf("please enter a valid name next time (sign limit: 29)\n");
                main(Scene);
            }
            new_obj = __init_object__(new_obj, new_obj_name);
            printf("----------------| please enter ammount of vertices (or def for 1 default vert)|----------------\n>>");
            char vert_amount[4] = "";
            scanf("%3s", &vert_amount);
            if(strcmp("def", vert_amount)==0){
                vert def_vert;
                def_vert.x = 0.0f;
                def_vert.y = 0.0f;
                def_vert.z = 0.0f;
                new_obj = append_vert_to_obj_by_vert(def_vert, new_obj);
                
            }else{
                int vert_amount_num;
                for(int i=0; i<strlen(vert_amount);i++){
                    if((int)vert_amount[i]<=57){
                        if((int)vert_amount[i]>=48){
                            printf("%d (%c) passed; \n", vert_amount[i]-'0', vert_amount[i]);
                            continue;
                        }else{
                            printf("please enter valid number; \n");                //break "create" here
                        }
                    }else{
                        printf("please enter valid number; \n");                    //break "create" here;
                    };
                };
                vert_amount[3-strlen(vert_amount)]= vert_amount[0];
                for(int i=0; i<3-strlen(vert_amount)-1;i++){
                    vert_amount[i]=0;                                               // char "0";
                };
                printf("%s\n", vert_amount);
                vert_amount_num = ((vert_amount[0]-'0') *100)+((vert_amount[1]-'0')*10)+((vert_amount[2]-'0')*1);       //I know, I know. what the fuck?! this takes every element in the string, converts it to a int, multiplies it by its place (eg 1place = *100); -'0' to get rid of string;
                printf("entered:    %d\n", vert_amount_num);
                if(vert_amount_num>25){
                    printf("woa! that's a pretty huge number! are you sure you want to create %d vertices?\n", vert_amount_num);
                    printf("(not the amount you entered? Please report at htts://example.com)\n");                        //add github;
                }; 
            };
                                                                // somehow check if input is of type int (for each element check if list[i] is int)
            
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
    for(int object_count=0; object_count<Scene.obj_count; object_count++){
        free(Scene.objects[object_count].vertices);
    };
    return 0;
}