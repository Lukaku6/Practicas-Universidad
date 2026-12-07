# Computación Gráfica (2º · 2º cuatrimestre)

Prácticas de **OpenGL** (GLFW + GLAD + GLM) en C++.

| Carpeta | Contenido |
|---|---|
| `primera-sesion` | Primer programa: ventana, shaders de vértices/fragmentos y ejes de coordenadas |
| `sesion-2-modelado` | Modelado con VAO/VBO: cubo con colores, cubo de aristas y esfera |
| `sesion-3-transformaciones` | Transformaciones: objeto que gira y átomo con electrones en órbita |
| `proyecto-grua` | Proyecto final (en pareja): grúa articulada con cámara, iluminación y texturas |
| `proyecto-sistema-solar` | Proyecto final (en pareja): sistema solar con órbitas, cámaras, iluminación y texturas |
| `buscaminas-3d` | Buscaminas en 3D con iluminación, texturas y menús (en pareja, con memoria) |

`primera-sesion` se compiló en Visual Studio; el resto en Linux con su `Makefile` (`make && ./app`), que espera en `include/` las bibliotecas de la asignatura (glad, glm, `BibliotecasCurso/`) y en `src/` `glad.c` y `esfera.h`. Las bibliotecas no se incluyen; las texturas de los proyectos sí.
