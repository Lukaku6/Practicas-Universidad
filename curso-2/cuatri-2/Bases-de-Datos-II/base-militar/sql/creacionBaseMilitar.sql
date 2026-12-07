-- ============================================================
-- EXTENSIÓN: pgcrypto para cifrado de contraseñas con bcrypt
-- ============================================================
CREATE EXTENSION IF NOT EXISTS pgcrypto;

-- =========================
-- cuartel
-- =========================
CREATE TABLE cuartel (
    id_cuartel  INTEGER PRIMARY KEY,
    nombre      VARCHAR(100),
    localizacion VARCHAR(150),
    nmaximo     INTEGER
);

-- =========================
-- habitacion
-- =========================
CREATE TABLE habitacion (
    id_cuartel  INTEGER,
    n_habita    INTEGER,
    m2          INTEGER,
    PRIMARY KEY (id_cuartel, n_habita),
    FOREIGN KEY (id_cuartel) REFERENCES cuartel(id_cuartel) ON DELETE CASCADE ON UPDATE CASCADE
);

-- =========================
-- equipamiento
-- =========================
CREATE TABLE equipamiento (
    id_equipamiento INTEGER PRIMARY KEY,
    id_cuartel      INTEGER,
    tipo            VARCHAR(100),
    descripcion     VARCHAR(500),
    estado          VARCHAR(50),  -- daños del equipamiento: Óptimo/Bueno/DañadoLeve/DañadoGrave
    fecha_adquisicion DATE,
    FOREIGN KEY (id_cuartel) REFERENCES cuartel(id_cuartel) ON DELETE CASCADE ON UPDATE CASCADE
);

-- =========================
-- soldado
-- =========================
CREATE TABLE soldado (
    id_soldado          INTEGER PRIMARY KEY,
    nombre              VARCHAR(100),
    fecha_ingreso       DATE,
    rango               INTEGER,
    disponibilidad      BOOLEAN,
    tipo_combate        VARCHAR(50),
    ser_comandante      INTEGER,
    fecha_salida        DATE,
    id_cuartel          INTEGER,
    correo_soldado      VARCHAR(256) UNIQUE,
    contraseña_soldado  VARCHAR(256),
    FOREIGN KEY (id_cuartel)     REFERENCES cuartel(id_cuartel) ON DELETE RESTRICT ON UPDATE RESTRICT,
    FOREIGN KEY (ser_comandante) REFERENCES soldado(id_soldado) ON DELETE RESTRICT ON UPDATE RESTRICT
);

-- =========================
-- medico
-- =========================
CREATE TABLE medico (
    id_medico           INTEGER PRIMARY KEY,
    nombre              VARCHAR(100),
    fecha_ingreso       DATE,
    especializacion     VARCHAR(100),
    cuartel             INTEGER,
    fecha_salida        DATE,
    correo_medico       VARCHAR(256) UNIQUE,
    contraseña_medico   VARCHAR(256),
    FOREIGN KEY (cuartel) REFERENCES cuartel(id_cuartel) ON DELETE RESTRICT ON UPDATE RESTRICT
);

-- =========================
-- cocinero
-- =========================
CREATE TABLE cocinero (
    id_cocinero         INTEGER PRIMARY KEY,
    nombre              VARCHAR(100),
    fecha_ingreso       DATE,
    especialidad        VARCHAR(100),
    cuartel             INTEGER,
    fecha_salida        DATE,
    correo_cocinero     VARCHAR(256) UNIQUE,
    contraseña_cocinero VARCHAR(256),
    FOREIGN KEY (cuartel) REFERENCES cuartel(id_cuartel) ON DELETE RESTRICT ON UPDATE RESTRICT
);

-- =========================
-- mecanico
-- =========================
CREATE TABLE mecanico (
    id_mecanico         INTEGER PRIMARY KEY,
    nombre              VARCHAR(100),
    fecha_ingreso       DATE,
    vehiculo            VARCHAR(100),
    cuartel             INTEGER,
    fecha_salida        DATE,
    correo_mecanico     VARCHAR(256) UNIQUE,
    contraseña_mecanico VARCHAR(256),
    FOREIGN KEY (cuartel) REFERENCES cuartel(id_cuartel) ON DELETE RESTRICT ON UPDATE RESTRICT
);

