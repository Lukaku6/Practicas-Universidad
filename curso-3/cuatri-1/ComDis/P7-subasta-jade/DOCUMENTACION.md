# Subasta inglesa de libros con JADE: documentación

Práctica 7. Un agente **vendedor** subasta libros y varios agentes **compradores** pujan por ellos.
Se sigue el protocolo **FIPA English Auction**, y el contenido de los mensajes va en la ontología
`SubastasOntology` codificada en **SL**.

Hay dos versiones del código:

| Carpeta | Qué contiene |
|---|---|
| `src/` | **Versión con interfaz gráfica** (Java Swing). Es la versión principal. |
| `version_sin_gui/src/` | Copia de la versión anterior, **sin interfaz**: todo sale por consola. |
| `pruebas/` | Ficheros de prueba (también copiados en `version_sin_gui/pruebas/`). |
| `lib/jade.jar` | JADE 4.6.0. |

La lógica de la subasta es **la misma** en las dos versiones. La versión con GUI solo añade las
ventanas y algunas acciones que se hacen desde ellas.

---

## 1. Requisitos

- JDK 11 o superior (probado con OpenJDK 21).
- No hace falta instalar nada más: JADE ya viene en `lib/jade.jar`.
- Todos los comandos se lanzan **desde la carpeta del proyecto** (`P7_Codis`).
- En Windows, el separador del classpath es `;` en vez de `:`
  (por ejemplo, `-cp "out/terminal;lib/jade.jar"`).

---

## 2. Compilar

**Versión con GUI** (`src/`):

```bash
javac -encoding UTF-8 -cp lib/jade.jar -d out/terminal $(find src -name "*.java")
```

**Versión sin GUI** (`version_sin_gui/src/`):

```bash
javac -encoding UTF-8 -cp lib/jade.jar -d out/terminal_sin_gui $(find version_sin_gui/src -name "*.java")
```

---

## 3. Ejecutar

### 3.1 Versión con GUI

Se abre una ventana por cada agente:

```bash
java -cp out/terminal:lib/jade.jar jade.Boot -agents "vendedor:Agentes.Vendedor(pruebas/libros.txt);ana:Agentes.Comprador(pruebas/ana.txt);luis:Agentes.Comprador(pruebas/luis.txt)"
```

- Si se añade `-gui` (antes de `-agents`), se abre además la consola de JADE (RMA).
- Para ver los mensajes con el Sniffer, se añade el agente
  `;sniffer:jade.tools.sniffer.Sniffer` al final de la lista de agentes.
- Los argumentos de cada agente van entre paréntesis y separados por comas. Si se añade
  **`nogui`**, ese agente funciona sin ventana, solo por consola. Ejemplo:
  `ana:Agentes.Comprador(pruebas/ana.txt,nogui)`.
- Si no hay pantalla disponible (entorno *headless*), los agentes arrancan sin ventana
  automáticamente.
- El fichero es opcional en los dos agentes:
  - Un vendedor sin fichero empieza con la cola vacía y las subastas se añaden desde su ventana.
  - Un comprador sin fichero empieza con la lista de deseos vacía.

### 3.2 Versión sin GUI

Mismos argumentos, pero con el classpath de la versión sin GUI. Con `timeout`, la ejecución
termina sola:

```bash
timeout 150 java -cp out/terminal_sin_gui:lib/jade.jar jade.Boot -agents "vendedor:Agentes.Vendedor(pruebas/libros.txt);ana:Agentes.Comprador(pruebas/ana.txt);luis:Agentes.Comprador(pruebas/luis.txt)"
```

### 3.3 Añadir un comprador con la plataforma ya en marcha (entrada dinámica)

Con la plataforma anterior funcionando, en **otra terminal** se arranca un contenedor que se une
a ella:

```bash
java -cp out/terminal:lib/jade.jar jade.Boot -container -host localhost -agents "eva:Agentes.Comprador(pruebas/e/eva.txt)"
```

eva ve las subastas abiertas y se inscribe en las que le interesan, **aunque ya hayan empezado**.

