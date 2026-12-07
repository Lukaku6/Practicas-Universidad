#define STB_IMAGE_IMPLEMENTATION
#include <BibliotecasCurso/stb_image.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <BibliotecasCurso/lecturaShader_0_9.h>
#include <stdio.h>
#include <math.h> 

#include <BibliotecasCurso/esfera.h>
#include <BibliotecasCurso/Satelite.h>

//Para las transformaciones
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

// settings
unsigned int SCR_WIDTH = 1000;
unsigned int SCR_HEIGHT = 1000;

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    // 1. Ajustamos el Viewport: le decimos a OpenGL qué parte de la ventana usar para dibujar.
    // Sin esto, el dibujo se quedaría en el tamaño original aunque agrandes la ventana.
    glViewport(0, 0, width, height);
  

    // 2. Actualizamos las variables globales para que el bucle de render sepa las nuevas medidas.

}

extern GLuint setShaders(const char* nVertx, const char* nFrag);
GLuint shaderProgram;

//Variables para la cámara
glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 2.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
float velocidad_camara = 0.01f;
float giro_horizontal = -90.0f;
float giro_vertical = 0.0f;
float rotSpeed = 0.5f;

unsigned int VAO;
unsigned int VAO_esfera;
unsigned int VAO_orbita, VBO_orbita;
unsigned int VAO_satelite, VBO_satelite;
bool modo_telescopio = false;
int planetaDestino = 0;

glm::mat4 matrizTierra, matrizLuna, matrizSatelite;
glm::mat4 matricesPlanetas[12]; 

//  Variables para controlar la iluminación
bool solEncendido = true;
bool teclaLAnterior = false;

bool Lactivo = false;

struct Astros {
    glm::vec3 color;
    float radio;
    float distancia;
    float velocidad_traslacion;
    float velocidad_rotacion;
    float angulo_trans;
    unsigned int VAO;
    unsigned int textura;
};

Astros sol = {glm::vec3(1.0f, 0.95f, 0.00f),0.18f,0.0f, 0.0f, 0.0f, 0.0f,0};
Astros mercurio = {glm::vec3(0.7f, 0.7f, 0.7f), 0.02f,0.3f, 0.70f,0.30f, 0.0f, 0};
Astros venus = {glm::vec3(0.9f, 0.8f, 0.5f),0.03f,0.60f,0.50f,0.20f, 0.0f, 0};
Astros tierra = {glm::vec3(0.2f, 0.4f, 1.0f), 0.035f,0.95f,0.40f, 0.25f, 0.0f,0};
Astros marte = {glm::vec3(0.8f, 0.3f, 0.1f), 0.025f,1.30f,0.30f,0.20f, 0.0f,0};
Astros jupiter = {glm::vec3(0.9f, 0.6f, 0.3f), 0.1f, 1.60f,0.15f, 0.40f, 0.0f,0};
Astros saturno = {glm::vec3(0.9f, 0.8f, 0.5f), 0.08f,2.0f,0.12f,0.30f, 0.0f,0};
Astros urano = {glm::vec3(0.5f, 0.8f, 0.9f), 0.06f,2.30f,0.10f, 0.25f, 0.0f,0};
Astros neptuno = {glm::vec3(0.2f, 0.4f, 0.9f),0.06f,2.65f,0.07f,0.20f, 0.0f,0};
Astros pluton = {glm::vec3(0.8f, 0.7f, 0.6f), 0.015f,3.0f,0.05f, 0.15f, 0.0f,0};
Astros luna = {glm::vec3(1.0f, 1.0f, 1.0f), 0.015f,0.18f,0.2f, 0.15f}; 
Astros satelite = {glm::vec3(0.5f, 0.5f, 0.5f), 0.0025f,0.125f,0.2f, 0.15f};
// Hago una struct nubes porque para ver la textura de nubes por encima de la de la tierra, necesito que tenga un VAO y una textura diferente a la de la tierra, así puedo dibujarla por encima de la tierra con transparencia, y para eso necesito que tenga sus propias propiedades, aunque sean iguales a las de la tierra en cuanto a color, radio, etc.
Astros nubes = {glm::vec3(0.2f, 0.4f, 1.0f), 0.035f,0.95f,0.40f, 0.25f, 0.0f,0};