-- =========================
-- mision
-- =========================
CREATE TABLE mision (
    id_mision   INTEGER PRIMARY KEY,
    nombre      VARCHAR(100),
    fecha       DATE,
    rango       INTEGER,
    estado      VARCHAR(30),   -- valores válidos: 'Activa', 'Pendiente', 'Finalizada'
    objetivo    VARCHAR(50)
);

-- =========================
-- informe
-- =========================
CREATE TABLE informe (
    id_mision   INTEGER PRIMARY KEY,
    descripcion VARCHAR(500),
    resultado   VARCHAR(50),   -- valores válidos: 'Exito', 'Fracaso', 'Neutro'
    danos       INTEGER,
    bajas       INTEGER,
    fecha_cierre DATE,
    FOREIGN KEY (id_mision) REFERENCES mision(id_mision) ON DELETE CASCADE ON UPDATE CASCADE
);

-- =========================
-- enviar soldado mision
-- =========================
CREATE TABLE enviar_soldado_mision (
    id_soldado  INTEGER,
    id_mision   INTEGER,
    fecha_envio DATE,
    PRIMARY KEY (id_soldado, id_mision, fecha_envio),
    FOREIGN KEY (id_soldado) REFERENCES soldado(id_soldado) ON DELETE RESTRICT ON UPDATE RESTRICT,
    FOREIGN KEY (id_mision)  REFERENCES mision(id_mision)  ON DELETE RESTRICT ON UPDATE RESTRICT
);

-- =========================
-- equipamiento mision
-- =========================
CREATE TABLE equipamiento_mision (
    id_mision       INTEGER,
    id_equipamiento INTEGER,
    PRIMARY KEY (id_mision, id_equipamiento),
    FOREIGN KEY (id_mision)       REFERENCES mision(id_mision)           ON DELETE RESTRICT ON UPDATE RESTRICT,
    FOREIGN KEY (id_equipamiento) REFERENCES equipamiento(id_equipamiento) ON DELETE RESTRICT ON UPDATE RESTRICT
);

-- =========================
-- asignacion equipamiento soldado
-- =========================
CREATE TABLE asignacion_equipamiento_soldado (
    id_soldado      INTEGER,
    id_equipamiento INTEGER,
    fecha_entrega   DATE,
    fecha_devolucion DATE,
    PRIMARY KEY (id_soldado, id_equipamiento),
    FOREIGN KEY (id_soldado)      REFERENCES soldado(id_soldado)           ON DELETE RESTRICT ON UPDATE RESTRICT,
    FOREIGN KEY (id_equipamiento) REFERENCES equipamiento(id_equipamiento) ON DELETE RESTRICT ON UPDATE RESTRICT
);

-- =========================
-- asignacion equipamiento medico
-- =========================
CREATE TABLE asignacion_equipamiento_medico (
    id_medico       INTEGER,
    id_equipamiento INTEGER,
    fecha_entrega   DATE,
    fecha_devolucion DATE,
    PRIMARY KEY (id_medico, id_equipamiento),
    FOREIGN KEY (id_medico)       REFERENCES medico(id_medico)             ON DELETE RESTRICT ON UPDATE RESTRICT,
    FOREIGN KEY (id_equipamiento) REFERENCES equipamiento(id_equipamiento) ON DELETE RESTRICT ON UPDATE RESTRICT
);

-- =========================
-- asignacion equipamiento cocinero
-- =========================
CREATE TABLE asignacion_equipamiento_cocinero (
    id_cocinero     INTEGER,
    id_equipamiento INTEGER,
    fecha_entrega   DATE,
    fecha_devolucion DATE,
    PRIMARY KEY (id_cocinero, id_equipamiento),
    FOREIGN KEY (id_cocinero)     REFERENCES cocinero(id_cocinero)         ON DELETE RESTRICT ON UPDATE RESTRICT,
    FOREIGN KEY (id_equipamiento) REFERENCES equipamiento(id_equipamiento) ON DELETE RESTRICT ON UPDATE RESTRICT
);

