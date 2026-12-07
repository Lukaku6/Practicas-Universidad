-- ==========================================================
-- SCRIPT DE DATOS MASIVOS PARA BASEMILITAR
-- Proyecto: Sistema de Gestión de Misiones Militares
--
-- NOTAS IMPORTANTES:
--  - Las contraseñas en texto plano son cifradas automáticamente
--    por los triggers trg_hash_* al momento del INSERT.
--  - Los datos históricos (misiones ya Finalizadas) se insertan
--    con los triggers de validación deshabilitados temporalmente,
--    ya que representan registros pasados donde las reglas
--    actuales no aplican retroactivamente.
-- ==========================================================

-- 1. CUARTELES
INSERT INTO cuartel (id_cuartel, nombre, localizacion, nmaximo) VALUES
(1, 'Base Esperanza - Comando Central',    'Madrid (Sierra)',     1000),
(2, 'Cuartel General de Infantería',       'Sevilla (Base Aérea)', 800),
(3, 'Centro de Operaciones Tácticas Gamma','Zaragoza',             600),
(4, 'Puesto de Avanzada Delta',            'Pirineos',             300),
(5, 'Base Logística Epsilon',              'Valencia (Puerto)',    500);

-- 2. HABITACIONES
INSERT INTO habitacion (id_cuartel, n_habita, m2) VALUES
(1, 101, 50), (1, 102, 50), (1, 103, 100),
(2, 201, 40), (2, 202, 40), (2, 203, 60),
(3, 301, 30), (3, 302, 30),
(4, 401, 25), (4, 402, 25),
(5, 501, 45), (5, 502, 45);

-- 3. EQUIPAMIENTO
INSERT INTO equipamiento (id_equipamiento, id_cuartel, tipo, descripcion, estado, fecha_adquisicion) VALUES
(1,  1, 'Rifle de Asalto',               'HK G36E con mira óptica',          'Óptimo',      '2022-01-10'),
(2,  1, 'Rifle de Asalto',               'HK G36E con mira óptica',          'Bueno',       '2022-01-10'),
(3,  1, 'Vehículo Ligero',               'VAMTAC Jeep Blindado',             'Óptimo',      '2021-05-15'),
(4,  2, 'Rifle de Asalto',               'HK G36E standar',                  'Óptimo',      '2022-03-20'),
(5,  2, 'Ametralladora Ligera',          'MG4 Calibre 5.56',                 'Bueno',       '2021-11-12'),
(6,  2, 'Chaleco Antibalas',             'Nivel IV Cerámico',                'DañadoLeve',  '2023-01-15'),
(7,  3, 'Kit de Primeros Auxilios Avanzado','Maleta médica trauma',          'Óptimo',      '2023-06-01'),
(8,  3, 'Detector de Metales',           'Modelo táctico portátil',          'Óptimo',      '2022-08-10'),
(9,  4, 'Rifle de Precisión',            'Accuracy International L96',       'Óptimo',      '2020-04-05'),
(10, 4, 'Visor Nocturno',               'Gafas de visión térmica',           'Óptimo',      '2022-12-01'),
(11, 5, 'Camión Logístico',             'Iveco M250 10t',                    'Bueno',       '2019-09-30'),
(12, 5, 'Herramientas Pesadas',         'Set de mantenimiento blindados',    'Bueno',       '2021-02-20');

-- 4. SOLDADOS
-- Las contraseñas en texto plano se cifran automáticamente
-- mediante el trigger trg_hash_soldado (bcrypt, coste 10).

-- Rango 5: Capitanes (Comandantes)
INSERT INTO soldado (id_soldado, nombre, fecha_ingreso, rango, disponibilidad, tipo_combate, ser_comandante, fecha_salida, id_cuartel, correo_soldado, contraseña_soldado) VALUES
(10, 'Capitán Alberto Ruiz',   '2010-05-20', 5, TRUE, 'Estrategia',             NULL, NULL, 1, 'alberto.ruiz@ejercito.es',  'pass123'),
(20, 'Capitán Sofía Méndez',   '2011-08-15', 5, TRUE, 'Operaciones Especiales', NULL, NULL, 2, 'sofia.mendez@ejercito.es',  'pass123'),
(30, 'Capitán Marcos León',    '2012-03-10', 5, TRUE, 'Logística',              NULL, NULL, 3, 'marcos.leon@ejercito.es',   'pass123');