### 3.4 Pruebas preparadas (`pruebas/`)

| Carpeta | Fichero del vendedor | Máximos de los compradores | Resultado esperado |
|---|---|---|---|
| `a/` | `La Celestina;30;5` | ana 45, luis 40 | Rondas 30, 35 y 40 con los dos. En 45 solo puja ana → **gana ana a 45**. |
| `b/` | `La Celestina;30;5` | ana 40, luis 40 | En 45 no puja nadie → **gana el primero que pujó en la ronda de 40, a 40**. |
| `c/` | `La Celestina;30;5` | ana 20, luis 20 | Nadie puja en la ronda 1 → **no se vende**. |
| `d/` | La Celestina 30/5 y El Quijote 50/10 | ana 45/60, luis 40/70 | Las dos subastas se solapan sin mezclarse: ana gana La Celestina a 45 y luis gana El Quijote a 70. |
| `e/` | `La Celestina;30;5` | ana 45, luis 40, **eva 60** (entra a los ~22 s) | eva se une en la ronda 2, entra en el CFP de la ronda 3 y **gana a 50**. |

Ejemplo de la prueba `b`:

```bash
timeout 150 java -cp out/terminal:lib/jade.jar jade.Boot -agents "vendedor:Agentes.Vendedor(pruebas/b/libros.txt);ana:Agentes.Comprador(pruebas/b/ana.txt);luis:Agentes.Comprador(pruebas/b/luis.txt)"
```

Para la prueba `e` se lanzan `vendedor`, `ana` y `luis` con los ficheros de `pruebas/e/`. Unos
20 s después se lanza `eva` en otra terminal, con el comando del apartado 3.3.

Para varias pruebas a la vez hay que usar puertos distintos y desactivar el MTP HTTP, por ejemplo
`jade.Boot -nomtp -port 1201 -agents "..."`.

### 3.5 Desde IntelliJ

La configuración de ejecución `JADE` lanza `jade.Boot` con `libros_vendedor.txt` y
`deseos_ana.txt`.

`libros_vendedor.txt` tiene que seguir el formato `titulo;precioInicial;incremento`, por ejemplo
`La Celestina;30;5`. Una línea con solo el título se ignora, y aparece un aviso en el registro.

---

## 4. Formato de los ficheros

**Vendedor**: una línea por subasta.

```
titulo;precioInicial;incremento
La Celestina;30;5
El Quijote;50;10
```

**Comprador** (lista de deseos): una línea por libro.

```
titulo;precioMaximo
La Celestina;45
```

- Los títulos se comparan sin distinguir mayúsculas de minúsculas.
- Todos los precios son enteros.

---

## 5. Uso de las ventanas

### Ventana del vendedor

- **Nueva subasta**: título, precio inicial e incremento → *Añadir a la cola*. La subasta se
  lanza respetando el ritmo de una cada 12 s. Si hace más de 12 s que no se lanza ninguna, se lanza
  al momento.
- **Subastas lanzadas**: una fila por subasta, con estos datos:
  - estado (inscripción, ronda N, esperando confirmación, cerrada con su resultado);
  - ronda y precio actual;
  - inscritos;
  - líder de la ronda o ganador.
- **En cola**: subastas pendientes de lanzar.
- **Registro**: todo lo que pasa, con la hora.
- Al cerrar la ventana se pide confirmación y el agente termina, y se da de baja del DF.

### Ventana del comprador

- **Sala**: indica si el comprador está DENTRO o FUERA, con los botones *Entrar en la sala* y
  *Salir de la sala*. Si aún participa en alguna subasta (INSCRITO o PUJANDO), no le deja salir y
  muestra un aviso.
- **Lista de deseos**: se pueden añadir libros, cambiar el máximo o quitarlos, también en mitad de
  una subasta.
  - Al añadir un libro del que ya hay una subasta abierta, el comprador **se inscribe al momento**
    (entrada dinámica).
  - El máximo se consulta en cada ronda. Si se baja o se quita el libro, el comprador deja de
    pujar en la siguiente ronda.
