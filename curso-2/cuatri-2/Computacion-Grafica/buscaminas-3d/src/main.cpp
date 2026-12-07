#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <BibliotecasCurso/lecturaShader_0_9.h>

#define STB_IMAGE_IMPLEMENTATION
#include <BibliotecasCurso/stb_image.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <cmath>
#include "Board.h"
#include "esfera.h"


//  Constantes
const unsigned int SCR_WIDTH  = 800;
const unsigned int SCR_HEIGHT = 600;
const int MAX_FLAG_LIGHTS = 64;

int gScrWidth  = SCR_WIDTH;
int gScrHeight = SCR_HEIGHT;

// Re-escalado
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    // 1. Ajustamos el Viewport: le decimos a OpenGL qué parte de la ventana usar para dibujar.
    // Sin esto, el dibujo se quedaría en el tamaño original aunque agrandes la ventana.
    glViewport(0, 0, width, height);
  

    // 2. Actualizamos las variables globales para que el bucle de render sepa las nuevas medidas.
    if (width > 0) gScrWidth = width;
    if (height > 0) gScrHeight = height;
}

//  Estado del juego
enum class AppState { MENU, PLAYING, OVER };
AppState appState = AppState::MENU;

//  Variables globales

GLuint shaderProgram;
unsigned int VAOCubo;
unsigned int VAOEsfera;
unsigned int VAOQuad;

// VAOs bandera
unsigned int VAOPalo;    // palo gris
unsigned int VAOTela;    // rectángulo rojo (tela de la bandera)

// Texturas números (índice 0-8)
GLuint texNumeros[9];

// Texturas overlay
GLuint texWin;
GLuint texLose;
GLuint texMenu[3]; //estos son las 3 imagenes de menu, seleccionando dificultad

float limit = glm::radians(89.0f);
float alpha = 0.8f;
float beta = 0.6f;
float distancia = 20.0f;

Board board(8, 8, 10); //filas, columnas, minas

int  selFila = 0;
int  selCol = 0;
bool keyPressed = false;

int menuOpcion = 1;

double lastTime  = 0.0;
double currentTime;
float  lapsoTime = 0.0f;
int nbFrames  = 0;

// Día/noche: 1.0 = día, 0.0 = noche
float dayTime = 1.0f;


void processInput(GLFWwindow* window);
void Display();
void DisplayMenu();
void DisplayOver();
void Cubo();
void esfera();
void PlanoMenus();
void setupBandera();
void dibujaBandera(float px, float pz, unsigned int modelLoc, unsigned int colorLoc, unsigned int useTexLoc, unsigned int isFlagLoc);
void Camara();
void tiempo();
GLuint cargarTextura(const char* ruta);
void dibujarOverlay(GLuint tex, float alphaVal = 1.0f);
void iniciarPartida(int opcion);




void tiempo()
{
    static float unSegundo = 0;
    currentTime  = glfwGetTime();
    nbFrames++;
    lapsoTime = (float)(currentTime - lastTime);
    unSegundo += lapsoTime;
    if (unSegundo >= 1.0f) {
        printf("%f frame/s\n", (float)nbFrames);
        nbFrames  = 0;
        unSegundo = 0;
    }
    lastTime = currentTime;
}


GLuint cargarTextura(const char* ruta)
{
    GLuint id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,     GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,     GL_CLAMP_TO_EDGE); //Esto evita repetir la imagen si las coordenadas UV salen del rango 0..1.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);//Esto hace que la textura se vea suave al escalarse.

    int w, h, nCh;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(ruta, &w, &h, &nCh, 0);
    if (data) {
        GLenum fmt = (nCh == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, fmt, w, h, 0, fmt, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D); //Genera versiones pequeñas para cuando el objeto esté lejos. Mejora rendimiento y calidad.
    } else {
        printf("ERROR: no se pudo cargar %s\n", ruta);
    }
    stbi_image_free(data);
    return id;
}


void esfera()
{
    unsigned int VBO;
    glGenVertexArrays(1, &VAOEsfera);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAOEsfera);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_esfera), vertices_esfera, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float), (void*)(5*sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
    glDeleteBuffers(1, &VBO);
}