-- =========================
-- asignacion equipamiento mecanico
-- =========================
CREATE TABLE asignacion_equipamiento_mecanico (
    id_mecanico     INTEGER,
    id_equipamiento INTEGER,
    fecha_entrega   DATE,
    fecha_devolucion DATE,
    PRIMARY KEY (id_mecanico, id_equipamiento),
    FOREIGN KEY (id_mecanico)     REFERENCES mecanico(id_mecanico)         ON DELETE RESTRICT ON UPDATE RESTRICT,
    FOREIGN KEY (id_equipamiento) REFERENCES equipamiento(id_equipamiento) ON DELETE RESTRICT ON UPDATE RESTRICT
);

-- =========================
-- asignar medico soldado
-- =========================
CREATE TABLE asignar_medico_soldado (
    id_medico   INTEGER,
    id_soldado  INTEGER,
    PRIMARY KEY (id_medico, id_soldado),
    FOREIGN KEY (id_medico)  REFERENCES medico(id_medico)   ON DELETE RESTRICT ON UPDATE RESTRICT,
    FOREIGN KEY (id_soldado) REFERENCES soldado(id_soldado) ON DELETE RESTRICT ON UPDATE RESTRICT
);


-- ============================================================
-- ============================================================
--  DISPARADORES (TRIGGERS)
-- ============================================================
-- ============================================================


-- ============================================================
-- T1. CIFRADO DE CONTRASEÑAS CON BCRYPT (pgcrypto)
--     Se cifra automáticamente en INSERT y UPDATE.
--     El prefijo '$2a$' / '$2b$' indica que ya está cifrado.
-- ============================================================

CREATE OR REPLACE FUNCTION fn_hash_soldado()
RETURNS TRIGGER AS $$
BEGIN
    IF NEW.contraseña_soldado IS NOT NULL
       AND NEW.contraseña_soldado NOT LIKE '$2a$%'
       AND NEW.contraseña_soldado NOT LIKE '$2b$%' THEN
        NEW.contraseña_soldado := crypt(NEW.contraseña_soldado, gen_salt('bf', 10));
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_hash_soldado
    BEFORE INSERT OR UPDATE OF contraseña_soldado ON soldado
    FOR EACH ROW EXECUTE FUNCTION fn_hash_soldado();

-- ----------

CREATE OR REPLACE FUNCTION fn_hash_medico()
RETURNS TRIGGER AS $$
BEGIN
    IF NEW.contraseña_medico IS NOT NULL
       AND NEW.contraseña_medico NOT LIKE '$2a$%'
       AND NEW.contraseña_medico NOT LIKE '$2b$%' THEN
        NEW.contraseña_medico := crypt(NEW.contraseña_medico, gen_salt('bf', 10));
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_hash_medico
    BEFORE INSERT OR UPDATE OF contraseña_medico ON medico
    FOR EACH ROW EXECUTE FUNCTION fn_hash_medico();

-- ----------

CREATE OR REPLACE FUNCTION fn_hash_cocinero()
RETURNS TRIGGER AS $$
BEGIN
    IF NEW.contraseña_cocinero IS NOT NULL
       AND NEW.contraseña_cocinero NOT LIKE '$2a$%'
       AND NEW.contraseña_cocinero NOT LIKE '$2b$%' THEN
        NEW.contraseña_cocinero := crypt(NEW.contraseña_cocinero, gen_salt('bf', 10));
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_hash_cocinero
    BEFORE INSERT OR UPDATE OF contraseña_cocinero ON cocinero
    FOR EACH ROW EXECUTE FUNCTION fn_hash_cocinero();

-- ----------

CREATE OR REPLACE FUNCTION fn_hash_mecanico()
RETURNS TRIGGER AS $$
BEGIN
    IF NEW.contraseña_mecanico IS NOT NULL
       AND NEW.contraseña_mecanico NOT LIKE '$2a$%'
       AND NEW.contraseña_mecanico NOT LIKE '$2b$%' THEN
        NEW.contraseña_mecanico := crypt(NEW.contraseña_mecanico, gen_salt('bf', 10));
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_hash_mecanico
    BEFORE INSERT OR UPDATE OF contraseña_mecanico ON mecanico
    FOR EACH ROW EXECUTE FUNCTION fn_hash_mecanico();


