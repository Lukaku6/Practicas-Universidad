#x="prefiren a proba escrita"
#xeBer(p)

n=72
exitos=41

#hipótese nula: p<=0.5
#hipótese alternativa: p>0.5
library(LearningStats)
proportion.test(x=exitos,n=n, p0=0.5, alternative="greater", alpha=0.1) #alternative, hipotese alternativa puede se less, greater two-sided dependiendo si buscamos mayor, menor o igual/distinto
#o T obs e o estatistico avaliado na mostra. 
#RR e a rexion de rexeittamento
#non rexeitamos o h0(alternativa nula) pq non existen evidencias estatisticamente significativas para afirmar que a maioria do alumnado prefire a proba escrita
#isto debese a que t obs non pertence á rexion de rexeitamento 
#pvalor e a area en azul que aparece na rexion de rexeitamento
#se o estadistico cae fora, ese a probabilidade que deixa é mais grande que o alpfa. O p valor tamén permite decidir un contraste
#pvalor <= 0 non rexeitamos H0 e viceversa

#a rexion de receitament  é o vermello e o Tobs e o valor límite de pvalor

#EX 2:

#X = puntuacion en escala Smellen de agudeza visual
#xeN(media desconocida, varianza desconocida)
#contraste sobre a media(mu)

#H0:mu<=0.55
#Halternativa: mu>0.55 //alternativa es siempre de la que se pide pruebas

x=c(0.71,0.66,0.64,0.49,0.80,0.67,0.52,0.81,0.55,0.65)
mu0=0.55
Mean.test(x=x,mu0=mu0,alternative="greater",alpha=0.1)
#rexeitamos a hipotese nula porque o Tobs cae dentro da rexion de recxeitament
#poderiamos rexeitalo tamen porque pvalor é menor que alpha, 0.1
#existen evidencias estatisticamente significativas de que a puntuacion media é superior a 0.55

#Ex3:

#x="Tempos de vida do sistema de ventilacion" (anos)
#x existe en N(mu,sigmacadrado) ambos descoñecidas.
#nos contrastes de tipo igual/distinto, siempre ponemops como hipotesis alternativa el distinto.
#contrasete sobre a varianza
#H0: =0.5
#Halterantiva:

x=c(9.9,8.7,10.3,10.5,9.6,9.2,9.8,10.9,9.8)
variance.test(x=x,sigma0=0.5,alternative="two.sided",alpha=0.01)

#o estadistico non cae na rexion de rexeitamento e o pvalor é maior que alpha, polo que non rexeitamos a hipotese nula.
#non hay evidencias estatisticamente significativas de que a varianza sexa distina de 0.5.

#ex4:

#x1=tempo de execucion do algoritmo A
#x2=tempo de execucion do algoritmo b
#x1EN(mu1,varianza)
#x2EN(mu2,varianza)
#diferencia de medias.

#varianzas iguales

#H0 = mu1=mu2
#Halternativa= mu1!=mu2


x1=c(12.3,15.4,21.7,17.2,38.8,42.1,10.5,23.3,35.6,28.4)
x2=c(21.2,18.6,25.1,14.7,52.3,65.2,40.8,43.4,35.6,42.0)
sigma1=variance.CI()
sigma2
diffmean.test(x1=x1,x2=x2,var.equal = TRUE, paired = FALSE, alternative = "two.sided", alpha = 0.05)