Astros planetas[] = {sol, mercurio, venus, tierra, marte, jupiter, saturno, urano, neptuno, pluton, luna, satelite};

#define GL_PI 3.14f
#define RADIO 1.0f
void dibuja_esfera(Astros& planeta) {
    unsigned int VBO;
    glGenVertexArrays(1, &planeta.VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(planeta.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_esfera), vertices_esfera, GL_STATIC_DRAW);

    // Vertices (ahora en location 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(0);
    // Normales (ahora en location 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    // Coordenadas de textura 
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glDeleteBuffers(1, &VBO);
}

void dibuja_satelite(){
    glGenVertexArrays(1, &VAO_satelite);
    glGenBuffers(1, &VBO_satelite);
    glBindVertexArray(VAO_satelite);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_satelite);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_satelite), vertices_satelite, GL_STATIC_DRAW);

    // Vertices
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Normales
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // Textura
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glDeleteBuffers(1, &VBO_satelite);
}

void iniciar_orbita() {
    glGenVertexArrays(1, &VAO_orbita);
    glGenBuffers(1, &VBO_orbita);
    glm::vec3 vertices_orbita[500];
    for (int i = 0; i < 500; i++) {
        float angle = 2.0f * GL_PI * float(i) / float(500);
        vertices_orbita[i] = glm::vec3(cos(angle) * RADIO, 0.0f, sin(angle) * RADIO);
    }
    glBindVertexArray(VAO_orbita);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_orbita);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_orbita), vertices_orbita, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void openGlInit() {
    glClearDepth(1.0f);
    glClearColor(.0f, .0f, .0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    //Estos dos del final es para transparencia, ya que para poner una segunda textura de nubes en la tierra, necesito que el fondo de esa textura sea transparente, y para eso tengo que activar el blending y decirle como mezclar los colores de la textura con el fondo
    glEnable(GL_BLEND);   
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 
}

float fAngulo = 0;
float velocidadFactor = 1.0f;
double lastTime = 0;
void Display();
void setuptelescopio(glm::mat4 matrizOrigen, glm::mat4 matrizDestino);

void Idle(GLFWwindow* window) {
    double currentTime = glfwGetTime();
    double deltaTime = currentTime - lastTime;
    lastTime = currentTime;
    fAngulo += (float)(deltaTime * 2.0f * velocidadFactor);
    if (fAngulo > 360.0f) fAngulo -= 360.0f;
    Display();
}

void configurarplanetasnormales(Astros planeta, int indicePlaneta){
    glm::mat4 Mmodel = glm::mat4(1.0f);
    unsigned int transformLoc = glGetUniformLocation(shaderProgram, "transform");
    GLint colorLoc = glGetUniformLocation(shaderProgram, "uColor");
    
    Mmodel = glm::rotate(Mmodel, (float)fAngulo * planeta.velocidad_traslacion, glm::vec3(0.0f, 1.0f, 0.0f));
    Mmodel = glm::translate(Mmodel, glm::vec3(planeta.distancia, 0.0f, 0.0f));
    Mmodel = glm::rotate(Mmodel, (float)fAngulo * planeta.velocidad_rotacion, glm::vec3(0.0f, 1.0f, 0.0f));
    matricesPlanetas[indicePlaneta] = Mmodel;
    Mmodel = glm::scale(Mmodel, glm::vec3(planeta.radio, planeta.radio, planeta.radio));

    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
    glUniform3f(colorLoc, planeta.color.x, planeta.color.y, planeta.color.z);
    
    // Activar iluminación para los planetas
    glUniform1i(glGetUniformLocation(shaderProgram, "uUseLighting"), 1);
    glUniform1i(glGetUniformLocation(shaderProgram, "uIsSun"), 0);
	// Esto es para las texturas, le digo que la textura que voy a usar es la que tengo en el planeta.textura, y que se mapee con el shader	
	glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, planeta.textura);
    glUniform1i(glGetUniformLocation(shaderProgram, "uTextura"), 0);
    glUniform1i(glGetUniformLocation(shaderProgram, "uUsaTextura"), 1);
	// Aquí acaba lo de las texturas
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glBindVertexArray(planeta.VAO);
    glDrawArrays(GL_TRIANGLES, 0, 1080);
}