//  VAO cubo  (stride 11: pos3 | col3 | norm3 | uv2)

void Cubo()
{
    float vertices[] = {
        // cara delantera
        -0.5f,-0.5f, 0.5f,  1,0,0,  0,0,1,   0,0,
         0.5f,-0.5f, 0.5f,  1,0,0,  0,0,1,   0,0,
         0.5f, 0.5f, 0.5f,  1,0,0,  0,0,1,   0,0,
         0.5f, 0.5f, 0.5f,  1,0,0,  0,0,1,   0,0,
        -0.5f, 0.5f, 0.5f,  1,0,0,  0,0,1,   0,0,
        -0.5f,-0.5f, 0.5f,  1,0,0,  0,0,1,   0,0,
        // cara trasera
         0.5f,-0.5f,-0.5f,  1,0,0,  0,0,-1,  0,0,
        -0.5f,-0.5f,-0.5f,  1,0,0,  0,0,-1,  0,0,
        -0.5f, 0.5f,-0.5f,  1,0,0,  0,0,-1,  0,0,
        -0.5f, 0.5f,-0.5f,  1,0,0,  0,0,-1,  0,0,
         0.5f, 0.5f,-0.5f,  1,0,0,  0,0,-1,  0,0,
         0.5f,-0.5f,-0.5f,  1,0,0,  0,0,-1,  0,0,
        // cara izquierda
        -0.5f,-0.5f,-0.5f,  1,0,0,  -1,0,0,  0,0,
        -0.5f,-0.5f, 0.5f,  1,0,0,  -1,0,0,  0,0,
        -0.5f, 0.5f, 0.5f,  1,0,0,  -1,0,0,  0,0,
        -0.5f, 0.5f, 0.5f,  1,0,0,  -1,0,0,  0,0,
        -0.5f, 0.5f,-0.5f,  1,0,0,  -1,0,0,  0,0,
        -0.5f,-0.5f,-0.5f,  1,0,0,  -1,0,0,  0,0,
        // cara derecha
         0.5f,-0.5f, 0.5f,  1,0,0,  1,0,0,   0,0,
         0.5f,-0.5f,-0.5f,  1,0,0,  1,0,0,   0,0,
         0.5f, 0.5f,-0.5f,  1,0,0,  1,0,0,   0,0,
         0.5f, 0.5f,-0.5f,  1,0,0,  1,0,0,   0,0,
         0.5f, 0.5f, 0.5f,  1,0,0,  1,0,0,   0,0,
         0.5f,-0.5f, 0.5f,  1,0,0,  1,0,0,   0,0,
        // cara superior — UVs reales
        -0.5f, 0.5f, 0.5f,  1,0,0,  0,1,0,   0,0,
         0.5f, 0.5f, 0.5f,  1,0,0,  0,1,0,   1,0,
         0.5f, 0.5f,-0.5f,  1,0,0,  0,1,0,   1,1,
         0.5f, 0.5f,-0.5f,  1,0,0,  0,1,0,   1,1,
        -0.5f, 0.5f,-0.5f,  1,0,0,  0,1,0,   0,1,
        -0.5f, 0.5f, 0.5f,  1,0,0,  0,1,0,   0,0,
        // cara inferior
        -0.5f,-0.5f,-0.5f,  1,0,0,  0,-1,0,  0,0,
         0.5f,-0.5f,-0.5f,  1,0,0,  0,-1,0,  0,0,
         0.5f,-0.5f, 0.5f,  1,0,0,  0,-1,0,  0,0,
         0.5f,-0.5f, 0.5f,  1,0,0,  0,-1,0,  0,0,
        -0.5f,-0.5f, 0.5f,  1,0,0,  0,-1,0,  0,0,
        -0.5f,-0.5f,-0.5f,  1,0,0,  0,-1,0,  0,0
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
}

//  VAO quad overlay

void PlanoMenus()
{
    float q[] = {
        -1,-1, 0,  0,0,0,  0,0,1,  0,0,
         1,-1, 0,  0,0,0,  0,0,1,  1,0,
         1, 1, 0,  0,0,0,  0,0,1,  1,1,
         1, 1, 0,  0,0,0,  0,0,1,  1,1,
        -1, 1, 0,  0,0,0,  0,0,1,  0,1,
        -1,-1, 0,  0,0,0,  0,0,1,  0,0
    };
    unsigned int VBO;
    glGenVertexArrays(1, &VAOQuad);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAOQuad);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(q), q, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(6*sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(9*sizeof(float)));
    glEnableVertexAttribArray(3);

    glBindVertexArray(0);
}