-- Rango 4: Tenientes (Submandos)
INSERT INTO soldado (id_soldado, nombre, fecha_ingreso, rango, disponibilidad, tipo_combate, ser_comandante, fecha_salida, id_cuartel, correo_soldado, contraseña_soldado) VALUES
(11, 'Teniente Elena Paz',    '2015-02-14', 4, TRUE, 'Infantería',   10, NULL, 1, 'elena.paz@ejercito.es',    'pass123'),
(12, 'Teniente Iván Sorolla', '2016-11-20', 4, TRUE, 'Caballería',   10, NULL, 1, 'ivan.sorolla@ejercito.es', 'pass123'),
(21, 'Teniente Sara Valera',  '2014-06-05', 4, TRUE, 'Inteligencia', 20, NULL, 2, 'sara.valera@ejercito.es',  'pass123');

-- Rango 3: Sargentos
INSERT INTO soldado (id_soldado, nombre, fecha_ingreso, rango, disponibilidad, tipo_combate, ser_comandante, fecha_salida, id_cuartel, correo_soldado, contraseña_soldado) VALUES
(101, 'Sargento Juan Pérez',  '2018-01-10', 3, TRUE, 'Infantería Ligera', 11, NULL, 1, 'juan.perez@ejercito.es',   'pass123'),
(102, 'Sargento Luis García', '2019-04-12', 3, TRUE, 'Artillería',        12, NULL, 1, 'luis.garcia@ejercito.es',  'pass123'),
(201, 'Sargento Mario López', '2017-08-01', 3, TRUE, 'Infantería Pesada', 21, NULL, 2, 'mario.lopez@ejercito.es',  'pass123'),
(301, 'Sargento Alba Rico',   '2020-02-15', 3, TRUE, 'Comunicación',      30, NULL, 3, 'alba.rico@ejercito.es',    'pass123');

-- Rango 1 y 2: Cabos y Soldados (Tropa)
INSERT INTO soldado (id_soldado, nombre, fecha_ingreso, rango, disponibilidad, tipo_combate, ser_comandante, fecha_salida, id_cuartel, correo_soldado, contraseña_soldado) VALUES
(1001, 'Cabo Daniel Sancho',       '2021-03-01', 2, TRUE, 'Infantería',   101, NULL, 1, 'daniel.sancho@ejercito.es', 'pass123'),
(1002, 'Soldado Recluta Eva Mira', '2023-01-15', 1, TRUE, 'Infantería',   101, NULL, 1, 'eva.mira@ejercito.es',      'pass123'),
(1003, 'Soldado Hugo Rey',         '2022-09-10', 1, TRUE, 'Explorador',   101, NULL, 1, 'hugo.rey@ejercito.es',      'pass123'),
(2001, 'Cabo Inés Calvo',          '2021-06-20', 2, TRUE, 'Artillería',   201, NULL, 2, 'ines.calvo@ejercito.es',    'pass123'),
(2002, 'Soldado Lucas Amo',        '2022-12-01', 1, TRUE, 'Infantería',   201, NULL, 2, 'lucas.amo@ejercito.es',     'pass123'),
(3001, 'Cabo Julia Vera',          '2021-11-15', 2, TRUE, 'Infantería',   301, NULL, 3, 'julia.vera@ejercito.es',    'pass123'),
(4001, 'Soldado Carlos Teo',       '2023-05-10', 1, TRUE, 'Montaña',       30, NULL, 4, 'carlos.teo@ejercito.es',    'pass123'),
(5001, 'Soldado Blanca Sol',       '2022-01-20', 1, TRUE, 'Mantenimiento', 30, NULL, 5, 'blanca.sol@ejercito.es',    'pass123');

-- 5. PERSONAL DE APOYO
-- Las contraseñas se cifran automáticamente en el INSERT.
INSERT INTO medico (id_medico, nombre, fecha_ingreso, especializacion, cuartel, fecha_salida, correo_medico, contraseña_medico) VALUES
(1, 'Dra. Ana Torres', '2016-01-15', 'Cirugía de Guerra', 1, NULL, 'ana.torres@med.es',   'med123'),
(2, 'Dr. Carlos Díaz', '2018-03-10', 'Traumatología',     2, NULL, 'carlos.diaz@med.es',  'med123'),
(3, 'Dra. Elena Gil',  '2020-11-20', 'Emergencias',       3, NULL, 'elena.gil@med.es',    'med123');

INSERT INTO cocinero (id_cocinero, nombre, fecha_ingreso, especialidad, cuartel, fecha_salida, correo_cocinero, contraseña_cocinero) VALUES
(1, 'Pedro Ruiz',    '2015-06-20', 'Cocina de Campaña', 1, NULL, 'pedro.ruiz@cook.es',     'cook123'),
(2, 'Miguel Santos', '2019-09-01', 'Nutrición Militar', 2, NULL, 'miguel.santos@cook.es',  'cook123');

