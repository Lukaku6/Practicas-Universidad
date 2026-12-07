#ex1
mostra=c("b","b","r","mb","m","b","b",
         "r","mm","b","mb","mb","r","b","m"
         ,"b","mb","mb","b","r")

#X="Grao de satisfaccion"

#Cualitativa ordinal

class(mostra)
mostraf=factor(mostra,levels=c("mm","m","r","b","mb"))
mostraf #factor coje un vector y encuentra distintos niveles

#en este caso muy malo, malo, regular, bueno, muy bueno

#frecuencias absolutas:
ni=table(mostraf);ni

#frecuencias relativas:
n=length(mostraf);n
fi=ni/n;fi

#frecuencais absolutas acumuladas:
Ni=cumsum(ni);Ni

#frecuencais relativas acumuladas.
Fi=cumsum(fi);Fi

#taboa de frecuencia
taboa=cbind(ni,fi,Ni,Fi);taboa

#Representacion gráfica (con diagrama de barras ou de sectores)
barplot(ni,col="purple",border="cyan",
        main="Diagrama de barras",space=2)

pie(ni,col=rainbow(5),
     main="Diagrama de sectores")


#exercicio2:
install.packages("MASS")
library(MASS)
head(quine)
?quine

#variable sexo:cualitativa nominal

#non ten sentido facer as acumuladas, solo relativas e absolutas

ni=table(quine$Sex)
n=length(quine$Sex)

fi=ni/n
taboa_sex=cbind(ni,fi);taboa_sex

#variable idade: cualitativa ordinal tal e como está definido consideramolo así

n=length(quine$Age)
ni=table(quine$Age);ni
fi=
Ni=
Fi=
  
  
#taboa de continxencia:
tab=table(quine$Sex,quine$Age);tab
addmargins(tab)

#representar graficamente os datos de idade?
#diagrama de barras


barplot(table(quine$Age),main="Diagrama de barras")

#exercicio 3
head(geyser)

#cuantitativa continua /histograma e diagrama de caixa
hist(geyser$duration)
hist(geyser$duration,freq=F,xlab="Duration(segs)",ylab="Densidade",main="Histograma")#con alturas as densidades de frecuencia (area total=1)
hist(geyser$duration,freq=F,breaks=4) #reduce el numero de intervalos a 2 más del numero establecido, por lo que parece, aunque realmente deberia representar los cortes por lo que seria n+1 barras, pero no se cumple

#al poner freq = F (false), establecemos que el eje y sea mediante densidad y no frecuencia absoluta

boxplot(geyser$duration,main="Diagrama de caixa",col="darkblue")

#medidas características:
summary(geyser$duration) #esto te hace la mayoria de medidas características
mean(geyser$duration)
quantile(geyser$duration,probs=c(0.25,0.5,0.75))
median(geyser$duration)
sc2=var(geyser$duration)#cuasi-varianza
#para varianza normal hay que multiplicar el numerador por n-1 y dividirlo por n
n=length(geyser$duration)
s2=((n-1)/n)*sc2;s2
sc=sd(geyser$duration)#cuasi-desviacion típica
#para desviación típica normal hay que multiplicar por sqrt(n-1) y dividir entre sqrt(n)
s=sqrt((n-1)/n)*sc;s
range(geyser$duration)
diff(range(geyser$duration)) #hay que restar el valor máximo entre el minimo para conocer el rango

#exercicio 4:
head(quine)
DiasF=quine$Days[quine$Sex=="F"];DiasF
DiasM=quine$Days[quine$Sex=="M"];DiasM
#variable cuantitativa discreta con moitos valores diferentes polo que a trataremos como unha continua

#representacion grafica de continua=histograma o diagrama de caixa

par(mfrow=c(1,2)) #parte la pantalla para poder poner dos graficas
hist(DiasF,freq=F,ylim=c(0,0.055))
hist(DiasM,freq=F,ylim=c(0,0.055))


par(mfrow=c(1,1))
boxplot(quine$Days~quine$Sex)
boxplot(quine$Days~quine$Age)

#medidas características para ambos grupos
summary(DiasF)
summary(DiasM)

#exercicio 5:

head(airquality)
vento = airquality$Wind
hist(vento)
boxplot(vento)
hist(vento,breaks=4)
hist(vento,breaks=9)
hist(vento,breaks=14)
hist(vento,breaks=19)

#hay atipicos segundo o diagrama de caixa
sort(vento) #ordena de menor a mayor
#os tres valores máis altos serán os atípicos

#Exercicio proposto:
install.packages("datasets")
library(datasets)
head(mtcars)

#mpg cuantitativa continua
#cyl cuantitativa discreta
#disp cuantitativa continua
#hp cuantitativa discreta
#drat cuantitativa continua
#wt cuantitativa continua
#qsec cuantitativa continua
#vs cualitativa nominal
#am cuanlitativa nominal
#gear cuantitativa discreta
#carb cuantitativa discreta



summary(mtcars$mpg)
summary(mtcars$cyl)
summary(mtcars$disp)
summary(mtcars$hp)
summary(mtcars$drat)
summary(mtcars$qsec)
summary(mtcars$vs)
summary(mtcars$am)
summary(mtcars$gear)
summary(mtcars$carb)
apply(mtcars,2,summary)#1 = aplicar summary por filas, 2= aplicar summary por columnas
#hace el sumari de todos los campos de mtcars
head(mtcars)

mean(mtcars$mpg)
median(mtcars$mpg)

#moda no tiene funcion directapero podemos verlo con la grafica del histograma

sort(table(mtcars$mpg))

#


var(mtcars$hp) #son cuasi pero valen bien
x=sqrt(var(mtcars$hp))
x
quantile(mtcars$wt,probs=c(0.25,0.5,0.75))

hist(mtcars$mpg)
hist(mtcars$hp)
boxplot(mtcars$hp)#si hay valor atipico
plot(mtcars$hp,mtcars$mpg,pch=16,xlab="cabalos",main="Diagrama de dispersion") #exponencial decreciente
