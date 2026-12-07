
(defrule regla-tipo-agente
=>
(printout t "Que tipo de agente es (vehiculo/peaton)? ") (assert (tipoagente (read)))
)


(defrule regla-semaforo-vehiculo
(tipoagente vehiculo)
=>
(printout t "De que color está el semáforo (verde/ambar/rojo/intermitente)? ") (assert (semaforo (read)))
)

(defrule regla-semaforo-peaton
(tipoagente peaton)
=>
(printout t "De que color está el semáforo de peatón (verde/ambar/rojo/intermitente)? ") (assert (semaforo (read)))
)

(defrule agente-puede-pasar (tipoagente ?tipo) (semaforo verde)
=>
(printout t "El agente " ?tipo " puede pasar" crlf)
)

(defrule debe-esperar (tipoagente ?tipo) (semaforo rojo)
=>
(printout t "El agente " ?tipo " debe esperar" crlf)
)

(defrule con-cuidado (tipoagente ?tipo) (semaforo ambar|intermitente)
=>
(printout t "El agente " ?tipo " puede pasar con cuidado" crlf)
)