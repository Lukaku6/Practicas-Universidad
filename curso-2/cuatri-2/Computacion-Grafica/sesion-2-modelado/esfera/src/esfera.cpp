#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <BibliotecasCurso/lecturaShader_0_9.h>
#include <iostream>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Incluir el header con los vértices de la esfera
#include "esfera.h"

void processInput(GLFWwindow* window);

const unsigned int SCR_WIDTH  = 800;
const unsigned int SCR_HEIGHT = 800;

extern GLuint setShaders(const char* nVertx, const char* nFrag);
GLuint shaderProgram;

unsigned int VAOEsfera;

float rotationX = 0.0f;
float rotationY = 0.0f;

// 0 = relleno, 1 = líneas, 2 = puntos
int drawMode = 1;

// -------------------------------------------------------
// Estructura del array vertices_esfera:
// Cada vértice = 8 floats:
//   [0..2] = posición   (x, y, z)
//   [3..4] = textura    (u, v)     <- no se usan para color, pero ocupan espacio
//   [5..7] = normal     (nx, ny, nz)
//
// Stride = 8 * sizeof(float)
// Total de floats en el array: 360 triángulos * 3 vértices * 8 floats = 8640
// Número de vértices a dibujar: 360 * 3 = 1080
// -------------------------------------------------------
void configuraEsfera()
{
    unsigned int VBO;

    glGenVertexArrays(1, &VAOEsfera);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAOEsfera);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_esfera), vertices_esfera, GL_STATIC_DRAW);

    // Atributo 0: posición (x, y, z) -> offset 0
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Atributo 1: normal (nx, ny, nz) -> offset de 5 floats (saltamos pos + uv)
    // La usamos como "color" en el shader para ver la forma de la esfera
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void openGlInit()
{
    glClearDepth(1.0f);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Esfera 3D", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    openGlInit();

    // Usa los mismos shaders que el cubo (ya aceptan uniform "model")
    shaderProgram = setShaders("shader.vert", "shader.frag");

    configuraEsfera();

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        // Matriz de rotación (igual que el cubo)
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::rotate(model, rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, rotationY, glm::vec3(0.0f, 1.0f, 0.0f));

        unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        // Modo de dibujado
        if      (drawMode == 0) glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        else if (drawMode == 1) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else                    glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);

        glBindVertexArray(VAOEsfera);
        // 360 triángulos * 3 vértices = 1080 vértices
        glDrawArrays(GL_TRIANGLES, 0, 1080);
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAOEsfera);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}

// Flechas = rotar. 1/2/3 = cambiar modo de dibujado
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float speed = 0.02f;
    if (glfwGetKey(window, GLFW_KEY_UP)    == GLFW_PRESS) rotationX -= speed;
    if (glfwGetKey(window, GLFW_KEY_DOWN)  == GLFW_PRESS) rotationX += speed;
    if (glfwGetKey(window, GLFW_KEY_LEFT)  == GLFW_PRESS) rotationY -= speed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) rotationY += speed;

    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) drawMode = 0; // relleno
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) drawMode = 1; // líneas (wireframe)
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) drawMode = 2; // puntos
}