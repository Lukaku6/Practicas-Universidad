#include <stdio.h>
#include "RamificacionTrivial.h"
#include "lista.h"

int contadorNodos = 0;

int max(int num1, int num2) {
    return (num1 > num2) ? num1 : num2;
}

void BE(NODO *x) {
    x->BE = (x->CI + x->CS) / 2.0;
}

//ultimo nivel, es solución.

int Solucion(NODO x) {
    return x.nivel == N - 1;
}

void CI_trivial(NODO *x, int B[][N]) {
    x->CI = x->bact;
}

void CS_trivial(NODO *x, int B[][N]) {
    int max_val = 0;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (B[i][j] > max_val) {
                max_val = B[i][j];
            }
        }
    }

    x->CS = x->bact + (N - x->nivel - 1) * max_val;
}


//recorro la lista para sacar de la lista aquel nodo con mayor BE

NODO Seleccionar(TLISTA LNV) {
    TPOSICION posActual, posMayorBE;
    NODO nodoActual, nodoMayorBE;

    posActual = primeroLista(LNV);
    posMayorBE = posActual;
    recuperarElementoLista(LNV, posActual, &nodoMayorBE);

    while (posActual != finLista(LNV)) {
        recuperarElementoLista(LNV, posActual, &nodoActual);
        if (nodoActual.BE >= nodoMayorBE.BE) {
            nodoMayorBE = nodoActual;
            posMayorBE = posActual;
        }
        posActual = siguienteLista(LNV, posActual);
    }

    suprimirElementoLista(&LNV, posMayorBE);

    return nodoMayorBE;
}

//empieza el algoritmo de ramificación y poda con cotas triviales y se ejecuta mientras la lista de nodos vivos no esté vacía

void asignacionTrivial(int B[][N], NODO *s) {
    TLISTA LNV;
    NODO raiz, x, y;
    float C = 0;

    contadorNodos++;
    raiz.bact = 0;
    raiz.nivel = -1;
    for (int i = 0; i < N; i++) {
        raiz.tupla[i] = -1;
        raiz.usadas[i] = 0;
    }

    CI_trivial(&raiz, B);
    CS_trivial(&raiz, B);
    BE(&raiz);

    C = raiz.CI;
    crearLista(&LNV);
    insertarElementoLista(&LNV, primeroLista(LNV), raiz);

    while (!esListaVacia(LNV)) {
        x = Seleccionar(LNV);//seleccionar x y lo elimina de la LNV
        if (x.CS > C) {//ramificamos: generamos cada hijo

            for (int i = 0; i < N; i++) {//para cada hijo y de x
                y.nivel = x.nivel + 1;

                for (int k = 0; k < N; k++) {
                    y.tupla[k] = x.tupla[k];
                    y.usadas[k] = x.usadas[k];
                }

                if (!x.usadas[i]) {//nodo valido
                    y.tupla[y.nivel] = i;//ciudad 'i' galeón 'nivel'
                    y.usadas[i] = 1;
                    y.bact = x.bact + B[y.nivel][i];

                    CI_trivial(&y, B);
                    CS_trivial(&y, B);
                    BE(&y);

                    contadorNodos++;

                    if (Solucion(y) && y.bact > s->bact) {
                        *s = y;
                        C = max(C, y.bact);
                    } else if (!Solucion(y) && y.CS > C) {
                        insertarElementoLista(&LNV, finLista(LNV), y);//inserto por el final(FIFO)
                        C = max(C, y.CI);
                    }
                }
            }
        }
    }

    printf("\nUsando asignación trivial y tamaño %d\n", N);
    printf("Valor óptimo: %f\n", C);
    for(int i=0;i<N;i++){
        printf("%d ", (s->tupla[i]) + 1);
    }
    printf("\nNúmero de nodos explorados con estimaciones triviales: %d\n", contadorNodos);
    printf("\n");

    contadorNodos = 0;
    destruirLista(&LNV);
}