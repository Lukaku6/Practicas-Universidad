import argparse


def main():

    print("Este es el programa intérprete de autómatas")

    parser = argparse.ArgumentParser(description="Descripción de tu programa")

    parser.add_argument("archivo")

    args = parser.parse_args()

    i = 0
    estados = []
    estados_finales = []
    alfabeto = []
    transiciones = []
    if args.archivo:

        print(f"Se procesará el archivo: {args.archivo}")
        with open(args.archivo, "r") as archivo:
            lineas = archivo.readlines()

            for linea in lineas:

                campos = linea.strip().split()   # separa por espacios
                if not campos or campos[0].startswith("--"):
                    continue

                if i == 0:
                    estados = campos[1:] #para ignorar el numero total, q lo podemos acceder con len(estados) si es necesario
                elif i == 1:
                    estados_finales = campos[1:]
                elif i == 2:
                    alfabeto = campos[1:]
                else:
                    procesar_transiciones(linea,transiciones)

                i += 1

    print("Ya se ha procesado el automáta. Los datos son:")
    print(f"Estados: {estados}")
    print(f"Estados finales: {estados_finales}")
    print(f"Alfabeto: {alfabeto}")
    print(f"Estado inicial: {estados[0]}")

    print("\nIntroduce cadenas para procesar (línea vacía = cadena vacía, 'salir' para terminar): ")

    while True:
        
        cadena = input().strip()
        
        if cadena == "salir":
            break
 
        invalidos = [c for c in cadena if c not in alfabeto] #si el caracter no esta en el alfabeto, es invalido
        if invalidos:
            print(f"Cadena no válida: símbolos fuera del alfabeto {invalidos}")
            continue

        procesar_cadena(cadena, transiciones, estados_finales, estados, alfabeto)


def procesar_cadena(cadena, transiciones, estados_finales, estados, alfabeto):


    eps = len(alfabeto) 

    actual = clausura({estados[0]}, transiciones, estados, eps) #Para calcular la clausura epsilon desde el estado inicial
    print(f"Inicio: {sorted(actual)}")


    for s in cadena: #procesamos las entradas de la cadena una por una
        
        columna = alfabeto.index(s)   # primera posición donde aparece
        
        siguiente = set()
        

        for q in actual:
            siguiente.update(transiciones[estados.index(q)][columna]) #de esta forma, el  set se llena de todos los estados a los q se puede ir desde la clausura actual

        actual = clausura(siguiente, transiciones, estados, eps) #calculo todos los estados alcanzables desde el conjunto de los siguientes estados tras la entradas. 

        if not actual:
                print("Bloqueado: no hay ninguna transición posible. Cadena no aceptada.")
                return

        print(f"{s} -> {sorted(actual)}")

    if any(q in estados_finales for q in actual):
        print("Cadena aceptada. La cadena introducida es válida para el autómata por termiqnar en un estado final.")
    else:
        print("Cadena no aceptada. La cadena introducida no termina en un estado final.")

    
def clausura(conjunto, transiciones, estados, col_eps):
    # estados alcanzables desde "conjunto" usando solo transiciones ε
    resultado = set(conjunto)
    pendientes = list(conjunto)
    while pendientes:
        q = pendientes.pop()
        for p in transiciones[estados.index(q)][col_eps]:
            if p not in resultado:
                resultado.add(p)
                pendientes.append(p)
    return resultado    





def procesar_transiciones(linea, transiciones):
#Convierte una línea de la tabla en una fila de la matriz

    fila = []
    columna = []

# linea.split() parte la línea por espacios. Por ejemplo, "q10 # q20 qaa # #"
# se convierte en ["q10", "#", "q20", "qaa", "#", "#"], y el bucle va tomando cada elemento como token.


    for token in linea.split():
        if token == "#":
            fila.append(columna)
            columna = [] #creo una nueva columna para la siguiente transición
        else:
            columna.append(token)
    transiciones.append(fila) #consultar el docs para ver ejemplo de ejecucion paso a paso de esta función



if __name__ == '__main__':
    main()