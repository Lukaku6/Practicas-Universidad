#practica 5.

#exercicio 1
#faremos unha matriz. Cada columna será unha das 500 mostras e as filas seran o tamaño da mostra n
ns=500 #numero de mostras
n=c(10,20,100,500) #tamaño mostral
mu=5; sigma=1;
i=0;
#poñemolo en bucle para facer 4 imaxes dos 4 graficos segundo diferentes n

par(mfrow=c(2,2))
for (i in 1:length(n)){
x=matrix(rnorm(n[i]*ns,mean=mu,sd=sigma),nrow=n[i],ncol=ns)
media=apply(x,2,mean)#o 2 e para facer por columnas a operacion que queremos que neste caso e a mean
#na variable media teño 500 valores, a media de cada columna.
sc=apply(x,2,sd) #cuasi desviacion tipica das 500 columnas
est=(media-mu)/(sc/sqrt(n[i]))

hist(est,freq=F,ylim=c(0,0.4)) #frec false para que trabaje con densidad de frecuencia y no frecuencias absolutas

lines(density(est),col=2,lwd=2)

#Engadimos T de student teorica, perfecta respecto á liña vermella que a a nosa da mostra suavizada
#iso implica T student de 9, de 19,de 99 e de 499

xseq=seq(min(est),max(est),len=1000)
lines(xseq,dt(xseq,df=n[i]-1),lwd=2,col=4)
}


#exercicio 2
#

#x= tempo de resposta en milisegundos //definimos variable
#XeN(mu,sigma) con media e varianza poblacionais descoñecidas
#intervalo de confianza do 92%
par(mfrow=c(1,1))
library(LearningStats)
x=c(12.5,13.2,11.8,12.9,13.5,12.2,11.9,12.7,13.1,12.4)
Mean.CI(x,conf.level=0.92)


#xa = tempo de resposta do servidor A en milisegundos
#xb = tempo de resposta do servidor B en milisegundos
#son independentes

#ambas siguen distribucions normais de medias e varianzas descoñecidas

nA=15;medA=120;varA=25;
nB=12;medB=130;varB=30;

#importante pasar os datos en orden porque se non a media que aparecería seria xbarra B - xbarra A

diffmean.CI(x1=medA,x2=medB,n1=nA,n2=nB,s1=sqrt(varA),s2=sqrt(varB),conf.level=0.95)

#exercicio 4

ns=500; n=100; p=0.7
#p exitos, n tamaño y ns nº de muestras

#rbinom(500*100, size=1,prob=0.7)#genracion de esos 50000 datos

x=matrix(rbinom(500*100, size=1,prob=0.7),nrow=n,ncol=ns)
prop=apply(x, 2, mean)
hist(prop, freq=F,main="Proporción muestral")
lines(density(prop),lwd=2,col=2)
xseq=seq(min(prop),max(prop),len=1000)

lines(xseq,dnorm(xseq,mean=0.7,sd=sqrt((0.7*0.3)/100)),col=5,lwd=3)


#exercicio 5

#variable de interese e se estan satisfeitos co o producto ou non
#X é estar satisfeito coa app. Posibles valores, si e non.
#distribucion Bernoulli(p) descoñecida obviamente
#a pgorro mostral e 150/200
n=200
exitos=150
proportion.CI(x=exitos,n=n, conf.level=0.95)

#exercicio6

n1=400
exitos1=280
n2=350
exitos2=245

diffproportion.CI(x1=exitos1,x=exitos2,n1=n1,n=n2,conf.level=0.95)

# as proporcions teoricas, que non as muestrais, poden asumirse igual se o intervalo pasa polo cero