-- ============================================================
-- T2. LÍMITE DE SOLDADOS POR MÉDICO (máximo 3)
--     Usa pg_advisory_xact_lock para evitar condiciones de
--     carrera cuando varias transacciones intentan asignar
--     el mismo médico de forma concurrente.
-- ============================================================

CREATE OR REPLACE FUNCTION fn_limite_soldados_medico()
RETURNS TRIGGER AS $$
DECLARE
    v_count INTEGER;
BEGIN
    -- Bloqueo a nivel de transacción por id_medico para serializar
    -- inserciones concurrentes sobre el mismo médico.
    PERFORM pg_advisory_xact_lock(NEW.id_medico::BIGINT);

    SELECT COUNT(*) INTO v_count
    FROM asignar_medico_soldado
    WHERE id_medico = NEW.id_medico;

    IF v_count >= 3 THEN
        RAISE EXCEPTION
            'RESTRICCIÓN: El médico id=% ya tiene % soldados asignados. Máximo permitido: 3.',
            NEW.id_medico, v_count;
    END IF;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_limite_soldados_medico
    BEFORE INSERT ON asignar_medico_soldado
    FOR EACH ROW EXECUTE FUNCTION fn_limite_soldados_medico();


-- ============================================================
-- T3. ASIGNAR SOLDADO A MISIÓN → disponibilidad = false
--     BEFORE INSERT valida disponibilidad y estado de misión.
--     AFTER INSERT actualiza el flag del soldado.
-- ============================================================

-- Parte A: Validaciones previas (BEFORE)
CREATE OR REPLACE FUNCTION fn_validar_asignacion_mision()
RETURNS TRIGGER AS $$
DECLARE
    v_disponible    BOOLEAN;
    v_nombre_sol    VARCHAR(100);
    v_estado_mision VARCHAR(30);
    v_nombre_mision VARCHAR(100);
BEGIN
    -- 1. Comprobar disponibilidad del soldado
    SELECT disponibilidad, nombre
      INTO v_disponible, v_nombre_sol
      FROM soldado
     WHERE id_soldado = NEW.id_soldado;

    IF NOT v_disponible THEN
        RAISE EXCEPTION
            'RESTRICCIÓN: El soldado "%" (id=%) no está disponible para misiones.',
            v_nombre_sol, NEW.id_soldado;
    END IF;

    -- 2. Comprobar que la misión no está Finalizada
    SELECT estado, nombre
      INTO v_estado_mision, v_nombre_mision
      FROM mision
     WHERE id_mision = NEW.id_mision;

    IF v_estado_mision = 'Finalizada' THEN
        RAISE EXCEPTION
            'RESTRICCIÓN: La misión "%" (id=%) está Finalizada. No se aceptan más asignaciones.',
            v_nombre_mision, NEW.id_mision;
    END IF;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_validar_asignacion_mision
    BEFORE INSERT ON enviar_soldado_mision
    FOR EACH ROW EXECUTE FUNCTION fn_validar_asignacion_mision();

-- ----------

-- Parte B: Marcar soldado como no disponible (AFTER)
CREATE OR REPLACE FUNCTION fn_soldado_no_disponible()
RETURNS TRIGGER AS $$
BEGIN
    UPDATE soldado
       SET disponibilidad = FALSE
     WHERE id_soldado = NEW.id_soldado;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_soldado_no_disponible
    AFTER INSERT ON enviar_soldado_mision
    FOR EACH ROW EXECUTE FUNCTION fn_soldado_no_disponible();


-- ============================================================
-- T4. QUITAR SOLDADO DE MISIÓN → restaurar disponibilidad
--     Solo si no tiene otras misiones Activas o Pendientes.
-- ============================================================

CREATE OR REPLACE FUNCTION fn_restaurar_disponibilidad_baja()
RETURNS TRIGGER AS $$
DECLARE
    v_misiones_vigentes INTEGER;
BEGIN
    SELECT COUNT(*) INTO v_misiones_vigentes
      FROM enviar_soldado_mision esm
      JOIN mision m ON esm.id_mision = m.id_mision
     WHERE esm.id_soldado = OLD.id_soldado
       AND m.estado IN ('Activa', 'Pendiente');

    IF v_misiones_vigentes = 0 THEN
        UPDATE soldado
           SET disponibilidad = TRUE
         WHERE id_soldado = OLD.id_soldado;
    END IF;

    RETURN OLD;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_restaurar_disponibilidad_baja
    AFTER DELETE ON enviar_soldado_mision
    FOR EACH ROW EXECUTE FUNCTION fn_restaurar_disponibilidad_baja();


