(defrule progenitor-padre
   (padre ?p ?h)
   =>
   (assert (progenitor ?p ?h)))

(defrule progenitor-madre
   (madre ?m ?h)
   =>
   (assert (progenitor ?m ?h)))


(defrule esHermano
   (padre ?p ?a)
   (padre ?p ?b)
   (madre ?m ?a)
   (madre ?m ?b)
   (test (neq ?a ?b))
   =>
   (assert (hermano ?a ?b)))

(defrule esTio
   (progenitor ?p ?s)
   (hermano ?p ?t)
   =>
   (assert (tio ?t ?s)))

(defrule esSobrino
   (tio ?t ?s)
   =>
   (assert (sobrino ?s ?t)))

(defrule esPrimo
   (progenitor ?p1 ?a)
   (progenitor ?p2 ?b)
   (hermano ?p1 ?p2) ; no es necesario verificar que a y b sean distintos pq asumimos que no hay datos en los cuales los progenitores sean hermanos
   =>
   (assert (primo ?a ?b)))


(defrule esAbuelo
   (progenitor ?g ?p)
   (progenitor ?p ?n)
   =>
   (assert (abuelo ?g ?n)))