void dibuja_orbita(Astros planeta){
    glm::mat4 Mmodel = glm::mat4(1.0f);
    Mmodel = glm::scale(Mmodel, glm::vec3(planeta.distancia, 1.0f, planeta.distancia));	

    unsigned int transformLoc = glGetUniformLocation(shaderProgram, "transform");
    GLint colorLoc = glGetUniformLocation(shaderProgram, "uColor");

    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
    glUniform3f(colorLoc, 0.5f, 0.5f, 0.5f);

    // Desactivar iluminación para las órbitas
    glUniform1i(glGetUniformLocation(shaderProgram, "uUseLighting"), 0);
    glUniform1i(glGetUniformLocation(shaderProgram, "uIsSun"), 0);
    glUniform1i(glGetUniformLocation(shaderProgram, "uUsaTextura"), 0); // Con esto se asegura que no se use textura para las órbitas, así se mantienen en blanco 

    glBindVertexArray(VAO_orbita);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glDrawArrays(GL_LINE_LOOP, 0, 500);
    glBindVertexArray(0);
}
unsigned int cargarTextura(const char* ruta) {
    unsigned int texID;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int w, h, nCanales;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* datos = stbi_load(ruta, &w, &h, &nCanales, 0);
    if (datos) {
        GLenum formato = (nCanales == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, formato, w, h, 0, formato, GL_UNSIGNED_BYTE, datos);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Error al cargar textura: " << ruta << std::endl;
    }
    stbi_image_free(datos);
    return texID;
}


