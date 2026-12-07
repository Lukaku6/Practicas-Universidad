#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <BibliotecasCurso/lecturaShader_0_9.h>
#include <stdio.h>
#include "esfera.h"
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define GL_PI 3.14f
#define RADIO 0.5f
#define GradosToRadianes 0.0175f
#define distancia 100            

#define STB_IMAGE_IMPLEMENTATION
#include <BibliotecasCurso/stb_image.h>

// YA NO son constantes fijas: se actualizan cuando la ventana cambia de tamaño
unsigned int SCR_WIDTH  = 800;
unsigned int SCR_HEIGHT = 600;

int camaraMode = 3; // 1=primera persona, 2=tercera persona, 3=exterior/cenital

void processInput(GLFWwindow* window);

extern GLuint setShaders(const char* nVertx, const char* nFrag);
GLuint shaderProgram;

/*
Definimos la estructura que va a definir todas las características de los objetos que componen la grúa
*/
typedef struct {
    float px, py, pz;       // coordenadas en x,y,z
    float angulo_trans;     // angulo de rotacion del objeto
    float velocidad;        // solo usado para la base
    float sx, sy, sz;       // escala para deformar el cubo base
    unsigned int VAO;       // VAO de cada objeto
    int textura;
} objeto;

objeto base         = {  0,  1.5f, 0.5f,  0, 0, 10.0f, 2.0f,  4.0f, 0, 0 };
objeto cabina       = {  5,  1.0f,    0,  0, 0,  2.0f, 3.0f,  4.0f, 0, 0 };
objeto Articulacion = { -0.4f, 0.4f, 0, 25, 0,  1.0f, 1.0f,  1.0f, 0, 0 };
objeto Brazo        = {  0,  3.0f,   0,  0, 0,  0.5f, 6.0f,  0.5f, 0, 0 };

int hierba;
int arbustos;
int metal;
int cielo; // textura del cielo para la skysphere

// Posicion de la luz de trabajo (punta del brazo) - se actualiza en Display()
glm::vec3 luzBrazoPosicion(0.0f);
glm::vec3 luzBrazoDireccion(0.0f, -1.0f, 0.0f); // siempre apunta al suelo

//pq cambiando el angulo trans de la articulacion, cambia la inclinacion del brazo?
//lo veremos más adelante en el Display, pero basicamente es porque la posicion del brazo la determina la articulacion

//en los escalados de los objetos, estamos haciendo el objeto girado, poniendo ancho 10 en lugar de largo 10, por lo que luego habria que hacer
//-90 en la funcion que determina el movimiento basándose en el ángulo, ya que sino se movería de lado

// definimos los VAO que vamos a necesitar
unsigned int VAOSuelo;
unsigned int VAOCubo;
unsigned int VAOEsfera;
unsigned int VAOArbusto;
unsigned int VAOCristal;

double lastTime   = 0.0; // guarda el momento del frame anterior
double currentTime;      // guarda el momento actual
float  lapsoTime  = 0.0f;// diferencia entre lastTime y currentTime
int    nbFrames   = 0;   // contamos numero de frames por segundo

GLfloat anguloRueda = 0.0f;

float alpha = 0.3f;
float beta  = 0.5f;

// callback que GLFW llama cada vez que la ventana cambia de tamaño,
// incluyendo al entrar y salir de pantalla completa
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    SCR_WIDTH  = width;
    SCR_HEIGHT = height;
    glViewport(0, 0, width, height); // actualizamos el viewport para que OpenGL use toda la ventana
}


void tiempo() // nos permite conocer los frames por segundo y tener referencias temporales
{
    static float unSegundo = 0;
    currentTime = glfwGetTime();
    nbFrames++;
    lapsoTime   = (float)(currentTime - lastTime);
    unSegundo  += lapsoTime;
    if (unSegundo >= 1.0f) {
        printf("%f frame/s\n", (float)nbFrames);
        nbFrames  = 0;
        unSegundo = 0;
    }
    lastTime = currentTime;
}


void movimiento() // modificada para que la grua frene cuando dejo de pulsar W o S
{
    base.px += base.velocidad * sin(base.angulo_trans * GradosToRadianes) * lapsoTime;
    base.pz += base.velocidad * cos(base.angulo_trans * GradosToRadianes) * lapsoTime;

    /*
    Lo que hacemos es actualizar la posicion del plano por el que se desplaza, que es el plano XZ

    Formulas:
    movimiento = velocidad * direccion.
    posicion nueva = posicion antigua + movimiento*tiempo

    Hago la conversion a radianes porque sin y cos trabajan con radianes pero yo estoy en grados
    */

    base.velocidad *= 0.92f; // provoca la deceleracion de la grua disminuyendo su velocidad constantemente

    anguloRueda += base.velocidad * 0.1f; // las ruedas giran en proporcion a la velocidad de la base.
    // El 0.1 es de tanteo para que el giro sea acorde a la distancia recorrida

    if (anguloRueda > 360) anguloRueda -= 360;
    // la rueda solo puede girar 360º, asi que se reinicia cuando sigue girando

    if (Articulacion.angulo_trans > 80.0f) Articulacion.angulo_trans = 80.0f;
    if (Articulacion.angulo_trans <  0.0f) Articulacion.angulo_trans =  0.0f;
    // limitamos el angulo de inclinacion del brazo a traves de la articulacion
}


