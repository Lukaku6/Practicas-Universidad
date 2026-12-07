--1

select numero, lugar
from casos
where lugar = 'Madrid';

--2

select dni, nombre, apellido1, apellido2, fechacontratacion 
from policias p
where fechacontratacion > '2010-01-01';

--3

select count(*) as total_casos
from casos


--4 Corregida

select dniPolicia, count(*)
from interrogar
group by dniPolicia;

--5

select codigo, nombre, tipo
from delitos;


--6

select dni, nombre, apellido1, apellido2, fechaNacimiento
from sospechosos
order by fechaNacimiento asc;


--7


select numerocaso as caso, nombre as delito, tipo
from asociar a, delitos d
where a.codigodelito = 2 and a.codigodelito = d.codigo


--8

select dni, nombre, apellido1, apellido2, fechaNacimiento
from sospechosos s
where s.fechanacimiento < '1990-01-01'
order by s.fechaNacimiento asc;


--9

select*
from sospechosos
where apellido1 = 'Lamas'
order by nombre asc;


--10

select count(*)
from serculpable
where dniculpable is not null


--11

select d.numerocaso as caso, s.nombre, s.apellido1 as apellido, d.numdenuncia, d.denunciante, d.fecha, d.descripcion 
from secretarios s, denuncias d
where s.dni = d.dnisecretario
order by d.fecha desc


--12 Modificada para que muestre algo la consulta (pq en 2025 no habia denuncias basicamente)

select numdenuncia, fecha, denunciante, numerocaso as caso
from denuncias d
where fecha between '2023-01-01' and '2025-12-31'
order by fecha desc