- **Subastas**: todas las subastas abiertas en la sala, más aquellas en las que ha participado,
  con estos datos:
  - estado propio (No inscrito, INSCRITO, PUJANDO, RETIRADO, GANADOR, GANADA, PERDIDA,
    NO VENDIDA, RECHAZADO);
  - precio de la ronda;
  - detalle (líder o no líder, etc.).
- **Participar en la seleccionada…**: pide el precio máximo y se inscribe en esa subasta, aunque
  ya haya empezado.
- **Registro**: todo lo que pasa, con la hora.

---

## 6. Normas del sistema de subasta inglesa

### 6.1 Organización

1. **Sala de subastas.** Cada comprador se anuncia en el DF con un servicio de tipo
   `sala-subastas` y se suscribe al DF para recibir avisos de los anuncios de tipo `subasta`.
2. **Anuncio de las subastas.**
   - El vendedor se registra en el DF al arrancar, con un anuncio vacío.
   - Cada subasta activa aparece en ese anuncio como un servicio de tipo `subasta`, con el título
     como nombre y la propiedad `idSubasta`.
   - Al cerrar una subasta, se quita del anuncio.
   - Al terminar el vendedor, se da de baja del DF.
3. **Lanzamiento.** Las subastas esperan en una cola. La primera se lanza al arrancar y después
   se lanza **una cada 12 s** hasta vaciar la cola. Desde la ventana se pueden añadir subastas en
   cualquier momento.
4. **Identificación.** Cada subasta recibe un id `subasta-N`. Ese id es el `conversationId` de
   **todos** sus mensajes, incluida la inscripción.

### 6.2 Inscripción y entrada dinámica

5. **Periodo de inscripción.** Tras lanzar una subasta, el vendedor espera **10 s** antes de
   anunciar el inicio y enviar el primer CFP. Si en ese tiempo no se inscribe nadie, la subasta se
   cierra sin vender.
6. **Inscripción automática.** Un comprador se inscribe en una subasta solo si cumple las tres
   condiciones:
   - está en la sala;
   - el libro está en su lista de deseos;
   - todavía no participa en esa subasta.
7. **Entrada dinámica.** Un comprador puede inscribirse **en cualquier momento antes de que se
   publique el resultado**, aunque la subasta ya haya empezado:
   - El vendedor responde AGREE y, si la subasta ya empezó, le envía solo a él el INFORM de inicio.
   - El nuevo comprador **entra en el siguiente CFP**.
   - Esto vale tanto para un comprador recién arrancado como para uno que añade el libro a sus
     deseos, pulsa *Participar* o vuelve a entrar en la sala.
8. **Después del resultado**, las inscripciones se rechazan con REFUSE.

### 6.3 Rondas y pujas

9. **Incremento fijo.** Cada subasta tiene su precio inicial y su incremento. El precio de la
   ronda N es `precioInicial + (N-1)·incremento`.
10. **Precio máximo privado.** El máximo de cada comprador **nunca viaja en un mensaje**. Las pujas
    solo llevan el precio de la ronda.
11. **Rondas de 10 s.**
    - El vendedor envía un CFP con `Puja(idSubasta, precio)` y `replyWith = idSubasta-ronda-N`.
    - Durante 10 s recoge los PROPOSE de esa ronda **en orden de llegada**.
    - Se ignoran las pujas de otra ronda (otro `inReplyTo`), las duplicadas y las que traen un
      precio distinto.
12. **Decisión del comprador.**
    - Si el precio es menor o igual que su máximo, responde PROPOSE con la misma puja.
    - Si no, no responde y pasa a **RETIRADO**: ya no puja, pero sigue esperando el resultado (y
      podría ganar, ver la norma 15).
13. **Líder de la ronda.** Pasados los 10 s, el vendedor envía:
    - ACCEPT_PROPOSAL al **primero que pujó**;
    - REJECT_PROPOSAL al resto, que **siguen en la subasta**.