void Cubo()
{
    float vertices[] = {
        // pos              color   normal   UV
        -0.5f,-0.5f, 0.5f,  1,0,0,  0,0,1,  0,0,
         0.5f,-0.5f, 0.5f,  1,0,0,  0,0,1,  1,0,
         0.5f, 0.5f, 0.5f,  1,0,0,  0,0,1,  1,1,
         0.5f, 0.5f, 0.5f,  1,0,0,  0,0,1,  1,1,
        -0.5f, 0.5f, 0.5f,  1,0,0,  0,0,1,  0,1,
        -0.5f,-0.5f, 0.5f,  1,0,0,  0,0,1,  0,0,

         0.5f,-0.5f,-0.5f,  1,0,0,  0,0,-1,  0,0,
        -0.5f,-0.5f,-0.5f,  1,0,0,  0,0,-1,  1,0,
        -0.5f, 0.5f,-0.5f,  1,0,0,  0,0,-1,  1,1,
        -0.5f, 0.5f,-0.5f,  1,0,0,  0,0,-1,  1,1,
         0.5f, 0.5f,-0.5f,  1,0,0,  0,0,-1,  0,1,
         0.5f,-0.5f,-0.5f,  1,0,0,  0,0,-1,  0,0,

        -0.5f,-0.5f,-0.5f,  1,0,0,  -1,0,0,  0,0,
        -0.5f,-0.5f, 0.5f,  1,0,0,  -1,0,0,  1,0,
        -0.5f, 0.5f, 0.5f,  1,0,0,  -1,0,0,  1,1,
        -0.5f, 0.5f, 0.5f,  1,0,0,  -1,0,0,  1,1,
        -0.5f, 0.5f,-0.5f,  1,0,0,  -1,0,0,  0,1,
        -0.5f,-0.5f,-0.5f,  1,0,0,  -1,0,0,  0,0,

         0.5f,-0.5f, 0.5f,  1,0,0,  1,0,0,  0,0,
         0.5f,-0.5f,-0.5f,  1,0,0,  1,0,0,  1,0,
         0.5f, 0.5f,-0.5f,  1,0,0,  1,0,0,  1,1,
         0.5f, 0.5f,-0.5f,  1,0,0,  1,0,0,  1,1,
         0.5f, 0.5f, 0.5f,  1,0,0,  1,0,0,  0,1,
         0.5f,-0.5f, 0.5f,  1,0,0,  1,0,0,  0,0,

        -0.5f, 0.5f, 0.5f,  1,0,0,  0,1,0,  0,0,
         0.5f, 0.5f, 0.5f,  1,0,0,  0,1,0,  1,0,
         0.5f, 0.5f,-0.5f,  1,0,0,  0,1,0,  1,1,
         0.5f, 0.5f,-0.5f,  1,0,0,  0,1,0,  1,1,
        -0.5f, 0.5f,-0.5f,  1,0,0,  0,1,0,  0,1,
        -0.5f, 0.5f, 0.5f,  1,0,0,  0,1,0,  0,0,

        -0.5f,-0.5f,-0.5f,  1,0,0,  0,-1,0,  0,0,
         0.5f,-0.5f,-0.5f,  1,0,0,  0,-1,0,  1,0,
         0.5f,-0.5f, 0.5f,  1,0,0,  0,-1,0,  1,1,
         0.5f,-0.5f, 0.5f,  1,0,0,  0,-1,0,  1,1,
        -0.5f,-0.5f, 0.5f,  1,0,0,  0,-1,0,  0,1,
        -0.5f,-0.5f,-0.5f,  1,0,0,  0,-1,0,  0,0,
    };

    unsigned int VBO;
    glGenVertexArrays(1, &VAOCubo);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAOCubo);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(6*sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(9*sizeof(float)));
    glEnableVertexAttribArray(3);

    glBindVertexArray(0);
    glDeleteBuffers(1, &VBO);
}

