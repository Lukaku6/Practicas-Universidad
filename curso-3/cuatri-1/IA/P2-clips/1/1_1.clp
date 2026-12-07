(deffacts hechos-iniciales
   (nombre Juanjo)
   (nombre Juan)
   (apellido-1 Cruz)
   (apellido-1 Perez)
   (apellido-2 Lopez)
   (nombre Federico)
   (apellido-1 Perez)
   (apellido-2 Jimenez))


(defrule regla-nombre
   (nombre ?nombre)
   =>
   (printout t "Tu nombre de pila es " ?nombre crlf))

(defrule regla-nombre-completo
   (nombre ?nombre)
   (apellido-1 ?apellido1)
   (apellido-2 ?apellido2)
   =>
   (printout t "Te llamas " ?nombre " " ?apellido1 " " ?apellido2 crlf)) ;crlf es para el retorno de carro