-- ============================================================
-- T5. FINALIZAR MISIÓN → restaurar disponibilidad de soldados
--     Al actualizar estado a 'Finalizada' se liberan todos
--     los soldados asignados a esa misión.
-- ============================================================

CREATE OR REPLACE FUNCTION fn_restaurar_disponibilidad_fin_mision()
RETURNS TRIGGER AS $$
BEGIN
    IF NEW.estado = 'Finalizada' AND OLD.estado <> 'Finalizada' THEN
        UPDATE soldado
           SET disponibilidad = TRUE
         WHERE id_soldado IN (
             SELECT id_soldado
               FROM enviar_soldado_mision
              WHERE id_mision = NEW.id_mision
         );
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_restaurar_disponibilidad_fin_mision
    AFTER UPDATE OF estado ON mision
    FOR EACH ROW EXECUTE FUNCTION fn_restaurar_disponibilidad_fin_mision();


-- ============================================================
-- T6. VALIDAR ESTADO DE MISIÓN
--     Solo se permiten los valores: 'Activa', 'Pendiente', 'Finalizada'
-- ============================================================

CREATE OR REPLACE FUNCTION fn_validar_estado_mision()
RETURNS TRIGGER AS $$
BEGIN
    -- Aceptar cualquier capitalización y normalizar al formato canónico
    CASE LOWER(NEW.estado)
        WHEN 'activa'     THEN NEW.estado := 'Activa';
        WHEN 'pendiente'  THEN NEW.estado := 'Pendiente';
        WHEN 'finalizada' THEN NEW.estado := 'Finalizada';
        ELSE
            RAISE EXCEPTION
                'RESTRICCIÓN: Estado de misión inválido: "%". Valores permitidos: Activa, Pendiente, Finalizada (sin importar mayúsculas).',
                NEW.estado;
    END CASE;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_validar_estado_mision
    BEFORE INSERT OR UPDATE OF estado ON mision
    FOR EACH ROW EXECUTE FUNCTION fn_validar_estado_mision();


-- ============================================================
-- T7. VALIDAR RESULTADO DE INFORME
--     Solo se permiten los valores: 'Exito', 'Fracaso', 'Neutro'
-- ============================================================

CREATE OR REPLACE FUNCTION fn_validar_resultado_informe()
RETURNS TRIGGER AS $$
BEGIN
    -- Aceptar cualquier capitalización y normalizar al formato canónico
    CASE LOWER(NEW.resultado)
        WHEN 'exito'   THEN NEW.resultado := 'Exito';
        WHEN 'fracaso' THEN NEW.resultado := 'Fracaso';
        WHEN 'neutro'  THEN NEW.resultado := 'Neutro';
        ELSE
            RAISE EXCEPTION
                'RESTRICCIÓN: Resultado de informe inválido: "%". Valores permitidos: Exito, Fracaso, Neutro (sin importar mayúsculas).',
                NEW.resultado;
    END CASE;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_validar_resultado_informe
    BEFORE INSERT OR UPDATE OF resultado ON informe
    FOR EACH ROW EXECUTE FUNCTION fn_validar_resultado_informe();


-- ============================================================
-- T8. VALIDAR FECHA DE CIERRE DEL INFORME
--     La fecha de cierre no puede ser anterior a la fecha
--     en que se creó/programó la misión.
-- ============================================================

CREATE OR REPLACE FUNCTION fn_validar_fecha_cierre_informe()
RETURNS TRIGGER AS $$
DECLARE
    v_fecha_mision DATE;
    v_nombre_mision VARCHAR(100);
BEGIN
    SELECT fecha, nombre
      INTO v_fecha_mision, v_nombre_mision
      FROM mision
     WHERE id_mision = NEW.id_mision;

    IF NEW.fecha_cierre < v_fecha_mision THEN
        RAISE EXCEPTION
            'RESTRICCIÓN: La fecha de cierre del informe (%) no puede ser anterior a la fecha de la misión "%" (%).',
            NEW.fecha_cierre, v_nombre_mision, v_fecha_mision;
    END IF;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_validar_fecha_cierre_informe
    BEFORE INSERT OR UPDATE OF fecha_cierre ON informe
    FOR EACH ROW EXECUTE FUNCTION fn_validar_fecha_cierre_informe();


