(defrule BorraVarios
   (a b)
   ?Borrar <- (d ?)
   =>
   (retract ?Borrar))

(defrule Otra
   (d ?)
   =>
   (printout t "OK" crlf))