14. **Quién recibe el siguiente CFP.** Solo los que pujaron en la ronda anterior, más los inscritos
    nuevos desde entonces.

### 6.4 Condición de fin (se comprueba al acabar cada ronda)

15. Según el número de pujas recibidas en la ronda:
    - **2 o más pujas**: se recuerdan el primero que pujó y el precio de la ronda, el precio sube
      el incremento y empieza otra ronda.
    - **1 puja**: **gana ese comprador al precio de esta ronda**. El vendedor para ahí y no sigue
      subiendo con un solo pujador.
    - **0 pujas en la ronda 1**: **no se vende**.
    - **0 pujas en otra ronda**: **gana el primero que pujó en la ronda anterior, al precio de la
      ronda anterior**.

### 6.5 Resultado y compra

16. **Resultado.** Se envía un INFORM `ResultadoSubasta` a **todos** los inscritos, también a los
    retirados.
17. **Compra.**
    - Si hay ganador, el vendedor le envía un REQUEST `Comprar` y espera como máximo **30 s**.
    - El comprador **siempre acepta**: responde INFORM `CompraConfirmada` y quita el libro de su
      lista de deseos (así no compra el mismo libro dos veces).
    - Si el ganador responde REFUSE o se agota el plazo, la subasta se da por **no vendida**.
18. **Cierre.** La subasta se quita de las estructuras del vendedor y de su anuncio en el DF.

### 6.6 Varias subastas a la vez

19. **Subastas en paralelo.** Puede haber varias subastas activas al mismo tiempo, y un comprador
    puede participar en **varias a la vez**:
    - Cada subasta tiene su propio gestor en el vendedor y su propia participación en cada
      comprador.
    - Cada comportamiento solo recoge los mensajes de su subasta, filtrando por `conversationId`
      (y, en el vendedor, también por protocolo).
    - Ningún comportamiento bloquea al agente: las esperas se hacen con `block(ms)` y no se usa
      `Thread.sleep` ni `blockingReceive`.

### 6.7 Normas de la sala para el comprador

20. Para la sala, cuenta como «participación activa» estar **INSCRITO** o **PUJANDO**:
    - `salirSala()` solo sale si no hay participaciones activas. Si las hay, avisa y se queda.
    - `darseDeBaja()` solo borra el anuncio del DF.
    - `takeDown()` se da de baja sin comprobar nada si el comprador sigue en la sala.
    - Fuera de la sala, el comprador sigue viendo las subastas, pero no se inscribe en ninguna
      nueva. Al volver a entrar, se inscribe en las abiertas que le interesen.

---

## 7. Mensajes (tabla del protocolo)

| # | Mensaje | De → a | Performativa | Protocolo | Contenido |
|---|---|---|---|---|---|
| 1 | Inscripción | Comprador → vendedor | REQUEST | FIPA_REQUEST | `Action(vendedor, Inscribirse)` |
| 2 | Respuesta a la inscripción | Vendedor → comprador | AGREE / REFUSE | FIPA_REQUEST | la misma Action |
| 3 | Inicio | Vendedor → inscritos | INFORM | FIPA_ENGLISH_AUCTION | `InicioSubasta` |
| 4 | Precio de la ronda | Vendedor → participantes | CFP | FIPA_ENGLISH_AUCTION | `Puja(idSubasta, precio)` |
| 5 | No entendido | Comprador → vendedor | NOT_UNDERSTOOD | (createReply) | – |
| 6 | Puja | Comprador → vendedor | PROPOSE | (createReply) | `Puja(idSubasta, precio)` |
| 7 | Líder / no líder | Vendedor → cada pujador | ACCEPT_PROPOSAL / REJECT_PROPOSAL | (createReply) | `Puja(idSubasta, precio)` |
| 8 | Resultado | Vendedor → inscritos | INFORM | FIPA_ENGLISH_AUCTION | `ResultadoSubasta` |
| 9 | Petición de compra | Vendedor → ganador | REQUEST | FIPA_ENGLISH_AUCTION | `Action(ganador, Comprar)` |
| 10 | Confirmación | Ganador → vendedor | INFORM (o REFUSE) | (createReply) | `CompraConfirmada` |

