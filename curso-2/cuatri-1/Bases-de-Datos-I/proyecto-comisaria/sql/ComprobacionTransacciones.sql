---------------------------------------------------------
-- TRANSACCIÓN 1
---------------------------------------------------------
BEGIN;

INSERT INTO sospechosos (dni, nombre, apellido1, apellido2, fechanacimiento)
VALUES ('99999999R', 'Luis', 'García', 'Fernández', '1985-03-15');

INSERT INTO sersospechoso (numerocaso, dnisospechoso)
VALUES (101, '99999999R');

INSERT INTO interrogar (fecha, dnipolicia, testimonio, numerocaso, dnisospechoso)
VALUES (CURRENT_DATE, '33333333C', 'Niega conocer a la víctima', 101, '99999999R');

COMMIT;

-- Verificación transacción 1
SELECT * FROM sospechosos WHERE dni = '99999999R';
SELECT * FROM sersospechoso WHERE dnisospechoso = '99999999R' AND numerocaso = 101;
SELECT * FROM interrogar WHERE dnisospechoso = '99999999R' AND numerocaso = 101;



---------------------------------------------------------
-- TRANSACCIÓN 2
---------------------------------------------------------

BEGIN;

-- Insertar nuevo caso
INSERT INTO casos (numero, lugar)
VALUES (1001, 'Calle Mayor 123');

-- Asociar delitos al caso
INSERT INTO asociar (numeroCaso, codigoDelito)
VALUES (1001, 1);

INSERT INTO asociar (numeroCaso, codigoDelito)
VALUES (1001, 3);

-- Registrar víctimas
INSERT INTO victimasCasos (caso, victima)
VALUES (1001, 'Juan Pérez');

INSERT INTO victimasCasos (caso, victima)
VALUES (1001, 'María López');

-- Asignar policías al caso
INSERT INTO gestionar
VALUES (1001, '11111111A');

INSERT INTO gestionar
VALUES (1001, '22222222B');

COMMIT;

-- Verificación transacción 2
SELECT * FROM casos WHERE numero = 1001;
SELECT * FROM asociar WHERE numeroCaso = 1001;
SELECT * FROM victimasCasos WHERE caso = 1001;
SELECT * FROM gestionar WHERE numerocaso  = 1001;



---------------------------------------------------------
-- TRANSACCIÓN 3
---------------------------------------------------------
BEGIN;

DELETE FROM serculpable
WHERE dniculpable = '23456789B' AND numerocaso = 102;

INSERT INTO sospechosos
VALUES ('98127634N', 'Nicolás', 'Rodríguez', 'Blanco', '2006-01-10');

INSERT INTO sersospechoso
VALUES (102, '98127634N');

INSERT INTO serculpable
VALUES (102, '98127634N');

COMMIT;

-- Verificación transacción 3
rollback;

SELECT * FROM serculpable WHERE dniculpable = '23456789B' AND numerocaso = 102;
SELECT * FROM sospechosos WHERE dni = '98127634N';
SELECT * FROM sersospechoso WHERE dnisospechoso = '98127634N' AND numerocaso = 102;
SELECT * FROM serculpable WHERE dniculpable = '98127634N' AND numerocaso = 102;



---------------------------------------------------------
-- TRANSACCIÓN 4 (CORREGIDA)
---------------------------------------------------------
begin;

-- insertar nuevo policía sin comandante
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

-- comprobación 1: policía insertado
select *
from policias
where dni = '55555555A';

-- comprobación 2: comandante asignado
select dni, nombre, apellido1, apellido2, comandante
from policias
where dni = '55555555A';

-- comprobación 3: verificar que el comandante existe
select *
from policias
where dni = '11111111A';



---------------------------------------------------------
-- TRANSACCIÓN 5
-- Requiere que el policía 88888888H exista previamente
---------------------------------------------------------
BEGIN;

UPDATE policias
SET sueldo = 3000.00,
    comandante = NULL
WHERE dni = '88888888H';

UPDATE policias
SET comandante = '88888888H'
WHERE dni = '77777777G';

COMMIT;

-- Verificación transacción 5
SELECT dni, sueldo, comandante FROM policias WHERE dni = '88888888H';
SELECT dni, comandante FROM policias WHERE dni = '77777777G';



---------------------------------------------------------
-- TRANSACCIÓN 6
---------------------------------------------------------
BEGIN;

INSERT INTO pruebasCaso (caso, prueba)
VALUES (101, 'Huella dactilar en la cerradura');

INSERT INTO pruebasCaso (caso, prueba)
VALUES (101, 'Grabación cámara portal');

COMMIT;

-- Verificación transacción 6
SELECT * FROM pruebasCaso WHERE caso = 101;
