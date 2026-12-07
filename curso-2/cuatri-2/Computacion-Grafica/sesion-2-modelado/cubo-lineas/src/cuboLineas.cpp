#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <BibliotecasCurso/lecturaShader_0_9.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void processInput(GLFWwindow* window);

const unsigned int SCR_WIDTH  = 800;
const unsigned int SCR_HEIGHT = 800;

extern GLuint setShaders(const char* nVertx, const char* nFrag);
GLuint shaderProgram;

unsigned int VAOCubo;

float rotationX = 0.0f;
float rotationY = 0.0f;

void dibujaCubo()
{
    float v[] = {
        -0.5f,-0.5f, 0.5f,  0,0,1,   0.5f,-0.5f, 0.5f,  0,0,1,   0.5f, 0.5f, 0.5f,  0,0,1,
         0.5f, 0.5f, 0.5f,  0,0,1,  -0.5f, 0.5f, 0.5f,  0,0,1,  -0.5f,-0.5f, 0.5f,  0,0,1,

         0.5f,-0.5f,-0.5f,  0,0,1,  -0.5f,-0.5f,-0.5f,  0,0,1,  -0.5f, 0.5f,-0.5f,  0,0,1,
        -0.5f, 0.5f,-0.5f,  0,0,1,   0.5f, 0.5f,-0.5f,  0,0,1,   0.5f,-0.5f,-0.5f,  0,0,1,

        -0.5f,-0.5f,-0.5f,  0,0,1,  -0.5f,-0.5f, 0.5f,  0,0,1,  -0.5f, 0.5f, 0.5f,  0,0,1,
        -0.5f, 0.5f, 0.5f,  0,0,1,  -0.5f, 0.5f,-0.5f,  0,0,1,  -0.5f,-0.5f,-0.5f,  0,0,1,

         0.5f,-0.5f, 0.5f,  0,0,1,   0.5f,-0.5f,-0.5f,  0,0,1,   0.5f, 0.5f,-0.5f,  0,0,1,
         0.5f, 0.5f,-0.5f,  0,0,1,   0.5f, 0.5f, 0.5f,  0,0,1,   0.5f,-0.5f, 0.5f,  0,0,1,

        -0.5f, 0.5f, 0.5f,  0,0,1,   0.5f, 0.5f, 0.5f,  0,0,1,   0.5f, 0.5f,-0.5f,  0,0,1,
         0.5f, 0.5f,-0.5f,  0,0,1,  -0.5f, 0.5f,-0.5f,  0,0,1,  -0.5f, 0.5f, 0.5f,  0,0,1,

        -0.5f,-0.5f,-0.5f,  0,0,1,   0.5f,-0.5f,-0.5f,  0,0,1,   0.5f,-0.5f, 0.5f,  0,0,1,
         0.5f,-0.5f, 0.5f,  0,0,1,  -0.5f,-0.5f, 0.5f,  0,0,1,  -0.5f,-0.5f,-0.5f,  0,0,1
    };

    unsigned int VBO;
    glGenVertexArrays(1, &VAOCubo);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAOCubo);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void openGlInit()
{
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glEnable(GL_DEPTH_TEST);
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Cubo Azul", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    openGlInit();
    // Añadir junto a shaderProgram al inicio del fichero
    GLuint shaderNegro;

    // En main(), después de cargar shaderProgram:
    shaderProgram = setShaders("shader.vert", "shader.frag");
    shaderNegro   = setShaders("shader.vert", "shaderNegro.frag");
    dibujaCubo();

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(shaderProgram);

        glm::mat4 model(1.0f);
        model = glm::rotate(model, rotationX, glm::vec3(1, 0, 0));
        model = glm::rotate(model, rotationY, glm::vec3(0, 1, 0));

        glUniformMatrix4fv(
            glGetUniformLocation(shaderProgram, "model"),
            1, GL_FALSE, glm::value_ptr(model)
        );

        glBindVertexArray(VAOCubo);

        // PASADA 1 — relleno azul, shader normal, z-buffer activo
        glEnable(GL_DEPTH_TEST);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glUseProgram(shaderProgram);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glDrawArrays(GL_TRIANGLES, 0, 36);
        
        // PASADA 2 — wireframe negro, shader negro, z-buffer desactivado
        glDisable(GL_DEPTH_TEST);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glUseProgram(shaderNegro);
        glUniformMatrix4fv(glGetUniformLocation(shaderNegro, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glDrawArrays(GL_TRIANGLES, 0, 36);
        
        // Restaurar
        glEnable(GL_DEPTH_TEST);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAOCubo);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float speed = 0.01f;
    if (glfwGetKey(window, GLFW_KEY_UP)    == GLFW_PRESS) rotationX += speed;
    if (glfwGetKey(window, GLFW_KEY_DOWN)  == GLFW_PRESS) rotationX -= speed;
    if (glfwGetKey(window, GLFW_KEY_LEFT)  == GLFW_PRESS) rotationY += speed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) rotationY -= speed;
}