void Cristal()
{
    // Cuatro planos orientados para cada cara de la cabina
    float vertices[] = {
        // CARA FRONTAL (normal +Z)
        -0.5f,-0.5f, 0.5f,  0.7f,0.9f,1.0f,  0,0,1,  0,0,
         0.5f,-0.5f, 0.5f,  0.7f,0.9f,1.0f,  0,0,1,  1,0,
         0.5f, 0.5f, 0.5f,  0.7f,0.9f,1.0f,  0,0,1,  1,1,
         0.5f, 0.5f, 0.5f,  0.7f,0.9f,1.0f,  0,0,1,  1,1,
        -0.5f, 0.5f, 0.5f,  0.7f,0.9f,1.0f,  0,0,1,  0,1,
        -0.5f,-0.5f, 0.5f,  0.7f,0.9f,1.0f,  0,0,1,  0,0,
        // CARA TRASERA (normal -Z)
         0.5f,-0.5f,-0.5f,  0.7f,0.9f,1.0f,  0,0,-1,  0,0,
        -0.5f,-0.5f,-0.5f,  0.7f,0.9f,1.0f,  0,0,-1,  1,0,
        -0.5f, 0.5f,-0.5f,  0.7f,0.9f,1.0f,  0,0,-1,  1,1,
        -0.5f, 0.5f,-0.5f,  0.7f,0.9f,1.0f,  0,0,-1,  1,1,
         0.5f, 0.5f,-0.5f,  0.7f,0.9f,1.0f,  0,0,-1,  0,1,
         0.5f,-0.5f,-0.5f,  0.7f,0.9f,1.0f,  0,0,-1,  0,0,
        // CARA IZQUIERDA (normal -X)
        -0.5f,-0.5f,-0.5f,  0.7f,0.9f,1.0f,  -1,0,0,  0,0,
        -0.5f,-0.5f, 0.5f,  0.7f,0.9f,1.0f,  -1,0,0,  1,0,
        -0.5f, 0.5f, 0.5f,  0.7f,0.9f,1.0f,  -1,0,0,  1,1,
        -0.5f, 0.5f, 0.5f,  0.7f,0.9f,1.0f,  -1,0,0,  1,1,
        -0.5f, 0.5f,-0.5f,  0.7f,0.9f,1.0f,  -1,0,0,  0,1,
        -0.5f,-0.5f,-0.5f,  0.7f,0.9f,1.0f,  -1,0,0,  0,0,
        // CARA DERECHA (normal +X)
         0.5f,-0.5f, 0.5f,  0.7f,0.9f,1.0f,  1,0,0,  0,0,
         0.5f,-0.5f,-0.5f,  0.7f,0.9f,1.0f,  1,0,0,  1,0,
         0.5f, 0.5f,-0.5f,  0.7f,0.9f,1.0f,  1,0,0,  1,1,
         0.5f, 0.5f,-0.5f,  0.7f,0.9f,1.0f,  1,0,0,  1,1,
         0.5f, 0.5f, 0.5f,  0.7f,0.9f,1.0f,  1,0,0,  0,1,
         0.5f,-0.5f, 0.5f,  0.7f,0.9f,1.0f,  1,0,0,  0,0,
    };

    unsigned int VBO;
    glGenVertexArrays(1, &VAOCristal);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAOCristal);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(6*sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(9*sizeof(float)));
    glEnableVertexAttribArray(3);

    glBindVertexArray(0);
    glDeleteBuffers(1, &VBO);
}

void Arbusto() //basicamente hacemos lo mismo que en Cubo pero con una cara en lugar de con 6.
{
    unsigned int VBO, EBO;

    float vertices[] = {
    //  Posiciones          Colores           Normales          UV
        -.5f, -0.5f, .0f,   1.0, 1.0, 1.0,   0.0f, .0f, 1.0f,   0, 0,
         .5f, -0.5f, .0f,   1.0, 1.0, 1.0,   0.0f, .0f, 1.0f,   1, 0,
         .5f,  0.5f, .0f,   1.0, 1.0, 1.0,   0.0f, .0f, 1.0f,   1, 1,
         .5f,  0.5f, .0f,   1.0, 1.0, 1.0,   0.0f, .0f, 1.0f,   1, 1,
        -.5f,  0.5f, .0f,   1.0, 1.0, 1.0,   0.0f, .0f, 1.0f,   0, 1,
        -.5f, -0.5f, .0f,   1.0, 1.0, 1.0,   0.0f, .0f, 1.0f,   0, 0
    };

    glGenVertexArrays(1, &VAOArbusto);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAOArbusto);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float)));
    glEnableVertexAttribArray(3);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}


void Suelo() //basicamente cuadrados en el suelo
{
    float vertices[] = {
        -.5f, 0.0f,  .5f,   0,1,0,  0,1,0,  0,  0,
         .5f, 0.0f,  .5f,   0,1,0,  0,1,0,  1,  0,
         .5f, 0.0f, -.5f,   0,1,0,  0,1,0,  1, 1,
        -.5f, 0.0f,  .5f,   0,1,0,  0,1,0,  1, 1,
         .5f, 0.0f, -.5f,   0,1,0,  0,1,0,  0,  1,
        -.5f, 0.0f, -.5f,   0,1,0,  0,1,0,  0,   0
    };

    unsigned int VBO;
    glGenVertexArrays(1, &VAOSuelo);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAOSuelo);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(6*sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(9*sizeof(float)));
    glEnableVertexAttribArray(3);

    glBindVertexArray(0);
    glDeleteBuffers(1, &VBO);
}


void esfera()
{
    unsigned int VBO;
    glGenVertexArrays(1, &VAOEsfera);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAOEsfera);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_esfera), vertices_esfera, GL_STATIC_DRAW);

    // stride 8: pos(3) + uv(2) + normal(3)
    
    // slot 0 → posición, igual que antes
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // slot 1 → color: no existe en esfera.h, apuntamos a pos como dummy
    // el shader solo lo usa si usaTextura=0, y para el cielo siempre será 1
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);

    // slot 2 → normal, offset 5 (después de pos+uv)
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)(5*sizeof(float)));
    glEnableVertexAttribArray(2);

    // slot 3 → UV, offset 3 (después de pos)  ← ESTE ERA EL BUG PRINCIPAL
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(3);

    glBindVertexArray(0);
    glDeleteBuffers(1, &VBO);
}

