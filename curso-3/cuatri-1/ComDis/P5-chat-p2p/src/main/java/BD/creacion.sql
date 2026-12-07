-- Activar el soporte de claves foráneas en SQLite (importante hacerlo al conectar)
PRAGMA foreign_keys = ON;

CREATE TABLE IF NOT EXISTS Usuarios (
    nombreUsuario varchar(255) PRIMARY KEY COLLATE NOCASE,
    contraseña varchar(255) NOT NULL,
    enlinea INTEGER NOT NULL CHECK (enlinea IN (0, 1)) -- 0 = desconectado, 1 = conectado
);

CREATE TABLE IF NOT EXISTS Amistad (
    emisor_id varchar(255) NOT NULL,
    receptor_id varchar(255) NOT NULL,
    estado INTEGER NOT NULL CHECK (estado IN (0, 1)), -- 0 = pendiente, 1 = aceptada
    PRIMARY KEY (emisor_id, receptor_id),
    CHECK (emisor_id <> receptor_id),
    FOREIGN KEY (emisor_id) REFERENCES Usuarios(nombreUsuario) ON DELETE CASCADE,
    FOREIGN KEY (receptor_id) REFERENCES Usuarios(nombreUsuario) ON DELETE CASCADE
);