static void bindAttribs11() //nos ahorra escribir el mismo código 3 veces al modelas la bandera
{
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(6*sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11*sizeof(float), (void*)(9*sizeof(float)));
    glEnableVertexAttribArray(3);
}


//  setupBandera
//
//  PALO  : rectángulo gris fino, de Y=0 a Y=0.85
//  TELA  : rectángulo ROJO (como el clásico buscaminas),
//           pegado a la parte superior del palo
//  HALO  : quad grande semitransparente centrado en la bandera;
//           el alpha de cada vértice codifica el gradiente radial
//           (centro opaco, bordes transparentes). El shader lo
//           multiplica por (1-dayTime) para que solo salga de noche.

void setupBandera()
{
    // ── PALO 
    float palo[] = {
        // pos(3)              color(3)=gris     normal    uv
        -0.03f, 0.00f, 0.0f,  0.65f,0.65f,0.65f,  0,0,1,  0,0,
         0.03f, 0.00f, 0.0f,  0.65f,0.65f,0.65f,  0,0,1,  0,0,
         0.03f, 0.85f, 0.0f,  0.65f,0.65f,0.65f,  0,0,1,  0,0,
         0.03f, 0.85f, 0.0f,  0.65f,0.65f,0.65f,  0,0,1,  0,0,
        -0.03f, 0.85f, 0.0f,  0.65f,0.65f,0.65f,  0,0,1,  0,0,
        -0.03f, 0.00f, 0.0f,  0.65f,0.65f,0.65f,  0,0,1,  0,0,
    };
    unsigned int VBOp;
    glGenVertexArrays(1, &VAOPalo);
    glGenBuffers(1, &VBOp);
    glBindVertexArray(VAOPalo);
    glBindBuffer(GL_ARRAY_BUFFER, VBOp);
    glBufferData(GL_ARRAY_BUFFER, sizeof(palo), palo, GL_STATIC_DRAW);
    bindAttribs11();
    glBindVertexArray(0);

    // TELA (rectángulo rojo, junto al palo)
    // De Y=0.55 a Y=0.85, de X=0.03 a X=0.40
    // Color rojo intenso; isFlag=1 en el shader → brilla de noche
    float tela[] = {
        // pos(3)              color(3)=rojo     normal    uv
         0.03f, 0.55f, 0.0f,  1.0f,0.05f,0.05f,  0,0,1,  0,0,
         0.40f, 0.55f, 0.0f,  1.0f,0.05f,0.05f,  0,0,1,  1,0,
         0.40f, 0.85f, 0.0f,  1.0f,0.05f,0.05f,  0,0,1,  1,1,
         0.40f, 0.85f, 0.0f,  1.0f,0.05f,0.05f,  0,0,1,  1,1,
         0.03f, 0.85f, 0.0f,  1.0f,0.05f,0.05f,  0,0,1,  0,1,
         0.03f, 0.55f, 0.0f,  1.0f,0.05f,0.05f,  0,0,1,  0,0,
    };
    unsigned int VBOt;
    glGenVertexArrays(1, &VAOTela);
    glGenBuffers(1, &VBOt);
    glBindVertexArray(VAOTela);
    glBindBuffer(GL_ARRAY_BUFFER, VBOt);
    glBufferData(GL_ARRAY_BUFFER, sizeof(tela), tela, GL_STATIC_DRAW);
    bindAttribs11();
    glBindVertexArray(0);

}