-- ============================================================
-- T9. INFORME INSERTADO → marcar misión como Finalizada
--     Al registrar el informe de una misión, ésta pasa
--     automáticamente a estado 'Finalizada' (lo que a su vez
--     dispara T5 y libera a los soldados).
-- ============================================================

CREATE OR REPLACE FUNCTION fn_finalizar_mision_con_informe()
RETURNS TRIGGER AS $$
BEGIN
    UPDATE mision
       SET estado = 'Finalizada'
     WHERE id_mision = NEW.id_mision;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_finalizar_mision_con_informe
    AFTER INSERT ON informe
    FOR EACH ROW EXECUTE FUNCTION fn_finalizar_mision_con_informe();


-- ============================================================
-- ============================================================
--  TRANSACCIONES ATÓMICAS Y CONCURRENTES
--  (Ejemplos de uso desde el cliente / aplicación Java)
-- ============================================================
-- ============================================================

-- ============================================================
-- TX-1: Asignar soldado a misión
--   Nivel de aislamiento SERIALIZABLE para evitar anomalías
--   de lectura fantasma cuando dos sesiones comprueban
--   disponibilidad a la vez.
-- ============================================================
/*
BEGIN;
SET TRANSACTION ISOLATION LEVEL SERIALIZABLE;

    -- Bloquear la fila del soldado para escritura exclusiva
    SELECT id_soldado, disponibilidad
      FROM soldado
     WHERE id_soldado = :id_soldado
       FOR UPDATE;

    INSERT INTO enviar_soldado_mision (id_soldado, id_mision, fecha_envio)
    VALUES (:id_soldado, :id_mision, CURRENT_DATE);
    -- El trigger trg_validar_asignacion_mision comprobará disponibilidad
    -- y estado de misión. Si falla lanza EXCEPTION y se hace ROLLBACK.
    -- El trigger trg_soldado_no_disponible actualiza disponibilidad=false.

COMMIT;
*/

-- ============================================================
-- TX-2: Asignar médico a soldado (respeta el límite de 3)
-- ============================================================
/*
BEGIN;
SET TRANSACTION ISOLATION LEVEL SERIALIZABLE;

    INSERT INTO asignar_medico_soldado (id_medico, id_soldado)
    VALUES (:id_medico, :id_soldado);
    -- El trigger trg_limite_soldados_medico usa pg_advisory_xact_lock
    -- para serializar accesos concurrentes al mismo médico.

COMMIT;
*/

-- ============================================================
-- TX-3: Registrar informe y finalizar misión (operación compuesta)
--   Usa SAVEPOINT para poder hacer rollback parcial si el
--   informe falla pero no deshacer otros cambios de la sesión.
-- ============================================================
/*
BEGIN;
SET TRANSACTION ISOLATION LEVEL REPEATABLE READ;

    SAVEPOINT sp_antes_informe;

    INSERT INTO informe (id_mision, descripcion, resultado, danos, bajas, fecha_cierre)
    VALUES (:id_mision, :descripcion, :resultado, :danos, :bajas, CURRENT_DATE);
    -- trg_validar_resultado_informe valida el campo resultado.
    -- trg_finalizar_mision_con_informe actualiza mision.estado='Finalizada'.
    -- trg_restaurar_disponibilidad_fin_mision libera a los soldados.

    -- Si algo falla:
    -- ROLLBACK TO SAVEPOINT sp_antes_informe;

COMMIT;
*/

-- ============================================================
-- TX-4: Verificar contraseña de usuario (ejemplo)
--   La contraseña en BD está cifrada con bcrypt.
--   Para validarla se usa crypt() con el hash almacenado.
-- ============================================================
/*
-- Autenticación de soldado:
SELECT id_soldado, nombre
  FROM soldado
 WHERE correo_soldado    = :correo
   AND contraseña_soldado = crypt(:contraseña_plana, contraseña_soldado);

-- Devuelve 1 fila si las credenciales son correctas, 0 si no.
*/
