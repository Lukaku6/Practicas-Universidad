/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lukas
 *
 * Created on 13 de diciembre de 2024, 18:40
 */


#include <stdio.h>
#include <stdlib.h>
#define DataInicio 2007
#define DataFinal 2016
typedef  struct {
    char name_pais[4];
    char serie_pais[17];
    float numero[10];
    int D_inicio;
    int D_final;
}DatosEmpregos;
//creamos la misma struct que el DAT maneja
DatosEmpregos vAustria; //no almacena nada, simplemente nos permite trabajar posteriormente en fseek para avanzar el nº correcto de bytes

typedef struct {
    float *nums ;
}DatosEmpregos_d; //struct para almacenar los floats de los años correspondientes

DatosEmpregos_d *read_struct(FILE *dat, int PrimeiraData, int SegundaData) {
    DatosEmpregos_d *resultado; //definimos aqui el puntero que almacenará los floats en la struct
    resultado = (DatosEmpregos_d*)malloc(sizeof(DatosEmpregos_d)*10); //reservamos espacio para max 10 structuras
    if(resultado == NULL) {
        printf("[ERROR] No se pudo reservar memoria");
    }
    int i = 0;
    while(!feof(dat) && i<DataFinal-DataInicio+1) { //Mientras no se haya alcanzado el final del archivo y los años del intervalo sean validos,
        rewind(dat); //tras leer la estructura hay que traer el puntero al inicio del Dat de vuelta. Eso en cada iteracion
        resultado[i].nums = (float *)malloc(sizeof(float)*(SegundaData-PrimeiraData+1)); //habra tantos numeros como años haya en el intervalo, pq cada año tiene un numero asociado en esa serie
        if(resultado[i].nums == NULL) {
            printf("[ERROR] No hay memoria disponible para guardar la línea %d", i);
        }
        fseek(dat, sizeof(DatosEmpregos)*i + sizeof(vAustria.serie_pais)+sizeof(vAustria.name_pais), SEEK_SET); //Colocamos o cursor ao principio dos floats, saltando pais y serie
        //gracias al i, podemos avanzar de estructura en estructura en el archivo y por tanto, hacemos rewind pq avanza si partimos desde el principio, no desde dnd habiamos dejado el puntero.
        fseek(dat, sizeof(char)*3,SEEK_CUR); //Avanzamos os 3 bytes de char residuais que aparecen por errores random na xeracion do DAT
        
        fseek(dat, sizeof(float)*(PrimeiraData-2007), SEEK_CUR); // Avanzamos ata o ano de inicio a buscar
        
        if(fread(resultado[i].nums, sizeof(float), (SegundaData-PrimeiraData+1), dat) != (SegundaData-PrimeiraData+1)) { //Si la lectura del dato de un año de la serie no coincide con el dato que está en el archivo, que salte error.
            //es una genialidad, porque guardas el valor a la vez que comparas que sea valido.
            printf("[ERROR] La lectura falló en la iteración %d", i);
        };
        i++; //avanzamos al siguiente valor
    }
    printf("[SUCCESS] Saliendo del archivo...\n");
    return resultado;
}

int main() {
    DatosEmpregos_d *datos;
    FILE *dat = fopen("AUT_jobs_2007_2016.dat", "rb");
    if(dat == NULL) {
        printf("[ERROR] No se pudo abrir el archivo\n");
    }//leemos intervalo de datos
    int ano1; printf("\nIntroduzca a primeira data: "); scanf("%d", &ano1);
    while(ano1>DataFinal || ano1<DataInicio) {
        printf("\n[ERROR] O dato debe estar no rango 2007-2016, introduzca novamente: "); scanf("%d", &ano1);
    }
    int ano2; printf("\nIntroduzca a segunda data: "); scanf("%d", &ano2);
    while(ano2>DataFinal || ano2<DataInicio) {
        printf("\n[ERROR] O dato debe estar no rango 2007-2016, introduzca novamente: "); scanf("%d\n", &ano2);
    }//filotramos años validos
    if (ano1 > ano2) {
        int temp = ano1; ano1 = ano2; ano2= temp;
    }
    datos = read_struct(dat, ano1, ano2); //leemos el dat
    for(int j=0; j < 10; j++){ //imprimimos los float del intervalo de años de una forma peculiar
        
        //lo que hacemos es imprimir de cada serie, y por tanto de cada struct, el intervalo de float que queremos.
        //es decir, primero iteramos dentro del campo de valores y luego iteramos la struct en la que estamos.
        printf("------- Serie %d ------\n", j+1); //10 SERIES = 10 ITERACIONES. EN cada serie imprimimos tantos valores como años haya en el intervalo
        for(int i = 0; i <=ano2-ano1; i++) {//obviamente en esta iteracion tenemos que iterar tantas veces como años haya en el intervalo
            
            printf("Ano %d: %.13f\n", ano1+i, datos[j].nums[i]); //año y su correspondiente float, todo dentro de la misma serie
        }
    } 
    free(datos);
    fclose(dat);
    return 0;
}

//por qué no se define tamaño dinamico para vAustria?
// *resultado es un array de structs? intuyo que si.
//pq usamos rewind?

//tras haber resolvido esto, podemos deducir que datos = resultado a nivel memoria pero uno es local y por tanto no nos sirve en main(), pero si que lo necesitamos
//datos [0] indica que es la primera struct de 10 que tiene DatosEmpregos_d. En esa primera struct, indicamos que elemento queremos de la 1º struct.
//la 1º struct, al igual que todas, tendrá tantos datos como años haya en el intervalo pedido, con lo que nos devolverá el dato del año que pedimos en la serie de la struct en la que estamos