//  Dibuja la bandera en la posición (px, pz) sobre el cubo
void dibujaBandera(float px, float pz,
                 unsigned int modelLoc, unsigned int colorLoc,
                 unsigned int useTexLoc, unsigned int isFlagLoc)
{
    // Posición base: esquina del cubo, encima de la cara superior (Y=0.5)
    glm::mat4 model(1.0f);
    model = glm::translate(model, glm::vec3(px - 0.28f, 0.5f, pz - 0.28f));
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniform1i(useTexLoc, 0);

    // Halo visual desactivado para evitar rayos nocturnos.
    // La iluminacion ahora la aporta la luz dinamica del shader.

    // Palo 
    glUniform1i(isFlagLoc, 0);
    glUniform3f(colorLoc, 0.65f, 0.65f, 0.65f);
    glBindVertexArray(VAOPalo);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    //  Tela roja
    glUniform1i(isFlagLoc, 1);
    glBindVertexArray(VAOTela);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    // Restaurar
    glUniform1i(isFlagLoc, 0);
    glBindVertexArray(0);
}


void dibujarOverlay(GLuint tex, float alphaVal)
{
    GLint prevDepth;
    glGetIntegerv(GL_DEPTH_TEST, &prevDepth);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glUseProgram(shaderProgram);

    glm::mat4 I(1.0f);
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"Mmodel"),     1,GL_FALSE,glm::value_ptr(I));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"view"),       1,GL_FALSE,glm::value_ptr(I));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"projection"), 1,GL_FALSE,glm::value_ptr(I));

    glUniform1i(glGetUniformLocation(shaderProgram,"useTexture"), 1);
    glUniform1i(glGetUniformLocation(shaderProgram,"isFlag"),     0);
    glUniform1f(glGetUniformLocation(shaderProgram,"dayTime"),    1.0f);
    glUniform1i(glGetUniformLocation(shaderProgram,"flagLightCount"), 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
    glUniform1i(glGetUniformLocation(shaderProgram,"tex"), 0);

    glBindVertexArray(VAOQuad);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    glUniform1i(glGetUniformLocation(shaderProgram,"useTexture"), 0);
    glDisable(GL_BLEND);
    if (prevDepth) glEnable(GL_DEPTH_TEST);
}

//  Cámara
void Camara()
{
    glm::mat4 projection = glm::perspective(glm::radians(45.0f),
                    (float)gScrWidth/(float)gScrHeight, 0.1f, 100.0f);

    glm::vec3 eye(
        distancia * sin(alpha) * cos(beta),
        distancia * sin(beta),
        distancia * cos(alpha) * cos(beta)
    );

    glm::mat4 view = glm::lookAt(eye, glm::vec3(0,0,0), glm::vec3(0,1,0));

    glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"view"), 1,GL_FALSE,glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"projection"), 1,GL_FALSE,glm::value_ptr(projection));
}

//  Iniciar partida

void iniciarPartida(int opcion)
{
    int configs[3][3] = {{6,6,6},{8,8,10},{10,10,20}};
    board = Board(configs[opcion][0], configs[opcion][1], configs[opcion][2]);
    selFila = 0; selCol = 0;
    appState = AppState::PLAYING;
}