Detalles de cómo se reparten los mensajes:

- Las respuestas creadas con `createReply()` heredan el `conversationId`, el protocolo
  (FIPA_ENGLISH_AUCTION) y el `inReplyTo`. Por eso las recibe el gestor de esa subasta y no el
  comportamiento de inscripciones.
- El comportamiento de inscripciones del vendedor solo recoge REQUEST con el protocolo
  FIPA_REQUEST.

---

## 8. Máquinas de estados

**Gestor de una subasta (vendedor)**. Es un `Behaviour` por subasta, y termina (`done()`) en
CERRADA:

```
INSCRIPCION --10 s, sin inscritos----------------------------------> CERRADA
INSCRIPCION --10 s, con inscritos: INFORM inicio + CFP ronda 1-----> RONDA
RONDA --10 s, 2 o más pujas: ACCEPT/REJECT, precio += incremento---> RONDA (nuevo CFP)
RONDA --10 s, 1 puja / 0 pujas: resultado, sin ganador-------------> CERRADA
RONDA --10 s, 1 puja / 0 pujas: resultado + REQUEST Comprar--------> ESPERANDO_CONFIRMACION
ESPERANDO_CONFIRMACION --CompraConfirmada / REFUSE / 30 s----------> CERRADA
```

**Participación en una subasta (comprador)**. Es un `Behaviour` por subasta, y termina en
TERMINADO:

```
INSCRITO --REFUSE------------------------------------------------> TERMINADO
INSCRITO --INFORM InicioSubasta (o primer CFP)--------------------> PUJANDO
PUJANDO  --CFP con precio <= máximo: PROPOSE----------------------> PUJANDO
PUJANDO  --CFP con precio > máximo (o libro quitado de deseos)----> RETIRADO
PUJANDO/RETIRADO --ResultadoSubasta, no ha ganado-----------------> TERMINADO
PUJANDO/RETIRADO --ResultadoSubasta, ha ganado: espera REQUEST
                 --REQUEST Comprar: INFORM CompraConfirmada-------> TERMINADO
```

ACCEPT_PROPOSAL y REJECT_PROPOSAL no cambian el estado: solo indican si el comprador es el líder
de la ronda.

---

## 9. Interfaz gráfica y concurrencia

JADE ejecuta todos los comportamientos de un agente en un hilo, y Swing pinta en otro (el EDT).
Para que no haya problemas de concurrencia:

- **Agente → ventana**: el agente llama a métodos de la ventana que usan
  `SwingUtilities.invokeLater`, y le pasa **copias** de los datos (textos, números o un `TreeMap`
  nuevo), nunca sus propias estructuras.
- **Ventana → agente**: los botones llaman a métodos `...DesdeGUI` del agente. Esos métodos solo
  añaden un `OneShotBehaviour`, así que el trabajo se hace en el hilo del agente.
- `doDelete()` sí se puede llamar directamente desde la ventana.

---

## 10. Limitaciones conocidas

- **Ganador cuando no se vende.** El campo `ganador` de `ResultadoSubasta` es opcional, pero SL
  codifica los predicados por posición, y en la ontología `ganador` va antes que `vendido`. Un
  `ganador` vacío no se puede codificar, así que cuando no hay venta se envía el AID del propio
  vendedor con `vendido = false`, y los compradores deciden mirando `vendido`. Para enviar
  `ganador` vacío habría que mover `ganador` al final en Protégé y volver a generar la ontología.
- **Vendedor que termina en mitad de una subasta.** Si se cierra el vendedor con subastas en
  marcha, los compradores no reciben resultado. Esas participaciones se quedan esperando hasta que
  el comprador termine.
- **Llamadas al DF.** `DFService.register`, `modify` y `deregister` esperan la respuesta del DF
  de forma bloqueante, porque así funciona `DFService`. Es una espera muy corta.
