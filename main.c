#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <stdlib.h>

GLFWwindow* window;
void winit(){
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}


struct vertice{     //declare structure of a single vertices used in struct shape
    float x;
    float y;
    float z;
};
struct shape{
    struct vertice *vertices;  // Pointer to dynamically allocated array of vertices
    int num_vertices;          // Number of vertices
    float R, G, B, A;          // Color (RGBA)
};

int vertex_shade(struct vertice* vertice, size_t array_size){
    return 0;
    unsigned int VBA, VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, array_size, vertice, GL_DYNAMIC_DRAW);
    return 0;
}





int main(){
    if (!glfwInit()){
        printf("fatal: glfw did not Initialize\n");
        return -1;
    }
    winit();
    GLFWwindow* window = glfwCreateWindow(800, 600, "My GLFW Window", NULL, NULL);
    if (!window){
        printf("fatal: window could not be created!\n");
        return -1;
    }
    glfwMakeContextCurrent(window);
    

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        fprintf(stderr, "Failed to initialize GLEW\n");
        return -1;
    }

    float verticess[] = {
        -0.5f, -0.5f, 0.0f,  
         0.5f, -0.5f, 0.0f,  
         0.0f,  0.5f, 0.0f   
    };
    struct shape Triangle;
    Triangle.num_vertices = 3;
    Triangle.vertices = (struct vertice*)malloc(Triangle.num_vertices * sizeof(struct vertice));

    Triangle.R = 1.0f;
    Triangle.G = 0.0f;
    Triangle.B = 0.0f;
    Triangle.A = 1.0f;
    Triangle.vertices[0].x = -0.5f; Triangle.vertices[0].y = -0.5f; Triangle.vertices[0].z = 0.0f;
    Triangle.vertices[0].x = 0.5f; Triangle.vertices[0].y = -0.5f; Triangle.vertices[0].z = 0.0f;    
    Triangle.vertices[0].x = 0.0f; Triangle.vertices[0].y = 0.5f; Triangle.vertices[0].z = 0.0f;
    

    // Create an array to hold all vertex coordinates (3 floats per vertex)
    int num_floats = Triangle.num_vertices * 3;
    float* vertices_array = (float*)malloc(num_floats * sizeof(float));

    // Pack the vertices into the float array
    for (int i = 0; i < Triangle.num_vertices; i++) {
        vertices_array[i * 3] = Triangle.vertices[i].x;
        vertices_array[i * 3 + 1] = Triangle.vertices[i].y;
        vertices_array[i * 3 + 2] = Triangle.vertices[i].z;
    }

    // Now you have vertices_array containing the x, y, z coordinates:
    // vertices_array = {-0.5f, -0.5f, 0.0f,  0.5f, -0.5f, 0.0f,  0.0f, 0.5f, 0.0f}

    // To use this array in OpenGL, pass it to vertex_shade:
    vertex_shade((struct vertice*)vertices_array, num_floats * sizeof(float));

    // Cleanup
    free(vertices_array);
    free(Triangle.vertices);

    while (!glfwWindowShouldClose(window))
    {
        glfwSwapBuffers(window);
        glClearColor(0.6f, 0.0f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glfwPollEvents();
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    free(Triangle.vertices);

    return 0;
}