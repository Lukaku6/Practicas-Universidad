#exercicio 1
#X = “número de caras en 3 lanzamientos de una moneda”. 
#Representa función masa y su función de distribución.
#posibilidades (ccc,c++,+c+,++c....)
x=0:3
px=c(1/8,3/8,3/8,1/8)  #deducido da resolucion real do exercicio a papel
plot(x,px,type='h',xlab="Numero de caras",ylab='Probabilidades',main='funcion de masa de probabilidade')
#tipe h para que no haga puntos como si fuera diagrama de dispersion, sino para que haga lineas.
Fx=cumsum(px);Fx


plot(x,Fx,xlim=c(-1,5),ylim=c(0,1),main='Funcion de distribución')

segments(0:4,c(Fx,1),1:5,c(Fx,1)) #eje x, eje y del inicio del segmento, ejex eje y del final del segmento
segments(-1,0,0,0) #probabilidad nula x<0
segments(3,1,5,1)  #probabilidad 1 para x>3

#Exercicio 2:Ruleta

#posibles resultados:1,5,30€, con probabilidades 0,5  0,45  0,05

#el juego es justo? es decir, de en media non perdo cartos.

#X= "retorno" variable discreta

x=c(1,5,30)
px=c(0.5,0.45,0.05)

media=sum(x*px)
media

weighted.mean(x,px)
#non é un xogo xusto porque retorna menos do que invirte

#ganancia e varianza da mesma. Y=X-5; recordemos que var=E[x^2]-E[x]^2

y=x-5 #ganancia neta al saber que para participar gastas al menos 5€
y

#ganancia esperada promedio es lo que se calcula aquí abajo
med=sum(y*px)
med #de media perdo 0.75 porque obteño normalmente 4.25 pero para xogar necesito meter 5
#calculo de la varianza. Lo hace de forma un poco rara pero cuadra con la formula
e2=sum(y^2*px);e2
varianza=e2-med^2;varianza
#desviacion tipica
sqrt(varianza)

#exercicio 3:dominio establecido -1,1

#as condicions para a funcion de densidade son : que a imaxe sexa maior 
#ou igual a cero e que a area baixo a curva sexa 1

#pola funcion coa que traballamos, k ten que ser maior ou igual a cero para que a imaxe sempre sexa positiva 
#en canto a integral, para que valga 1, k ten que ser igual a 0.75

fdens=function(x){(3/4)*(1-x^2)} #usando formula de densidad y masa dibuja para intervalo -1,1
Fdist=function(x){-x^3/4+3/4*x+1/2}
par(mfrow=c(1,2))
x=seq(-1,1,len=100)
plot(x,fdens(x),type='l')
plot(x,Fdist(x),type='l')
par(mfrow=c(1,1))

#moda
#la moda de una normal es cero pq el máximo esta centrado
#por tanto, el pto o ptos donde la funcion acada o máximo ou máximos será onde haxa valores da moda

#calcular a probabilidade de p(-0,5<=x<=1)

integrate(fdens,lower=-0.5,upper=1)

#alternativa: calcular p de todo o que vai ata o un e descartar a que esta entre -1 e -0,5
#importante ten en conta que probabilidades acumuladas, polo que basta con facer:
#F(1)-F(-0,5) pq son probabilidades acumuladas

Fdist(1)-Fdist(-0.5)


#Exercicio 4

#para una variable discreta, teremos as funcions de : masa,distrubucion,cuantil, e xerara valores aleatorios
#nomenclatura: dbinom,pbinom,qbinom,rbinom.As negativas son nbinom...

#P(Bi(4,0.75)=1)
dbinom(1,size=4,prob=0.75)

#xenerar 5 valores dunha binomial 6,0.3
rbinom(5,size=6,prob=0.3)

#P(Bi(6,0.3)<=4)
pbinom(4,size=6,prob=0.3)

#P(3<=Bi(6,0.3)<=5)

#dos formas de hacer lo mismo. restar una cola a la izquierda pq x esta acotado entre 2 valores
sum(dbinom(3:5,size=6,prob=0.3))
pbinom(5,size=6,prob=0.3)-pbinom(2,size=6,prob=0.3)

#xenerar 4 valores duna Binomial negativa (8,0.4)

rnbinom(4,size=8,prob=0.4)

#Bernouilli é binomial cun unico intento

#Xeometrica é unha binomial negativa cun unico exito

dnbinom(3,size=1,prob=0.65)

#poisson = numero de exitos nun tempo establecido. Funcion de masa de Pois(1)

x=0:10
px=dpois(x,lambda=1);px
plot(x,px,type="h",lwd=3) #solo sirve para que sepas que la poisson es decreciente en cuanto a masa de probabilidad.
Fx=cumsum(px)
Fx
plot(x,Fx,type="s")

#comparar la distrubucion dunha poison cunha binomial (1,0.01)
#practicamente iguais
z=0:100
pz1=dpois(z,lambda=1)
Fz1=cumsum(pz1)

pz2=dbinom(z,size=100,prob=0.01)
Fz2=cumsum(pz2)


par(mfrow=c(1,2))


plot(z,Fz1,type="s",main="Pois(1)",xlim=c(0,10))
plot(z,Fz2,type="s",main="Bi(100,0.01)",xlim=c(0,10))
     
par(mfrow=c(1,1))


#Exercicio 5:

#xeneramos 15 valores dunha distribucion uniforme ()

runif(15,min=3,max=4)

#apartado b deberes

#P(N(160,100)<150)

pnorm(150,mean=160,sd=10)

#xenerar 100 valores dunha normal N(1,4)

rnorm(100,mean=1,sd=2)


#facer representacion densidades...


#apartado e) N(0, 1), N(5, 1) y N(0, 4).

#o intervalo no que tomaran valores basease na formula (mu-4sigma,mu+4sigma)

#para que todas as normais poidan estar incluidas no mesmo intervalo, collemos o menor e maior absolutos de todos os intervalos, -8,9

x=seq(-8,9,by=0.01)
f1=dnorm(x,mean=0,sd=1)
f2=dnorm(x,mean=5,sd=1)
f3=dnorm(x,mean=0,sd=4)
plot(x,f1,type="l",lwd=2)
lines(x,f2,col=2,lwd=2)
lines(x,f3,col=3,lwd=2)
legend("topleft",legen=c("N(0,1)","N(5,1)","N(0,2^2)"),lwd=2,col=c(1,2,3))

#Apartado f)

qnorm(0.5,mean=0,sd=1)
qnorm(0.05,mean=0,sd=1)

#era obvio que la mediana iba a cuadrar en 0,5 en una normal