/*
Estas funciones no hacen más que definir las figuras que necesitamos y asociarles un VAO adecuado

La esfera importa los vértices del archivo esfera.h, que pone como público al importarla, el array vertices_esfera,
que es al que llamamos al hacer glBufferData

La esfera necesita normales por vértice al no ser una superficie plana, mientras que en el cubo podemos usar
normales por cara porque todos los vértices de una cara tienen la misma normal. En las esquinas del cubo
convergen 6 vértices de cada vez, de ahí que sean 36 el total.

La regla de la mano derecha permite orientar el triángulo para determinar cara frontal y trasera.

En resumen, cubo y esfera se escalan y deforman posteriormente para generar las distintas partes de la grúa.
*/


void Camara()
{
    // en projLoc almacenamos el identificador del uniform projection del vertex shader
    unsigned int projLoc = glGetUniformLocation(shaderProgram, "projection");

    // creo la matriz de proyeccion
    glm::mat4 projection = glm::perspective(glm::radians(45.0f),
                              (float)SCR_WIDTH/(float)SCR_HEIGHT, 1.0f, 4000.0f);
    // campos: campo de vision estandar, ratio de aspecto, plano cercano y lejano (renderiza entre 1 y 4000)

    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

    unsigned int viewLoc = glGetUniformLocation(shaderProgram, "view");
    glm::mat4 view(1.0f);

    // calculamos la direccion a la que apunta la grua en el plano XZ
    // es el mismo calculo que usamos en movimiento() para desplazarla
    float dirX = sin(base.angulo_trans * GradosToRadianes);
    float dirZ = cos(base.angulo_trans * GradosToRadianes);

    if (camaraMode == 1)
    {
        // PRIMERA PERSONA: ojo encima de la cabina mirando hacia donde avanza la grua
        // el eye se coloca un poco adelantado respecto al centro de la base y a la altura
        // de la cabina del conductor. El target mira lejos en la misma direccion de marcha
        glm::vec3 eye(
            base.px + dirX * 2.0f,
            base.py + 3.5f,           // altura aproximada de la cabina
            base.pz + dirZ * 2.0f
        );
        glm::vec3 target(
            base.px + dirX * 20.0f,  // mira lejos en la direccion de avance
            base.py + 3.5f,
            base.pz + dirZ * 20.0f
        );
        view = glm::lookAt(eye, target, glm::vec3(0, 1, 0));
    }
    else if (camaraMode == 2)
    {
        // TERCERA PERSONA: camara detras y arriba de la grua, sigue al vehiculo
        // usamos -dirX y -dirZ para colocarnos detras de la direccion de avance
        // el target apunta al centro de la grua para que siempre este en pantalla
        float distTercera = 30.0f;
        glm::vec3 eye(
            base.px - dirX * distTercera,
            base.py + 15.0f,
            base.pz - dirZ * distTercera
        );
        glm::vec3 target(base.px, base.py + 2.0f, base.pz);
        view = glm::lookAt(eye, target, glm::vec3(0, 1, 0));
    }
    else
    {
        // EXTERIOR/CENITAL: camara orbital con alpha y beta (la que ya teniamos)
        // Beta sube o baja respecto al plano de la esfera.
        // alpha gira alrededor del eje central de la esfera.
        // La posicion de la camara se calcula con el radio (distancia) y dos angulos.
        view = glm::lookAt(
            glm::vec3((float)distancia * sin(alpha) * cos(beta),
                      (float)distancia * sin(beta),
                      (float)distancia * cos(alpha) * cos(beta)),
            glm::vec3(0, 0, 0),  // mira al origen
            glm::vec3(0, 1, 0)   // arriba es el eje Y
        );
        // argumentos de lookAt: posicion camara, punto a mirar, vector arriba
    }

    // enviamos el uniform al vertex shader
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}


void DibujarRuedas()
{
    // creamos los indices de los uniforms que reciben los shaders
    unsigned int MmodelLoc = glGetUniformLocation(shaderProgram, "Mmodel");
    unsigned int colorLoc  = glGetUniformLocation(shaderProgram, "Color");

    glm::mat4 transform(1.0f); // creo matriz identidad
    glm::mat4 stack;

    // ruedas sin textura, color negro
    glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0.0f, 0.0f, 0.0f)));

    
    glUniform1i(glGetUniformLocation(shaderProgram, "usaTextura"), 0);

    // coloco la grua basandome en la posicion de la base
    transform = glm::translate(transform, glm::vec3(base.px, base.py, base.pz));

    // la roto 90 grados para que se ponga recta ya que la definí de lado
    transform = glm::rotate(transform,
                            (float)((base.angulo_trans - 90) * GradosToRadianes),
                            glm::vec3(0,1,0));
    stack = transform;

    float posRuedas[4][3] = { // 4 ruedas de 3 campos: posiciones x,y,z
        { 3.5f, -0.5f,  2.0f },
        { 3.5f, -0.5f, -2.0f },
        {-3.5f, -0.5f,  2.0f },
        {-3.5f, -0.5f, -2.0f },
    };

    for (int i = 0; i < 4; i++) { // por cada iteracion se dibuja una rueda
        transform = stack;
        transform = glm::translate(transform, glm::vec3(posRuedas[i][0], posRuedas[i][1], posRuedas[i][2]));

        transform = glm::rotate(transform, -anguloRueda * GradosToRadianes, glm::vec3(0,0,1));
        // eje Z porque queremos que gire como una rueda literal
        // -anguloRueda se actualiza cada frame en movimiento()

        transform = glm::scale(transform, glm::vec3(1.5f, 1.5f, 1.5f));
        // escala similar a la cabina (2,3,4) para que las ruedas sean proporcionales

        glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(transform));
        glBindVertexArray(VAOCubo);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
}




