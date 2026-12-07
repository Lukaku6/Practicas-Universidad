--1

create view v_interrogatorios as
select i.fecha, p.dni as dniPolicia, p.nombre as nombrePolicia,
      s.dni as dniSospechoso, s.nombre as nombreSospechoso,
      i.testimonio, c.numero as numeroCaso, c.lugar
from interrogar i
join policias p on i.dniPolicia = p.dni
join sospechosos s on i.dniSospechoso = s.dni
join casos c on i.numeroCaso = c.numero
order by i.fecha desc;

--2

create view policias_interroga as
select c.numero as numcaso, p.numero as numpoli, p.nombre as npoli, p.apellido1 as ap1poli, p.apellido2 as ap2poli, ints.fecha as fechaint,
ints.nombre as nombresos,ints.apellido1 as ap1sos, ints.apellido2 as ap2sos
from casos c join gestionar g
on c.numero=g.numerocaso
join policias p
on p.dni=g.dnipolicia
left join (select i.numerocaso,i.dnipolicia, i.fecha, s.nombre, s.apellido1, s.apellido2
from interrogar i join sospechosos s
on i.dnisospechoso=s.dni
where true) as ints
on c.numero=ints.numerocaso and p.dni=ints.dnipolicia
order by numcaso;

--3

create view denuncias_casos_delitos as
select d.numdenuncia as numdenuncia, d.fecha as fecha , d.denunciante, d.numerocaso, c.lugar, del.nombre, del.tipo, d.descripcion
from denuncias d
join casos c on d.numerocaso = c.numero
join asociar a on a.numerocaso = c.numero
join delitos del on a.codigodelito = del.codigo;


--4

create view estadisticas_delitos as
select
   del.codigo,
   del.nombre as delito,
   del.tipo as categoria,
   count(distinct c.numero) as total_casos,
   count(distinct vc.victima) as total_victimas,
   count(distinct ss.dniSospechoso) as total_sospechosos,
   count(distinct sc.dniCulpable) as total_culpables,
   count(distinct p.dni) as total_policias_involucrados,
   count(distinct i.fecha) as total_interrogatorios,
   count(distinct pc.prueba) as total_pruebas_recaudadas
from delitos del
join asociar a on del.codigo = a.codigoDelito
join casos c on a.numeroCaso = c.numero
left join victimasCasos vc on c.numero = vc.caso
left join serSospechoso ss on c.numero = ss.numeroCaso
left join serCulpable sc on c.numero = sc.numeroCaso
left join gestionar g on c.numero = g.numeroCaso
left join policias p on g.dniPolicia = p.dni
left join interrogar i on c.numero = i.numeroCaso
left join pruebasCaso pc on c.numero = pc.caso
group by del.codigo, del.nombre, del.tipo;



--5

create view culpables_caso as
select c.numero as numero_caso,
 c.lugar,
 s.dni,
 s.nombre,
 s.apellido1,
 s.apellido2
from casos c
join serCulpable sc on c.numero = sc.numeroCaso
join sospechosos s on s.dni = sc.dniCulpable;



--6

create view caso_datos as
select
  c.numero                         as numero_caso,
  c.lugar                          as lugar,
  count(distinct ss.dniSospechoso) as total_sospechosos,
  count(distinct sc.dniCulpable)   as total_culpables,
  count(distinct pc.prueba)        as total_pruebas,
  max(i.fecha)                     as fecha_ultimo_interrogatorio
from casos c
left join serSospechoso ss on ss.numeroCaso = c.numero
left join serCulpable   sc on sc.numeroCaso = c.numero
left join pruebasCaso  pc on pc.caso       = c.numero
left join interrogar   i  on i.numeroCaso  = c.numero
group by c.numero, c.lugar;