void Display()
{
    // Color de fondo varía con el día/noche
    float sky = 0.02f + (0.15f - 0.02f) * dayTime;
    glClearColor(sky * 1.0f, sky * 1.0f, sky * 1.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(shaderProgram);
    Camara();

    unsigned int modelLoc = glGetUniformLocation(shaderProgram, "Mmodel");
    unsigned int colorLoc = glGetUniformLocation(shaderProgram, "Color");
    unsigned int useTexLoc = glGetUniformLocation(shaderProgram, "useTexture");
    unsigned int texLoc = glGetUniformLocation(shaderProgram, "tex");
    unsigned int isFlagLoc = glGetUniformLocation(shaderProgram, "isFlag");
    unsigned int dayLoc = glGetUniformLocation(shaderProgram, "dayTime");
    unsigned int lightCountLoc = glGetUniformLocation(shaderProgram, "flagLightCount");
    unsigned int lightPosLoc = glGetUniformLocation(shaderProgram, "flagLightPos[0]");
    unsigned int lightPowLoc = glGetUniformLocation(shaderProgram, "flagLightPower[0]");

    glUniform1f(dayLoc, dayTime);
    glUniform1i(isFlagLoc, 0);
    glUniform1i(useTexLoc, 0);


    //centrar el tablero y establecer espaciado entre casillas
    float spacing = 1.2f;
    float offsetX = (board.cols - 1) * spacing * -0.5f;
    float offsetZ = (board.rows - 1) * spacing * -0.5f;


//luces
    glm::vec3 lightPos[MAX_FLAG_LIGHTS];
    float lightPower[MAX_FLAG_LIGHTS];
    int lightCount = 0;

    //recorremos todo el tablero
    for (int lr = 0; lr < board.rows; lr++)
    {
        for (int lc = 0; lc < board.cols; lc++)
        {
            auto& lcell = board.get(lr, lc); //si la casilla tiene bandera y por tanto no esta revelada (ambos valores booleanos de casilla), tiene iluminacion (solo visible en modo nocturno)
            //lc y rc actuan como identificadores de qué casilla hablamos en el tablero
            if (lcell.bandera && !lcell.revelada && lightCount < MAX_FLAG_LIGHTS)
            {
                //ubicamos la luz en el cubo. El offset son las coordenadas del centro del tablero 
                float lpx = offsetX + lc * spacing;
                float lpz = offsetZ + lr * spacing;
                lightPos[lightCount] = glm::vec3(lpx - 0.08f, 1.20f, lpz - 0.28f);
                lightPower[lightCount] = 12.2f;
                lightCount++;
            }
        }
    }

    glUniform1i(lightCountLoc, lightCount);
    if (lightCount > 0)
    {
        glUniform3fv(lightPosLoc, lightCount, glm::value_ptr(lightPos[0]));
        glUniform1fv(lightPowLoc, lightCount, lightPower);
    }


    //recorremos el tablero completo de nuevo
    for (int r = 0; r < board.rows; r++)
    {
        for (int c = 0; c < board.cols; c++)
        {
            auto& cell = board.get(r, c);
            float px = offsetX + c * spacing;
            float pz = offsetZ + r * spacing;

            //  Mina revelada
            if (cell.mina && cell.revelada)
            {
                glm::mat4 model(1.0f);
                model = glm::translate(model, glm::vec3(px, 0.3f, pz));
                model = glm::scale(model, glm::vec3(0.4f));
                glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
                glUniform1i(useTexLoc, 0);
                glUniform1i(isFlagLoc, 0);
                glBindVertexArray(VAOEsfera);
                if (cell.explotada) glUniform3f(colorLoc, 1.0f, 0.0f, 0.0f);
                else glUniform3f(colorLoc, 0.1f, 0.1f, 0.1f);
                glDrawArrays(GL_TRIANGLES, 0, 1080);
                continue;
            }

            glBindVertexArray(VAOCubo);

            //  Cuerpo del cubo (caras laterales + inferior)
            {
                glm::mat4 model(1.0f);
                model = glm::translate(model, glm::vec3(px, 0, pz));
                glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
                glUniform1i(useTexLoc, 0);
                glUniform1i(isFlagLoc, 0);

                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                if (r == selFila && c == selCol) glUniform3f(colorLoc, 1.0f, 1.0f, 0.0f); //lo pintamos de amarillo
                else if (cell.revelada)  glUniform3f(colorLoc, 0.85f,0.85f,0.85f);
                else if ((r+c)%2==0) glUniform3f(colorLoc, 0.35f,0.72f,0.25f);
                else glUniform3f(colorLoc, 0.18f,0.42f,0.10f);

                glDrawArrays(GL_TRIANGLES, 0,  24);
                glDrawArrays(GL_TRIANGLES, 30,  6);

                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                glUniform3f(colorLoc, 0.0f, 0.0f, 0.0f);
                glDrawArrays(GL_TRIANGLES, 0,  24);
                glDrawArrays(GL_TRIANGLES, 30,  6);
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            }

            //  Cara superior
            {
                glm::mat4 model(1.0f);
                model = glm::translate(model, glm::vec3(px, 0, pz));
                glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
                glUniform1i(isFlagLoc, 0);

                if (cell.revelada && !cell.mina)
                {
                    int n = cell.numVecinas;
                    glUniform1i(useTexLoc, 1);
                    glActiveTexture(GL_TEXTURE0);
                    glBindTexture(GL_TEXTURE_2D, texNumeros[n]);
                    glUniform1i(texLoc, 0);
                    glDrawArrays(GL_TRIANGLES, 24, 6);
                    glUniform1i(useTexLoc, 0);
                }
                else
                {
                    glUniform1i(useTexLoc, 0);
                    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                    if (r == selFila && c == selCol) glUniform3f(colorLoc, 1.0f, 1.0f, 0.0f);
                    else if ((r+c)%2==0) glUniform3f(colorLoc, 0.35f,0.72f,0.25f);
                    else glUniform3f(colorLoc, 0.18f,0.42f,0.10f);
                    glDrawArrays(GL_TRIANGLES, 24, 6);

                    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                    glUniform3f(colorLoc, 0.0f, 0.0f, 0.0f);
                    glDrawArrays(GL_TRIANGLES, 24, 6);
                    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                }
            }

            //  Bandera 3D encima del cubo si está marcada 
            if (cell.bandera && !cell.revelada)
            {
                dibujaBandera(px, pz, modelLoc, colorLoc, useTexLoc, isFlagLoc);
                // Restaurar dayTime y isFlag tras dibujar la bandera
                glUniform1f(dayLoc,    dayTime);
                glUniform1i(isFlagLoc, 0);
                glUniform1i(useTexLoc, 0);
            }
        }
    }

    glBindVertexArray(0);

    // Overlay si ganó/perdió
    if (board.state == GameState::WIN)
    {
        dibujarOverlay(texWin);
        appState = AppState::OVER;
    }
    else if (board.state == GameState::LOSE)
    {
        dibujarOverlay(texLose);
        appState = AppState::OVER;
    }
}


void DisplayMenu()
{
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    dibujarOverlay(texMenu[menuOpcion]);
}


void DisplayOver()
{
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (board.state == GameState::WIN)
        dibujarOverlay(texWin);
    else
        dibujarOverlay(texLose);
}

//  main

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
                                          "Buscaminas 3D", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    int fbW, fbH;
    glfwGetFramebufferSize(window, &fbW, &fbH);
    framebuffer_size_callback(window, fbW, fbH);

    glEnable(GL_DEPTH_TEST);

    shaderProgram = setShaders("shader.vert", "shader.frag");

    esfera();
    Cubo();
    PlanoMenus();
    setupBandera();

    const char* rutasNumeros[] = {
        "imagenes/cero.png","imagenes/uno.png","imagenes/dos.png","imagenes/tres.png",
        "imagenes/cuatro.png","imagenes/cinco.png","imagenes/seis.png",
        "imagenes/siete.png","imagenes/ocho.png"
    };
    for (int i = 0; i <= 8; i++)
        texNumeros[i] = cargarTextura(rutasNumeros[i]);

    texMenu[0] = cargarTextura("imagenes/menu0.png");
    texMenu[1] = cargarTextura("imagenes/menu1.png");
    texMenu[2] = cargarTextura("imagenes/menu2.png");
    texWin  = cargarTextura("imagenes/win.png");
    texLose = cargarTextura("imagenes/lose.png");

    lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        switch (appState)
        {
            case AppState::MENU:    DisplayMenu(); break;
            case AppState::PLAYING: Display();     break;
            case AppState::OVER:    DisplayOver(); break;
        }

        tiempo();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}