/*
lo de que el codigo ponga translate, rotate, scale pero en realidad el objeto realice scale-rotate-translate
es por la multiplicacion de matrices. Esto es una propiedad de las matrices.

que en la realidad se haga en este orden tiene logica:
primero le pongo el tamaño deseado para que todos los objetos esten en armonia antes de moverlos
despues los roto sobre el 0,0,0 para orientarlos
finalmente los ubico en la posicion que les corresponde

Todo eso tras haber orientado la cabina correctamente y haberla posicionado donde corresponde
*/


void DibujarArbusto()
{
    glDisable(GL_CULL_FACE); // el plano del arbusto es plano, necesitamos ver ambas caras, desactivamos el culling.

    //inicializo los indices de los unifors que reciben los shaders, teniendo en cuenta que vamos a usar el VAOarbusto

    unsigned int MmodelLoc = glGetUniformLocation(shaderProgram, "Mmodel");
    unsigned int colorLoc  = glGetUniformLocation(shaderProgram, "Color");



    glBindVertexArray(VAOArbusto);
    glActiveTexture(GL_TEXTURE0); //esta linea activa la unidad de textura 0. A partir, lo que hagamos con las texturas afecta solo sobre este slot
    glBindTexture(GL_TEXTURE_2D, arbustos);
    glUniform1i(glGetUniformLocation(shaderProgram, "usaTextura"), 1); //esta es el booleano que indica si se usa textura o no. Siempre que mandamos algo al fragment shader
    //actuará distinto dependiendo de este booleano

    float posiciones[4][3] = { //guardamos donde queremos ubicar estos arbustos.
        { 15, 2,  15 },
        {-15, 2,  15 },
        { 15, 2, -15 },
        {-15, 2, -15 },
    };
    float escalas[4][2] = { {4,8}, {4,8}, {4,8}, {4,8} };

    for (int i = 0; i < 4; i++) { //bucle para que a partir de las posiciones y de las escalas, se dibujen los 4 arbustos
        glm::mat4 transform = glm::mat4(1.0f);
        transform = glm::translate(transform, glm::vec3(posiciones[i][0], posiciones[i][1], posiciones[i][2]));
        transform = glm::scale(transform, glm::vec3(escalas[i][0], escalas[i][1], 1.0f)); //el 1 es pq no tiene profundidad por ser un plano

        glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(transform)); //lo envio al vertex shader
        glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(1.0f, 1.0f, 1.0f))); //le paso color por pasarle algo pero en realidad no se va a usar porque el booleano de textura es 1, asi que el fragment shader usará la textura y no el color
        glDrawArrays(GL_TRIANGLES, 0, 6);
    }

    glEnable(GL_CULL_FACE); //vuelvo a activar culling
}

void DibujarCristalesCabina(glm::mat4 stackBase,unsigned int MmodelLoc,unsigned int colorLoc,unsigned int usaTexLoc)
{

// Activamos el blending para transparencia real por alpha

glEnable(GL_BLEND);
glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

// Con esto: pixel_final = color_cristal * alpha + color_fondo * (1 - alpha)
// Un alpha de 0.3 deja pasar el 70% del fondo, simulando vidrio

glDisable(GL_CULL_FACE); // necesario para ver los cristales desde dentro y fuera

glUniform1i(usaTexLoc, 0); // sin textura: usamos el color directamente

glUniform1f(glGetUniformLocation(shaderProgram, "alphaObj"), 0.6f); 

// Heredamos la jerarquía de la base igual que la cabina opaca,
// y aplicamos las mismas transformaciones que en DibujarObjeto para cabina

glm::mat4 M = stackBase;
M = glm::translate(M, glm::vec3(cabina.px, cabina.py, cabina.pz));
M = glm::rotate(M, (float)(cabina.angulo_trans * GradosToRadianes), glm::vec3(1,0,0));

// Escalamos igual que la cabina para que los cristales coincidan exactamente
// con sus caras, pero ligeramente más grandes (1.01) para evitar z-fighting
M = glm::scale(M, glm::vec3(cabina.sx * 1.01f, cabina.sy * 1.01f, cabina.sz * 1.01f));

glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(M));


glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0.7f, 0.9f, 1.0f)));

glBindVertexArray(VAOCristal);
glDrawArrays(GL_TRIANGLES, 0, 24); // 4 caras × 6 vértices

glUniform1f(glGetUniformLocation(shaderProgram, "alphaObj"), 1.0f);

glDisable(GL_BLEND);
glEnable(GL_CULL_FACE);
}


