--1

select
  s.dni,
  s.nombre,
  s.apellido1,
  count(distinct sc.numerocaso) as total_casos
from
  sospechosos s
left join
  sersospechoso sc on s.dni = sc.dnisospechoso
group by
  s.dni, s.nombre, s.apellido1
order by
  total_casos desc;
 
 

--2 Corregida por usar nombres de atributos incorrectos
 
select
s.dni,
s.nombre,
s.apellido1,
count(distinct vc.victima) as numero_victimas
from
   sospechosos s
join
   sersospechoso ss on s.dni = ss.dnisospechoso 
join
   victimascasos vc on ss.numerocaso  = vc.caso
group by
   s.dni, s.nombre, s.apellido1
having
   count(distinct vc.victima) >= 3;

  


--3
  
 select c.numero, c.lugar,
 	count(distinct ss.dniSospechoso) as num_sospechosos,
    count(distinct sc.dniCulpable) as num_culpables
from casos c
left join serSospechoso ss on c.numero = ss.numeroCaso
left join serCulpable sc on c.numero = sc.numeroCaso
group by c.numero, c.lugar;



--4

select nombre, count(*) as casos_gestionados
from policias p join gestionar g
on p.dni = g.dniPolicia
group by dni


--5

select
   c.numero,
   c.lugar,
   count(vc.victima) as total_victimas
from casos c
left join victimasCasos vc on c.numero = vc.caso
group by c.numero, c.lugar;


--6

select c.numero, c.lugar, count(*) as veces_sospechoso
from casos c
join serSospechoso ss on c.numero = ss.numeroCaso
where ss.dniSospechoso = '12345678A'
group by c.numero, c.lugar;


--7

select p.dni, p.nombre, p.apellido1, i.fecha, i.numeroCaso
from interrogar i
join policias p on i.dniPolicia = p.dni
join casos c on i.numeroCaso = c.numero
order by i.fecha desc;


--8

select c.numero as numero_caso, c.lugar, count(d.codigo) as total_delitos
from casos c
join asociar a on a.numerocaso = c.numero
join delitos d on d.codigo = a.codigoDelito
group by c.numero, c.lugar
order by numero asc


--9

select numerocaso,avg(edad)
from (select s.dni as dnisospechoso,extract (year from age(current_date,s.fechanacimiento)) as edad
from sospechosos s) as sedad natural join sersospechoso ss
group by ss.numerocaso
order by ss.numerocaso


--10

select s2.nombre, s2.apellido1, s2.dni, count(s.dniculpable) as delitos
from serculpable s
join sospechosos s2 on s.dniculpable  = s2.dni
group by s2.dni, s2.nombre, s2.apellido1


--11

select d.tipo, count(d2.numdenuncia) as denuncias
from denuncias d2
join asociar a on a.numerocaso = d2.numerocaso
join delitos d on d.codigo = a.codigodelito
group by d.tipo


--12

select s.dni, s.nombre, d.nombre as delito, d.tipo
from sospechosos s
join sersospechoso ss on ss.dniSospechoso = s.dni
join asociar a on a.numerocaso = ss.numerocaso
join delitos d on d.codigo = a.codigodelito
order by s.dni