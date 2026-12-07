--1

begin transaction;
insert into sospechosos (dni, nombre, apellido1, apellido2, fechanacimiento)
values ('99999999R', 'Luis', 'García', 'Fernández', '1985-03-15');
insert into sersospechoso (numerocaso, dnisospechoso)
values (101, '99999999R');
insert into interrogar (fecha, dnipolicia, testimonio, numerocaso, dnisospechoso)
values (current_date, '33333333C', 'Niega conocer a la víctima', 101, '99999999R');
commit;


--2

begin transaction;
-- Insertar nuevo caso
insert into casos (numero, lugar) values (1001, 'Calle Mayor 123');
-- Asociar delitos al caso
insert into asociar (numeroCaso, codigoDelito) values (1001, 1);
insert into asociar (numeroCaso, codigoDelito) values (1001, 3);
-- Registrar víctimas
insert into victimasCasos (caso, victima) values (1001, 'Juan Pérez');
insert into victimasCasos (caso, victima) values (1001, 'María López');
-- Asignar policías al caso
insert into gestionar values (1001, '11111111A');
insert into gestionar values (1001, '22222222B');
commit;


--3

begin transaction;
delete from serculpable
where dniculpable = '23456789B' and numerocaso = 102;
insert into sospechosos values ('98127634N','Nicolás','Rodríguez','Blanco','2006-01-10');
insert into sersospechoso values(102,'98127634N');
insert into serculpable values (102,'98127634N');
commit;


--4 Corregida

begin;

-- insertar nuevo policía
insert into policias (
    dni, nombre, numero, apellido1, apellido2,
    fechanacimiento, fechacontratacion, sueldo, comandante
)
values (
    '55555555A',
    'roberto',
    2000,
    'pena',
    'lopez',
    '1975-06-18',
    '2000-01-10',
    3200.00,
    null
);

-- asignar comandante existente
update policias
set comandante = '11111111A'
where dni = '55555555A';

commit;


--5 Esta transaccion solo funciona gracias a que existe ya un usuario con dni 88888888H. Sino, no funcionaria
begin transaction;
update policias
set sueldo = 3000.00,
	comandante = null
where dni = '88888888H';
update policias
set comandante = '88888888H'
where dni = '77777777G';
commit;


--6

begin transaction;
insert into pruebasCaso (caso, prueba)
values(101, 'Huella dactilar en la cerradura');
insert into pruebasCaso (caso, prueba)
values (101, 'Grabación cámara portal');
commit;