void luz()
{
    // Focos delanteros 
    

    //estos angulos son los mismos que usamos para mover la grua, asi que la direccion de los focos siempre va a ser hacia donde se mueve la grua
    float dirX = sin(base.angulo_trans * GradosToRadianes);
    float dirZ = cos(base.angulo_trans * GradosToRadianes);

    glm::vec3 origenFoco(
        base.px + dirX * 2.0f,  // afecta como se ve la luz cuando desplazamo sla grua a derecha o a la izquierda
        base.py + 2.0f,          // altura de los faros mas altos que la base
        base.pz + dirZ * 1.0f   //pongo el foco mas por delante o mas por detras de la base de la grua 
    );

    unsigned int lightLoc = glGetUniformLocation(shaderProgram, "lightColor");
    glUniform3f(lightLoc, 1.0f, 1.0f, 1.0f); // blanco puro para maxima intensidad

    unsigned int lightPosLoc = glGetUniformLocation(shaderProgram, "lightPos");
    glUniform3fv(lightPosLoc, 1, glm::value_ptr(origenFoco));

    unsigned int lightDirLoc = glGetUniformLocation(shaderProgram, "luzDir");
    glUniform3f(lightDirLoc, dirX, -0.3f, dirZ); // adelante y ligeramente hacia abajo

    unsigned int viewPosLoc = glGetUniformLocation(shaderProgram, "viewPos");
    glUniform3f(viewPosLoc, base.px, base.py, base.pz);

    // luz trabajo brazo


    // luzBrazoPosicion y luzBrazoDireccion se calculan en Display() a partir
    // de la matriz del brazo, para que sigan su movimiento


    //aqui solo mandamos el uniform
    unsigned int luzBrazoPosLoc = glGetUniformLocation(shaderProgram, "luzBrazoPos");
    glUniform3fv(luzBrazoPosLoc, 1, glm::value_ptr(luzBrazoPosicion));

    unsigned int luzBrazoDirLoc = glGetUniformLocation(shaderProgram, "luzBrazoDir");
    glUniform3fv(luzBrazoDirLoc, 1, glm::value_ptr(luzBrazoDireccion));
}


int Texturas(const char* nombreTex)
{
    GLuint textura;
    glGenTextures(1, &textura);
    glBindTexture(GL_TEXTURE_2D, textura);

//GL_REPEAT: Si la coordenada de textura es mayor a 1.0 (el borde de la imagen), la textura se repite
//GL_LINEAR: Es el filtrado. Si el objeto está muy lejos o muy cerca, OpenGL interpolará los colores para que no se vea "pixelado"

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


//Las imágenes suelen guardar el píxel (0,0) arriba a la izquierda, pero OpenGL lo espera abajo a la izquierda. de no hacerlo, imagen al reves

    stbi_set_flip_vertically_on_load(1); 

    int ancho, alto, Canales; //Canales es el numero de canales de la imagen, por ejemplo 3 para RGB y 4 para RGBA


    unsigned char* data = stbi_load(nombreTex, &ancho, &alto, &Canales, 0);

    //Abre el archivo, lee los píxeles y los guarda en un array de la memoria RAM llamado data.
    if (data) {
        GLenum formato = (Canales == 4) ? GL_RGBA : GL_RGB; //si tiene canal alpha, usamos GL_RGBA, si no, GL_RGB
        glTexImage2D(GL_TEXTURE_2D, 0, formato, ancho, alto, 0, formato, GL_UNSIGNED_BYTE, data);
    } else {
        printf("Error al cargar textura: %s\n", nombreTex);
    }
    stbi_image_free(data); //liberamos la memoria de la imagen cargada
    return textura;
}


void DibujarCielo()
{

    //ubicamos los uniforms q reciben los shaders para posteriormente enviarles las cosas desde el VAOesfera

    unsigned int MmodelLoc = glGetUniformLocation(shaderProgram, "Mmodel");
    unsigned int colorLoc  = glGetUniformLocation(shaderProgram, "Color");
    unsigned int usaTexLoc = glGetUniformLocation(shaderProgram, "usaTextura");

    glDepthMask(GL_FALSE);
    glDisable(GL_CULL_FACE);


    
    // nos aseguramos de que la unidad 0 está activa y bindeada
    glActiveTexture(GL_TEXTURE0); //todo lo que hadamos sobre las texturas empezara a afectar a esta unidad de textura


    glBindTexture(GL_TEXTURE_2D, cielo); //cargo la textura de cielo, la cual habia asociado a esta variable en el main

    glUniform1i(glGetUniformLocation(shaderProgram, "ourTexture"), 0); 


/*
El Fragment Shader llama al sampler cada vez que necesita saber de qué color es un punto específico de la superficie que está dibujando. El sampler toma las 
coordenadas de textura (UV) de ese punto, las usa para buscar el color correspondiente en la imagen de la textura y devuelve ese color al Fragment Shader.

Van moviendose por U,V decimales, y el sampler devuelve el color de la textura en ese punto. El Fragment Shader luego usa ese color para determinar el color final del píxel que se va a dibujar en la pantalla.
*/


    glUniform1i(usaTexLoc, 1);//activamos el booleano que dibuja con textura
    glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(1.0f, 1.0f, 1.0f)));


