dat = read.table("DatosGapminder.csv", header=TRUE,sep=",",dec=".")
head(dat)
dim(dat)
#read.table mete en un dataframe, separado por campos los datos de un csv
#Apartado a) Como é cuantitativa continua, escolleremos Histograma ou diagrama de caixa

hist(dat$PCs)
boxplot(dat$PCs) 

#apartado b)
n=length(dat$PCs);n
var(dat$PCs)*((n-1)/n)
sqrt(var(dat$PCs)*((n-1)/n))#1º forma de hacer desviacion tipica
sd(dat$PCs)*sqrt((n-1)/n)#2º forma de hacer desviacion típica
#apartado c)
quantile(dat$PCs,probs=c(0.3,0.6,0.9))

#Apartado d) tipificar pasa por restar a media e dividir pola desviacion típica

med = mean(dat$PCs)
desv = sd(dat$PCs)*sqrt((n-1)/n)
PCs_tip = (dat$PCs-med)/desv
mean(PCs_tip) #media 0
sd(PCs_tip)*sqrt((n-1)/n) #desv tip 1

#tiene logica que media=0 y desv =1 porque en eso consiste tipificar

#apartado e)
dat$GDP
n=length(dat$GDP)
hist(dat$GDP)
boxplot(dat$GDP) 
valores_atipicos=sort(dat$GDP)[173:177];valores_atipicos #en el boxplot conocemos cuantos son atipicos y al ordenarlos, sabemos que tienen que ser los n últimos
pos=which(dat$GDP%in%valores_atipicos);pos #te dice las posiciones originales de los paises que presentan los valores atipicos
dat$Paises[pos]

var(dat$GDP)*((n-1)/n)
sqrt(var(dat$GDP)*((n-1)/n))

sd(dat$GDP)*sqrt((n-1)/n)

quantile(dat$GDP,probs=c(0.3,0.6,0.9))

med1 = mean(dat$GDP);med1
desv1 = sd(dat$GDP)*sqrt((n-1)/n);desv1
GDP_tip = (dat$GDP-med1)/desv1;
med2 = mean(GDP_tip);med2                 #revisar esta linea
sd(GDP_tip)*sqrt((n-1)/n) #media y desviacion tipica para revisar que al tipificar lo hicimos correctamente y que nos de 0,1

#Exercicio 2. las dependencias me las especifica el resultado y llamare y a la dependiente

y=dat$GDP  #variable resposta ou dependente
x=dat$PCs  #variable explicativa ou independente

#ejemplo: variables, horas de estudio y nota de examen. Pues nota del examen depende de horas de estudio, es la dependiente/respuesta

#apartado a)
plot(x,y,main="Diagrama de dispersion", xlab="PCs",ylab="PIB") #parece que o crecemento é máis exponencial que lineal, pero aplicaremos un modelo lineal igualmente

#Apartado b)
cov(x,y)  #o signo dinos se a relacion e directa ou inversa. Non nos aporta máis información
cor(x,y)

#relacion directa e forte por alta correlacion

#Apartado c)
mod = lm(y~x);mod#ecuacion da recta de regresion

#y= -3032.6+446.6*x é a nosa reta de regresion
abline(mod,lwd=2)

#Apartado d) 
summary(mod)


#Apartado e)

res=mod$residuals
res
plot(x,res,pch=16,cex=1.2) #representamos los residuos para que estén cercanos a cero lo maximo posible. El resultado no es excelente porque estamos estimando algo exponencial con metodos basados en relaciones lineals
abline(h=0) #linea recta en el eje y =0, sin más, la de regresion nos la hizo antes en el ej anterior pq usamos la variable que contiene a la recra de regresion con lm

#Calcula predicciones para la variable GDP sabiendo que la variable PCs toma los valores
#x0 = 5, x1 = 25yx2 =75.
# sustituir polo valor de x na formula da recta de regresion que calculamos antes

summary(x)


#5,25 e 75 estan no rango, (entre o mínimo e o máximo), polo que podemos facer prediccion

predict(mod,newdata=data.frame(x=c(5,25,75))) #newdata ten que ser obligatorio o dataframe
#predice valores de x=5,x=25 y X=75 basandose en el modelo de regresion
#non pode haber un producto interior bruto negativo, polo que significa que estamos axustando unha recta pero realmente deberiamolo facer cunha exponencial

UE=c("Austria", "Belgium", "Bulgaria", "Croatia", "Republic of Cyprus",
      "Czech Republic", "Denmark", "Estonia", "Finland", "France", "Germany",
      "Greece", "Hungary", "Ireland", "Italy", "Latvia", "Lithuania",
      "Luxembourg", "Malta", "Netherlands", "Poland", "Portugal", "Romania",
      "Slovakia", "Slovenia", "Spain", "Sweden")

filas=which(dat$Paises%in%UE)  #no los 27 paises de la union europea están en la base de datos original, por eso 23
datUE=dat[filas,]
dim(datUE)
head(datUE)
setdiff(UE,dat$Paises)#paises da union europea que non estan na base de datos orixinal. Lee has diferencias entre os 27 totais e os da base de datos
plot(datUE$PCs, datUE$GDP,pch=20,cex=3)
mod2=lm(datUE$GDP~datUE$PCs)
mod2
abline(mod2,lwd=2)


#solucion dataframe para nuevo apartado que se inventó en clase.
xx=datUE$PCs
predict(mod2,newdata=data.frame(xx=c(75))) #newdata ten que ser obligatorio o dataframe
#5 e 25 non estan no rango de valores de PCs da union europea
x2 = datUE$PCs
mod3 = lm(datUE$GDP~x2)
predict(mod3, newdata = data.frame(x2 = c(5, 25, 75)))

#exercicio 3

library(MASS)
head(geyser)

#a)

y = geyser$waiting
x = geyser$duration

plot(x, y)

#b)
cov(x,y)
cor(x,y)
#hay unha relacion inversa polo signo negativo e é medianamente forte (0.64)

#c)
mod = lm(y~x)

mod
abline(mod, col = "2")

#d)
summary(mod) #0.4155 é bastante baixo, só se explica o 40% aproximadamente

#e)
res = mod$residuals
res
plot(x, res)
abline(h = 0)

#f)
summary(x) #podemos facer en 2.3, 4.3 pero non en 7, xa que non esta no rango de valores
predict(mod, newdata = data.frame(x = c(2.3,4.3)))

