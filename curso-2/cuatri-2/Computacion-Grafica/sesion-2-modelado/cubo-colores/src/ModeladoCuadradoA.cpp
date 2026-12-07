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

// 0 = relleno, 1 = líneas, 2 = puntos
int drawMode = 0;

// -------------------------------------------------------
// Las 6 caras del cubo, cada cara = 2 triángulos = 6 vértices
// Formato por vértice: x, y, z,  r, g, b
// Normales implícitas por cara (no hace falta atributo extra
// si el ejercicio solo pide color, pero las caras están
// orientadas correctamente para GL_CULL_FACE)
// -------------------------------------------------------
void dibujaCubo()
{
    float v[] = {
        // CARA FRONTAL  Z = +0.5  (normal +Z, sentido antihorario visto desde fuera)
        //vertices en orden      color (RGB)
        -0.5f, -0.5f,  0.5f,   1.0f, 0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,   1.0f, 0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,   1.0f, 0.0f, 0.0f,

        // CARA TRASERA  Z = -0.5  (normal -Z, orden invertido)
         0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,   0.0f, 1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,   0.0f, 1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,   0.0f, 1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 0.0f,

        // CARA IZQUIERDA  X = -0.5  (normal -X)
        -0.5f, -0.5f, -0.5f,   0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,   0.0f, 0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,   0.0f, 0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,   0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,   0.0f, 0.0f, 1.0f,

        // CARA DERECHA  X = +0.5  (normal +X)
         0.5f, -0.5f,  0.5f,   1.0f, 1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,   1.0f, 1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,   1.0f, 1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,   1.0f, 1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,   1.0f, 1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,   1.0f, 1.0f, 0.0f,

        // CARA SUPERIOR  Y = +0.5  (normal +Y)
        -0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 1.0f,
         0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,   1.0f, 0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,   1.0f, 0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,   1.0f, 0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 1.0f,

        // CARA INFERIOR  Y = -0.5  (normal -Y)
        -0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,   0.0f, 1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,   0.0f, 1.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,   0.0f, 1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 1.0f,
    };

    unsigned int VBO;
    glGenVertexArrays(1, &VAOCubo);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAOCubo);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW);

    // Atributo 0: posición
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Atributo 1: color
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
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

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Cubo 3D", NULL, NULL);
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

    shaderProgram = setShaders("shader.vert", "shader.frag");

    dibujaCubo();

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        // Matriz de rotación (igual que en el código de referencia)
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::rotate(model, rotationX, glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, rotationY, glm::vec3(0.0f, 1.0f, 0.0f));

        unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        // Aplicar modo de dibujado según la tecla pulsada
        if      (drawMode == 0) glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        else if (drawMode == 1) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else                    glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);

        glBindVertexArray(VAOCubo);
        glDrawArrays(GL_TRIANGLES, 0, 36);  // 6 caras × 2 triángulos × 3 vértices
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAOCubo);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}

// Teclas flecha -> rotan el cubo. 1/2/3 cambian el modo de dibujado.
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    float speed = 0.01f;
    if (glfwGetKey(window, GLFW_KEY_UP)    == GLFW_PRESS) rotationX += speed;
    if (glfwGetKey(window, GLFW_KEY_DOWN)  == GLFW_PRESS) rotationX -= speed;
    if (glfwGetKey(window, GLFW_KEY_LEFT)  == GLFW_PRESS) rotationY += speed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) rotationY -= speed;

    // Cambiar modo de dibujado
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) drawMode = 0; // relleno
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) drawMode = 1; // líneas
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) drawMode = 2; // puntos
}