//escalo y roto la esfera para que se comporte como la cúpula de la skysphere. Rotar no es estrictamente necesario pero tiene brecha la esfera y la puse dnd menos molesta

    glm::mat4 Mmodel = glm::mat4(1.0f);
    Mmodel = glm::rotate(Mmodel, glm::radians(-90.0f), glm::vec3(1, 0, 0)); 

    Mmodel = glm::scale(Mmodel, glm::vec3(3000.0f, 3000.0f, 3000.0f));
    glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));

    glBindVertexArray(VAOEsfera);
    glDrawArrays(GL_TRIANGLES, 0, 1080);

    glDepthMask(GL_TRUE); //esto es para que el cielo no oculte los objetos de la escena, al dibujar el cielo desactivamos la escritura en el depth buffer para que no afecte a los objetos posteriores. Si no lo hacemos, el cielo se dibuja primero y luego los objetos, pero como el cielo es una esfera gigante, su profundidad es menor que la de los objetos, por lo que el depth test descarta los píxeles de los objetos y solo se ve el cielo. Al reactivar la escritura en el depth buffer después de dibujar el cielo, permitimos que los objetos posteriores se dibujen correctamente y no sean descartados por el depth test.

    //activamos ahora el culling pa no afectar al resto de elementos, pero este no podia tener el culling activado pq no veriamos la cara interior
    glEnable(GL_CULL_FACE);
}



// Dibuja un objeto de la grúa aplicando jerarquía TRS.
// Devuelve la matriz PRE-ESCALA para que los hijos puedan heredarla como parent.
glm::mat4 DibujarObjeto(
    objeto&       obj,
    glm::mat4     parent,
    glm::vec3     color,
    glm::vec3     ejeRotacion,
    int           numVertices,
    unsigned int  MmodelLoc,
    unsigned int  colorLoc,
    unsigned int  usaTexLoc,
    int           textura = 0,
    float         anguloOffset = 0.0f   // para el -90 de la base
)
{
    glm::mat4 M = parent;
    M = glm::translate(M, glm::vec3(obj.px, obj.py, obj.pz));
    M = glm::rotate(M, (float)((obj.angulo_trans + anguloOffset) * GradosToRadianes), ejeRotacion);

    glm::mat4 preScale = M;

    M = glm::scale(M, glm::vec3(obj.sx, obj.sy, obj.sz));

    if (textura != 0) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textura);
        glUniform1i(usaTexLoc, 1);
    } else {
        glUniform1i(usaTexLoc, 0);
    }

    glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(M));
    glUniform3fv(colorLoc, 1, glm::value_ptr(color));
    glBindVertexArray(obj.VAO);
    glDrawArrays(GL_TRIANGLES, 0, numVertices);

    return preScale;
}

void Display()
{
    glUseProgram(shaderProgram);

    unsigned int MmodelLoc = glGetUniformLocation(shaderProgram, "Mmodel");
    unsigned int colorLoc  = glGetUniformLocation(shaderProgram, "Color");
    unsigned int usaTexLoc = glGetUniformLocation(shaderProgram, "usaTextura");

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    Camara();
    luz();
    glUniform1f(glGetUniformLocation(shaderProgram, "alphaObj"), 1.0f); 

    glActiveTexture(GL_TEXTURE0);
    glUniform1i(glGetUniformLocation(shaderProgram, "ourTexture"), 0);

    // ── ENTORNO ───────────────────────────────────────────────────
    DibujarCielo();

    // suelo: mosaico 20x20 baldosas
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, hierba);
    glUniform1i(usaTexLoc, 1);
    glBindVertexArray(VAOSuelo);

    for (int ix = -10; ix < 10; ix++) {
        for (int iz = -10; iz < 10; iz++) {
            glm::mat4 Mmodel = glm::mat4(1.0f);
            Mmodel = glm::translate(Mmodel, glm::vec3(ix * 10.0f + 5.0f, 0.0f, iz * 10.0f + 5.0f));
            Mmodel = glm::scale(Mmodel, glm::vec3(10.0f, 1.0f, 10.0f));
            glUniformMatrix4fv(MmodelLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));

            glm::vec3 color = ((ix + iz) % 2 == 0)
                ? glm::vec3(0.3f, 0.6f, 0.2f)
                : glm::vec3(0.25f, 0.5f, 0.15f);
            glUniform3fv(colorLoc, 1, glm::value_ptr(color));
            glDrawArrays(GL_TRIANGLES, 0, 6);
        }
    }

    // ── GRÚA (jerarquía mediante DibujarObjeto) ───────────────────
    glm::mat4 identity(1.0f);

    // BASE: rota en Y con corrección -90°, textura metal
    glm::mat4 stackBase = DibujarObjeto(
        base, identity,
        glm::vec3(1, 1, 1),
        glm::vec3(0, 1, 0),
        36,
        MmodelLoc, colorLoc, usaTexLoc,
        metal,
        -90.0f
    );

    // CABINA: hija de base, rota en X, sin textura
    DibujarObjeto(
        cabina, stackBase,
        glm::vec3(1, 0, 0),
        glm::vec3(1, 0, 0),
        36,
        MmodelLoc, colorLoc, usaTexLoc
    );

    // ARTICULACIÓN: hija de base, rota en Z, sin textura
    glm::mat4 stackArtic = DibujarObjeto(
        Articulacion, stackBase,
        glm::vec3(0, 1, 1),
        glm::vec3(0, 0, 1),
        1080,                  // esfera
        MmodelLoc, colorLoc, usaTexLoc
    );

    // BRAZO: calculamos luz ANTES de dibujar para obtener la matriz pre-escala
    // reproducimos las mismas operaciones TRS que haría DibujarObjeto internamente
    {
        glm::mat4 M = stackArtic;
        M = glm::translate(M, glm::vec3(Brazo.px, Brazo.py, Brazo.pz));
        M = glm::rotate(M, (float)(Brazo.angulo_trans * GradosToRadianes), glm::vec3(1, 0, 0));

        // w=1 → punto, se traslada con la matriz
        luzBrazoPosicion  = glm::vec3(M * glm::vec4(0.0f, Brazo.sy * 0.5f, 0.0f, 1.0f));
        // w=0 → vector de dirección, no se traslada
        luzBrazoDireccion = glm::normalize(glm::vec3(M * glm::vec4(0.0f, -1.0f, 0.0f, 0.0f)));
    }

    DibujarObjeto(
        Brazo, stackArtic,
        glm::vec3(1, 0.8f, 0),
        glm::vec3(1, 0, 0),
        36,
        MmodelLoc, colorLoc, usaTexLoc
    );

    // ── RUEDAS Y ARBUSTOS ─────────────────────────────────────────
    DibujarRuedas();
    DibujarArbusto();
    DibujarCristalesCabina(stackBase, MmodelLoc, colorLoc, usaTexLoc);

    glBindVertexArray(0);
}

