#Directorio de traballo

#operacións aritmeticas
2^3
2**3
#tipos de datos en R

#tipo numeric (numeros enteiros ou reais)
class(2)
#tipos character (letras)
class("Abcd")
#tipo logical (V ou F)
class(TRUE)

#asignacions:
x=3
y<-5
X
x_3 =3
x.3 = 3

#Exercicio 1:
#apartado A:
t= c(0, 0.25 , 0.5, 0.75)
t1=seq(from = 0, to=0.75, len=4);t1
t2= seq(0, 0.75, by=0.25);t2
?seq #para acceder a axuda da función
length(t) #lonxitude do vector
sort(t) #ordenar de menor a maior o vector
sort(t, decreasing=TRUE)
t^2
sum(t^2)
sin(2*pi*t)
t[1]#acceso a elemento dun vector
t[-3] #todo o vector salvo posicion 3
t[-c(3,4)] #todo vector salvo posicion 3 y 4
#elementos do vector que superon o 0.2

t>0.2
t[t>0.2]
which(t>0.2)
sqrt(t)

#apartado B:
esp=c(83.2,82.5,83.0,83.4,82.4,81.4,81.4,81.8,81.6)
med=mean(esp)#media
debaixo = esp[esp<med]
enriba = esp[esp>med]
which(esp<med)
which(esp>med)

#apartado C: 
#Creacion de matrices
f1=1:4
f2=5:8
f3=9:12
f4=13:16
?rbind
A = rbind(f1,f2,f3,f4);A
c1=c(1,5,9,13)
c2=c(2,6,10,14)
c3=c(3,7,11,15)
c4=c(4,8,12,16)
B=rbind(c1,c2,c3,c4);
A =matrix (1:16, nrow = 4, ncol = 4, byrow=TRUE); A
B = matrix(1:16, nrow = 4, ncol = 4); B

#buscar elementos dunha matrizç
A[2,3]
A[2:4, c(3,4)] #submatriz fila 2 a fila 4 y columnas 3 y 4
A+B
A-B
A*B #producto elemento a elemento
C=A %*% B
det(C)
solve(C) #inversa non existe porque determinante=0
eigen(C)
autoval=eigen(C)$values
sum(autoval)
sum(diag(C))
prod(autoval)

#Exercicio 2:

lista = list(nomes = c("Juan", "Josefina"), fillos = 3,idade = c(16,11,4), 
             enquisa = matrix(c(8,3,7,5,5,10,4,7,4,7), nrow =5, ncol=2, byrow= T))
lista

#Exercicio 3: Data Frame

datos = data.frame(hec = c(0.8, 1.1, 0.6, 3.2,1.4,2.1,1.5,0.2,1,6.1), ocupacion = c(1200,650,1060,235,1300,300,750,150,440,500))
datos
datos$zona=c(1,1,1,2,3,2,3,3,3,2)
datos
plot(datos$hec,datos$ocupacion,
     main="Diagrama de dispersión",
     xlab="Hectareas",
     ylab="Ocupacion",
     pch=16,
     col= datos$zona)
datos$zona=c(1,1,1,2,3,2,3,3,3,2)
datos

#exercicio 4;
#define una función llamada letras que genera una cadena de texto aleatoria de longitud n usando letras minúsculas del alfabeto inglés.
letras=function(n){
  aux=sample(letters,size=n,replace=T)#permite que las muestras se repitan
  res=paste(aux,collapse ="")
  return(res)
}
letras(8)
#exercicio 5:
install.packages("LearningStats") #instalamos o paquete e solo se fai unha vez
library(LearningStats) #para poder utilizarla hay que importar la libreria

#exercicio 6:primero set as working directory la carpeta en la que estamos
dat = read.table("ige.csv", header= T, sep= ",", dec = ".")
dat