void Display() {
    glClearColor(.0f, .0f, .0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    int width, height;
    glfwGetFramebufferSize(glfwGetCurrentContext(), &width, &height);
    float aspect = (float)width / (float)height;

    // Enviar uniforms de iluminación globales al shader una vez por frame
    glUniform3f(glGetUniformLocation(shaderProgram, "uLightPos"), 0.0f, 0.0f, 0.0f); // El Sol está en el origen
    glUniform1i(glGetUniformLocation(shaderProgram, "uSunOn"), solEncendido);

    if (modo_telescopio) {
        setuptelescopio(matrizTierra, matricesPlanetas[planetaDestino]);
    } else {
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        glm::mat4 projection = glm::perspective(glm::radians(45.0f),aspect, 0.1f, 100.0f);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
    }

    glm::mat4 Mmodel;
    unsigned int transformLoc = glGetUniformLocation(shaderProgram, "transform");
    GLint colorLoc = glGetUniformLocation(shaderProgram, "uColor");

    //Sol
    dibuja_esfera(sol);
    Mmodel = glm::mat4(1.0);
    Mmodel = glm::rotate(Mmodel, (float)fAngulo * sol.velocidad_traslacion, glm::vec3(0.0f, 1.0f, 0.0f));
    matricesPlanetas[0] = Mmodel;
    Mmodel = glm::scale(Mmodel, glm::vec3(sol.radio, sol.radio, sol.radio));
    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
    glUniform3f(colorLoc, sol.color.x, sol.color.y, sol.color.z);
    
    // Aquí configuramos para que el sol emita luz pero no reciba iluminación de otros objetos
    glUniform1i(glGetUniformLocation(shaderProgram, "uUseLighting"), 1); // Usamos el sistema de flags
    //glUniform1i(glGetUniformLocation(shaderProgram, "uIsSun"), 1);       // pero le decimos que es el sol

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, sol.textura);
    glUniform1i(glGetUniformLocation(shaderProgram, "uTextura"), 0);
    if (Lactivo) {
        glUniform1i(glGetUniformLocation(shaderProgram, "uIsSun"), 0);
    } else {
        glUniform1i(glGetUniformLocation(shaderProgram, "uIsSun"), 1);
    }

    glBindVertexArray(sol.VAO);
    glDrawArrays(GL_TRIANGLES, 0, 1080);

    //Tierra (lo tengo aquí porque tiene más chicha que los demás planetas, con la textura de nubes y todo eso)
    Mmodel = glm::mat4(1.0f);
    //unsigned int transformLoc = glGetUniformLocation(shaderProgram, "transform");
    //colorLoc = glGetUniformLocation(shaderProgram, "uColor");
    
    Mmodel = glm::rotate(Mmodel, (float)fAngulo * tierra.velocidad_traslacion, glm::vec3(0.0f, 1.0f, 0.0f));
    Mmodel = glm::translate(Mmodel, glm::vec3(tierra.distancia, 0.0f, 0.0f));
    Mmodel = glm::rotate(Mmodel, (float)fAngulo * tierra.velocidad_rotacion, glm::vec3(0.0f, 1.0f, 0.0f));
    matrizTierra = Mmodel;
    matricesPlanetas[3] = matrizTierra;
    Mmodel = glm::scale(Mmodel, glm::vec3(tierra.radio, tierra.radio, tierra.radio));

    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
    glUniform3f(colorLoc, tierra.color.x, tierra.color.y, tierra.color.z);
    
    // Activar iluminación para los planetas
    glUniform1i(glGetUniformLocation(shaderProgram, "uUseLighting"), 1);
    glUniform1i(glGetUniformLocation(shaderProgram, "uIsSun"), 0);
	// Esto es para las texturas, le digo que la textura que voy a usar es la que tengo en el planeta.textura, y que se mapee con el shader	
	glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tierra.textura);
    glUniform1i(glGetUniformLocation(shaderProgram, "uTextura"), 0);
    // Esto es para las texturas de nubes
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, nubes.textura); 
    glUniform1i(glGetUniformLocation(shaderProgram, "uTexturaNubes"), 1);

    // Activamos el flag especial para que el shader sepa que esta es la Tierra
    glUniform1i(glGetUniformLocation(shaderProgram, "uEsTierra"), 1);
    glUniform1i(glGetUniformLocation(shaderProgram, "uUsaTextura"), 1);
	// Aquí acaba lo de las texturas
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glBindVertexArray(tierra.VAO);
    glDrawArrays(GL_TRIANGLES, 0, 1080);
    //Desactivamos el flag de la Tierra para que el shader sepa que los siguientes objetos no son la Tierra y no les aplique la textura de nubes ni el efecto de transparencia
    glUniform1i(glGetUniformLocation(shaderProgram, "uEsTierra"), 0);

    // Planetas y sus órbitas
    configurarplanetasnormales(mercurio, 1);
    configurarplanetasnormales(venus, 2);
    configurarplanetasnormales(marte, 4);
    configurarplanetasnormales(jupiter, 5);
    configurarplanetasnormales(saturno, 6);
    configurarplanetasnormales(urano, 7);
    configurarplanetasnormales(neptuno, 8);
    configurarplanetasnormales(pluton, 9);
    if (Lactivo){

    }
    else {
    dibuja_orbita(mercurio);
    dibuja_orbita(venus);
    dibuja_orbita(tierra);
    dibuja_orbita(marte);
    dibuja_orbita(jupiter);
    dibuja_orbita(saturno);
    dibuja_orbita(urano);
    dibuja_orbita(neptuno);
    dibuja_orbita(pluton); 
}
    //Luna
    Mmodel = glm::mat4(1.0f);
    Mmodel = glm::rotate(Mmodel, (float)fAngulo * tierra.velocidad_traslacion, glm::vec3(0.0f, 1.0f, 0.0f));
    Mmodel = glm::translate(Mmodel, glm::vec3(tierra.distancia, 0.0f, 0.0f));
    Mmodel = glm::rotate(Mmodel, (float)fAngulo * luna.velocidad_traslacion, glm::vec3(0.0f, 1.0f, 0.0f));
    Mmodel = glm::translate(Mmodel, glm::vec3(luna.distancia, 0.0f, 0.0f));
    Mmodel = glm::rotate(Mmodel, (float)fAngulo * luna.velocidad_rotacion, glm::vec3(0.0f, 1.0f, 0.0f));
    matrizLuna = Mmodel;
    matricesPlanetas[10] = matrizLuna;
    Mmodel = glm::scale(Mmodel, glm::vec3(luna.radio, luna.radio, luna.radio));

    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
    glUniform3f(colorLoc, luna.color.x, luna.color.y, luna.color.z);
    
    // Iluminar la luna
    glUniform1i(glGetUniformLocation(shaderProgram, "uUseLighting"), 1);
    glUniform1i(glGetUniformLocation(shaderProgram, "uIsSun"), 0);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, luna.textura);
    glUniform1i(glGetUniformLocation(shaderProgram, "uTextura"), 0);
    glUniform1i(glGetUniformLocation(shaderProgram, "uUsaTextura"), 1);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glBindVertexArray(luna.VAO);
    glDrawArrays(GL_TRIANGLES, 0, 1080);

    // Satélite
    Mmodel = glm::mat4(1.0f);
    Mmodel = glm::rotate(Mmodel, (float)fAngulo * tierra.velocidad_traslacion, glm::vec3(0.0f, 1.0f, 0.0f));
    Mmodel = glm::translate(Mmodel, glm::vec3(tierra.distancia, 0.0f, 0.0f));
    Mmodel = glm::rotate(Mmodel, (float)fAngulo * satelite.velocidad_traslacion, glm::vec3(0.0f, 1.0f, 0.0f));
    Mmodel = glm::translate(Mmodel, glm::vec3(satelite.distancia, 0.0f, satelite.distancia));
    Mmodel = glm::rotate(Mmodel, (float)fAngulo * satelite.velocidad_rotacion, glm::vec3(0.0f, 1.0f, 0.0f));
    matrizSatelite = Mmodel;
    matricesPlanetas[11] = matrizSatelite;
    Mmodel = glm::scale(Mmodel, glm::vec3(satelite.radio, satelite.radio, satelite.radio));

    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(Mmodel));
    glUniform3f(colorLoc, satelite.color.x, satelite.color.y, satelite.color.z);

    //Iluminar el satélite
    glUniform1i(glGetUniformLocation(shaderProgram, "uUseLighting"), 1);
    glUniform1i(glGetUniformLocation(shaderProgram, "uIsSun"), 0);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glBindVertexArray(VAO_satelite);
    glDrawArrays(GL_TRIANGLES, 0, 100134);


    glBindVertexArray(0);
}

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Sistema Solar Iluminado", NULL, NULL);
    if (window == NULL) {
        std::cout << "Fallo Crear Ventana" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    openGlInit();

    shaderProgram = setShaders("shaders/sistema2.vert", "shaders/sistema2.frag");
    tierra.textura = cargarTextura("texturas/tierra.jpg");
	mercurio.textura = cargarTextura("texturas/mercurio.jpg");
	venus.textura = cargarTextura("texturas/venus.jpg");
	marte.textura = cargarTextura("texturas/marte.jpg");
	jupiter.textura = cargarTextura("texturas/jupiter.jpg");
	saturno.textura = cargarTextura("texturas/saturno.jpg");
	urano.textura = cargarTextura("texturas/urano.jpg");
	neptuno.textura = cargarTextura("texturas/neptuno.jpg");
    sol.textura = cargarTextura("texturas/sol.jpg");
    nubes.textura = cargarTextura("texturas/nubes.png");
    luna.textura = cargarTextura("texturas/luna.jpg");
    pluton.textura = cargarTextura("texturas/pluton.jpg");

    dibuja_esfera(mercurio);
    dibuja_esfera(venus);
    dibuja_esfera(tierra);
    dibuja_esfera(marte);
    dibuja_esfera(jupiter);
    dibuja_esfera(saturno);
    dibuja_esfera(urano);
    dibuja_esfera(neptuno);
    dibuja_esfera(pluton);
    dibuja_esfera(luna);

    iniciar_orbita();
    dibuja_satelite();

    glUseProgram(shaderProgram);
    
    while (!glfwWindowShouldClose(window)) {
        processInput(window);
        Idle(window);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteVertexArrays(1, &VAO_esfera);
    glDeleteVertexArrays(1, &VAO_satelite);
    glDeleteVertexArrays(1, &VAO_orbita);
    glDeleteVertexArrays(1, &sol.VAO);
    glDeleteVertexArrays(1, &mercurio.VAO);
    glDeleteVertexArrays(1, &venus.VAO);
    glDeleteVertexArrays(1, &tierra.VAO);
    glDeleteVertexArrays(1, &marte.VAO);
    glDeleteVertexArrays(1, &jupiter.VAO);
    glDeleteVertexArrays(1, &saturno.VAO);
    glDeleteVertexArrays(1, &urano.VAO);
    glDeleteVertexArrays(1, &neptuno.VAO);
    glDeleteVertexArrays(1, &pluton.VAO);
    glDeleteVertexArrays(1, &luna.VAO);

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
        velocidadFactor = 5.0f;
    else
        velocidadFactor = 1.0f; 
    
    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS)
        velocidadFactor = 0.0f;

    // Control para encender y apagar el sol con la tecla L
    // Se usa un detector de flanco para que la variable no cambie en cada frame.
    bool teclaLActual = (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS);
    if (teclaLActual && !teclaLAnterior) {
        solEncendido = !solEncendido;
        Lactivo = !Lactivo; // Actualizamos el estado de Lactivo
    }
    teclaLAnterior = teclaLActual;
    
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += velocidad_camara * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= velocidad_camara * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * velocidad_camara;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * velocidad_camara;

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) giro_horizontal -= rotSpeed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) giro_horizontal += rotSpeed;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) giro_vertical += rotSpeed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) giro_vertical -= rotSpeed;

    glm::vec3 front;
    front.x = cos(glm::radians(giro_horizontal)) * cos(glm::radians(giro_vertical));
    front.y = sin(glm::radians(giro_vertical));
    front.z = sin(glm::radians(giro_horizontal)) * cos(glm::radians(giro_vertical));
    cameraFront = glm::normalize(front);

    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) { modo_telescopio = true;  planetaDestino = 1; }
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) { modo_telescopio = true;  planetaDestino = 2; }
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) { modo_telescopio = true;  planetaDestino = 4; }
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) { modo_telescopio = true;  planetaDestino = 5; }
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS) { modo_telescopio = true;  planetaDestino = 6; }
    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS) { modo_telescopio = true;  planetaDestino = 7; }
    if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS) { modo_telescopio = true;  planetaDestino = 8; }
    if (glfwGetKey(window, GLFW_KEY_8) == GLFW_PRESS) { modo_telescopio = true;  planetaDestino = 9; }
    if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS) { modo_telescopio = false; }
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) { modo_telescopio = true;  planetaDestino = 10; }
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) { modo_telescopio = true;  planetaDestino = 11; }
}

void setuptelescopio(glm::mat4 matrizOrigen, glm::mat4 matrizDestino) {
    // La columna 3 de una matriz model ES la posición en el mundo
    glm::vec3 pOr = glm::vec3(matrizOrigen[3]);
    glm::vec3 pDe = glm::vec3(matrizDestino[3]);

    int width, height;
    glfwGetFramebufferSize(glfwGetCurrentContext(), &width, &height);
    float aspect = (float)width / (float)height;

    glm::mat4 view = glm::lookAt(pOr, pDe, glm::vec3(0, 1, 0));
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);

    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
}