int main()
{
    /*
    Lo tipico del main: inicializamos glfw, creamos ventana, cargamos glad.
    Ejecutamos Cubo, Suelo, esfera y Arbusto para bindear y configurar los VAOs.
    Cargamos todas las texturas.
    Asignamos VAOs a cada parte de la grua.
    Obtenemos el tiempo inicial y arrancamos el bucle principal.

    El bucle consiste en ejecutar cientos de veces por segundo las funciones de
    input, tiempo, movimiento y dibujado para que en cada fotograma se actualicen
    y dibujen los cambios producidos principalmente por el uso de las teclas.
    */
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Grua", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);

    // registramos el callback para que el viewport se actualice al cambiar tamaño,
    // incluyendo al entrar en pantalla completa con F11 o al maximizar la ventana
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glDisable(GL_CULL_FACE);  // esfera.h tiene winding mixto, desactivamos para no perder caras

    shaderProgram = setShaders("shader.vert", "shader.frag");

    // inicializamos las geometrias y sus VAOs
    Cubo();
    Suelo();
    esfera();
    Arbusto();
    Cristal();

    // cargamos todas las texturas
    hierba      = Texturas("hierba.jpg");
    arbustos    = Texturas("arbusto.png");
    metal       = Texturas("metal.jpg");
    cielo = Texturas("cielo.jpg"); // imagen equirectangular de cielo para la skysphere

    // asignamos VAOs a cada parte de la grua
    base.VAO         = VAOCubo;
    cabina.VAO       = VAOCubo;
    Articulacion.VAO = VAOEsfera;
    Brazo.VAO        = VAOCubo;

    lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window)) // cada iteracion es un frame
    {
        processInput(window);
        tiempo();
        movimiento();
        Display();

        glfwSwapBuffers(window); // intercambiamos front y back buffer (doble buffer de OpenGL)
        // sin esto el front buffer nunca se actualiza con lo que hemos dibujado en el back

        glfwPollEvents(); // revisa si hubo cambios en la ventana o teclas pulsadas
        // actualiza el estado del teclado para que processInput funcione correctamente
    }

    // liberamos VAOs y terminamos programa
    glDeleteVertexArrays(1, &VAOCubo);
    glDeleteVertexArrays(1, &VAOSuelo);
    glDeleteVertexArrays(1, &VAOEsfera);
    glDeleteVertexArrays(1, &VAOArbusto);
    glDeleteVertexArrays(1, &VAOCristal);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}


void processInput(GLFWwindow* window)
{
    // variamos alpha y beta para la camara orbital
    // velocidad y angulo_trans de la base para conduccion
    // angulo de la articulacion para inclinar el brazo

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // seleccion de camara
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) camaraMode = 1; // primera persona
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) camaraMode = 2; // tercera persona
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) camaraMode = 3; // exterior/cenital

    // camara orbital (solo activa en modo 3)
    if (glfwGetKey(window, GLFW_KEY_UP)    == GLFW_PRESS) beta  += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_DOWN)  == GLFW_PRESS) beta  -= 0.01f;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) alpha += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_LEFT)  == GLFW_PRESS) alpha -= 0.01f;

    // limitamos beta para evitar que la camara orbital pase el cenit o el nadir
    // si beta supera ±pi/2 el vector up se invierte y la camara da un rebote brusco
    if (beta >  1.55f) beta =  1.55f;
    if (beta < -1.55f) beta = -1.55f;

    // conduccion
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) base.velocidad += 0.95f;
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) base.velocidad -= 0.95f;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) base.angulo_trans += 0.15f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) base.angulo_trans -= 0.15f;

    // articulacion del brazo (L sube, K baja, limitado en movimiento())
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) Articulacion.angulo_trans += 0.05f;
    if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS) Articulacion.angulo_trans -= 0.05f;
}

/*
Como se dibujan bien las cosas cuando dejan de estar en el 0,0,0?
La clave es el TempStack, mirar el comentario del arbol de jerarquia arriba para entenderlo.
*/


/*
En cuanto a las trasparencias:

Los objetos transparentes deben dibujarse siempre al final, después de todos los opacos. Esto es porque el blending necesita que el depth buffer ya tenga registrado 
lo que hay detrás para mezclar correctamente. Si se dibujara el cristal primero, escribiría su profundidad en el depth buffer y luego el depth test descartaría los objetos 
opacos que deberían verse a través de él.


*/