void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Menú
    if (appState == AppState::MENU)
    {
        if (!keyPressed)
        {
            if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
            { menuOpcion = (menuOpcion + 2) % 3; keyPressed = true; }

            if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
            { menuOpcion = (menuOpcion + 1) % 3; keyPressed = true; }

            if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS)
            { iniciarPartida(menuOpcion); keyPressed = true; }
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_RELEASE &&
            glfwGetKey(window, GLFW_KEY_DOWN)  == GLFW_RELEASE &&
            glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_RELEASE)
            keyPressed = false;
        return;
    }

    // Game Over 
    if (appState == AppState::OVER)
    {
        if (!keyPressed && glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS)
        { appState = AppState::MENU; keyPressed = true; }
        if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_RELEASE)
            keyPressed = false;
        return;
    }

    // Jugando 
    if (!keyPressed)
    {
        if (glfwGetKey(window, GLFW_KEY_UP)    == GLFW_PRESS) { selFila--; keyPressed = true; }
        if (glfwGetKey(window, GLFW_KEY_DOWN)  == GLFW_PRESS) { selFila++; keyPressed = true; }
        if (glfwGetKey(window, GLFW_KEY_LEFT)  == GLFW_PRESS) { selCol--; keyPressed = true; }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) { selCol++; keyPressed = true; }

        if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS)
        { board.revelar(selFila, selCol); keyPressed = true; }

        if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
        { board.toggleBandera(selFila, selCol); keyPressed = true; }

        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
        { board.reset(); keyPressed = true; }

        if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS)
        { appState = AppState::MENU; keyPressed = true; }

        // N = alternar día/noche
        if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS)
        { dayTime = (dayTime > 0.5f) ? 0.0f : 1.0f; keyPressed = true; }
    }

    // Cámara (continua)
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) beta  += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) beta  -= 0.01f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) alpha += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) alpha -= 0.01f;

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) distancia = glm::max(5.0f,  distancia-0.1f);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) distancia = glm::min(40.0f, distancia+0.1f);

    // Release
    if (glfwGetKey(window, GLFW_KEY_UP)    == GLFW_RELEASE &&
        glfwGetKey(window, GLFW_KEY_DOWN)  == GLFW_RELEASE &&
        glfwGetKey(window, GLFW_KEY_LEFT)  == GLFW_RELEASE &&
        glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_RELEASE &&
        glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_RELEASE &&
        glfwGetKey(window, GLFW_KEY_F)     == GLFW_RELEASE &&
        glfwGetKey(window, GLFW_KEY_R)     == GLFW_RELEASE &&
        glfwGetKey(window, GLFW_KEY_M)     == GLFW_RELEASE &&
        glfwGetKey(window, GLFW_KEY_N)     == GLFW_RELEASE)
        keyPressed = false;

    // Clamp
    if (beta  >  limit) beta  =  limit;
    if (beta  < -limit) beta  = -limit;
    if (selFila < 0) selFila = 0;
    if (selFila >= board.rows)  selFila = board.rows - 1;
    if (selCol < 0) selCol = 0;
    if (selCol >= board.cols)  selCol = board.cols - 1;
}



//Como funciona el coso de desplazarse casilla por casilla:


/*

En Display(), cada cubo se dibuja en una posición calculada a partir de su fila y columna

r y c son las coordenadas lógicas (enteros) de la celda en el tablero.

px y pz son coordenadas del mundo que dependen de c y r.

Estas posiciones nunca cambian mientras dura la partida.


*/

//como es posible que no haya una dependencia tela-palo en el codigo con un temp stack si la posicion de la tela depende de la del palo:

/*
No se necesita un “temp stack” porque:

Ambos objetos están definidos en coordenadas locales relativas al mismo origen.

El palo ocupa de x=-0.03 a 0.03, y=0 a 0.85.

La tela ocupa de x=0.03 a 0.40, y=0.55 a 0.85.

Al aplicar la misma transformación (traslación a (px - 0.28f, 0.5f, pz - 0.28f)), ambos se mueven juntos manteniendo su posición relativa.

*/

//que hace dribujaOverlay: teniamos PlanosMenu que creaba el plano sobre el cual ibamos a dibujar. Esta otra funcion lo que hace es coger la textura y el VAo del plano y dibujar estas dos cosas
//segun la textura q escoja, será un menu u otro, asi de simple

