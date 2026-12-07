--USUARIOS
--1. Insertar un nuevo usuario en la tabla Usuarios
INSERT INTO Usuarios (nombreUsuario, contraseña, enlinea) VALUES (?,?,?);

--2. Actualizar el estado en línea de un usuario
UPDATE Usuarios SET enlinea = ? WHERE nombreUsuario = ?;

--3. Actualizar la contraseña de un usuario
UPDATE Usuarios SET contraseña = ? WHERE nombreUsuario = ?;

--4. Obtener datos de un usuario específico
SELECT nombreUsuario FROM Usuarios WHERE nombreUsuario = ? AND contraseña = ?;

--5. Buscar un usuario por nombre de usuario
SELECT nombreUsuario FROM Usuarios WHERE nombreUsuario LIKE ?;

--6. Resetear estado en línea de todos los usuarios
UPDATE Usuarios SET enlinea = 0;

--AMISTAD
--1. Solicitar amistad entre dos usuarios
INSERT INTO Amistad (emisor_id, receptor_id, estado) VALUES (?,?,0);

--2. Aceptar una solicitud de amistad
UPDATE Amistad SET estado = 1 WHERE emisor_id = ? AND receptor_id = ? AND estado = 0;

--3. Rechazar una solicitud de amistad
DELETE FROM Amistad WHERE emisor_id = ? AND receptor_id = ?;

--4. Obtener todas las solicitudes de amistad pendientes para un usuario
SELECT u.nombreUsuario
FROM Amistad a JOIN Usuarios u ON a.emisor_id = u.nombreUsuario
WHERE a.receptor_id = ? AND a.estado = 0;

--5. Obtener todas las amistades online de un usuario
SELECT u.nombreUsuario
FROM Amistad a JOIN Usuarios u ON a.receptor_id = u.nombreUsuario
WHERE a.emisor_id = ? AND a.estado = 1 AND u.enlinea = 1;

UNION

SELECT u.nombreUsuario
FROM Amistad a JOIN Usuarios u ON a.emisor_id = u.nombreUsuario
WHERE a.receptor_id = ? AND a.estado = 1 AND u.enlinea = 1;

--TRIGGER para evitar que se inserten solicitudes de amistad cruzadas
BEFORE INSERT ON Amistad
BEGIN
SELECT RAISE(ABORT, 'Ya existe una solicitud o amistad entre estos usuarios')
    WHERE EXISTS (
        SELECT 1 FROM Amistad
        WHERE emisor_id = NEW.receptor_id
          AND receptor_id = NEW.emisor_id
    );
END;