INSERT INTO mecanico (id_mecanico, nombre, fecha_ingreso, vehiculo, cuartel, fecha_salida, correo_mecanico, contraseña_mecanico) VALUES
(1, 'Jose Martín',    '2017-04-12', 'Vehículos Blindados', 1, NULL, 'jose.m@mecanico.es',    'mech123'),
(2, 'Alberto Cruz',   '2018-11-30', 'Aeronaves Ligeras',   3, NULL, 'alberto.c@mecanico.es', 'mech123');

-- 6. MISIONES
-- Primero se insertan las misiones activas/pendientes (triggers habilitados normalmente).
INSERT INTO mision (id_mision, nombre, fecha, rango, estado, objetivo) VALUES
(100, 'Escudo de Hierro', '2024-05-15', 3, 'Activa',   'Vigilancia de frontera'),
(101, 'Ruta Segura',      '2024-05-20', 1, 'Pendiente','Escolta de suministros'),
(102, 'Trueno Lejano',    '2024-06-01', 4, 'Pendiente','Infiltración táctica'),
(103, 'Ojo de Águila',    '2024-06-15', 2, 'Pendiente','Reconocimiento aéreo');

-- Las misiones históricas se insertan como 'Pendiente' para no violar
-- el trigger de estado en las asignaciones. Luego se finalizan a través
-- del INSERT del informe (trigger trg_finalizar_mision_con_informe).
INSERT INTO mision (id_mision, nombre, fecha, rango, estado, objetivo) VALUES
(1, 'Operación Alud Blanco', '2023-12-05', 2, 'Pendiente', 'Rescate en montaña'),
(2, 'Operación Arena Roja',  '2024-01-10', 3, 'Pendiente', 'Asegurar pozo petrolífero');

-- 7. ASIGNACIONES HISTÓRICAS (misiones 1 y 2, aún 'Pendiente' en este punto)
-- Se deshabilita solo el trigger de disponibilidad para poder insertar datos
-- históricos sin que el estado previo del soldado bloquee la carga inicial.
ALTER TABLE enviar_soldado_mision DISABLE TRIGGER trg_validar_asignacion_mision;
ALTER TABLE enviar_soldado_mision DISABLE TRIGGER trg_soldado_no_disponible;

INSERT INTO enviar_soldado_mision (id_soldado, id_mision, fecha_envio) VALUES
(1001, 1, '2023-12-04'),
(101,  1, '2023-12-04');

ALTER TABLE enviar_soldado_mision ENABLE TRIGGER trg_validar_asignacion_mision;
ALTER TABLE enviar_soldado_mision ENABLE TRIGGER trg_soldado_no_disponible;

-- 8. INFORMES (finalizan las misiones históricas automáticamente via trigger)
-- Al insertar el informe:
--   trg_validar_resultado_informe  → valida el campo resultado
--   trg_finalizar_mision_con_informe → actualiza mision.estado='Finalizada'
--   trg_restaurar_disponibilidad_fin_mision → libera a los soldados asignados
INSERT INTO informe (id_mision, descripcion, resultado, danos, bajas, fecha_cierre) VALUES
(1, 'Misión crítica bajo tormenta de nieve. Se rescató al civil pero perdimos equipo térmico.', 'Exito', 5, 0, '2023-12-07'),
(2, 'Enfrentamiento en el sector B. Objetivo asegurado tras 12h de combate.', 'Exito', 15, 2, '2024-01-15');

-- 9. ASIGNACIONES ACTIVAS (misión 100, triggers habilitados)
-- trg_validar_asignacion_mision comprobará disponibilidad y estado.
-- trg_soldado_no_disponible marcará a los soldados como no disponibles.
INSERT INTO enviar_soldado_mision (id_soldado, id_mision, fecha_envio) VALUES
(102, 100, '2024-05-14'),
(201, 100, '2024-05-14');

-- 10. EQUIPAMIENTO ASIGNADO A SOLDADOS
INSERT INTO asignacion_equipamiento_soldado (id_soldado, id_equipamiento, fecha_entrega, fecha_devolucion) VALUES
(101,  1, '2024-01-01', NULL),
(102,  2, '2024-01-01', NULL),
(1001, 3, '2024-05-10', NULL);

-- 11. ASIGNACIÓN MÉDICO → SOLDADO
-- trg_limite_soldados_medico garantiza máximo 3 soldados por médico.
INSERT INTO asignar_medico_soldado (id_medico, id_soldado) VALUES
(1, 101),
(1, 1001),
(2, 201),
(3, 301);

-- ==========================================================
-- FIN DEL SCRIPT DE DATOS
-- ==========================================================