
--------------------------------------------------------------------
INSERT INTO delitos VALUES
(1,'Robo','Patrimonial'),
(2,'Asesinato','Violento'),
(3,'Secuestro','Violento'),
(4,'Fraude','Económico'),
(5,'Vandalismo','Patrimonial'),
(6,'Amenazas','Violento'),
(7,'Cibercrimen','Tecnológico'),
(8,'Allanamiento','Patrimonial'),
(9,'Tráfico drogas','Organizado'),
(10,'Estafa','Económico');


INSERT INTO policias VALUES
('11111111A','Carlos','1001','Gómez','Santos','1975-02-10','2000-04-15',3200.50,NULL),
('22222222B','María','1002','López','Fernández','1980-06-22','2005-09-17',3100.00,NULL),
('33333333C','Javier','1003','Pérez','Ruiz','1985-11-05','2010-03-10',2950.75,'11111111A'),
('44444444D','Lucía','1004','Sánchez','Iglesias','1990-01-15','2012-06-19',2890.40,'22222222B'),
('55555555E','Andrés','1005','Martín','Vázquez','1978-09-09','2001-12-01',3300.10,'11111111A'),
('66666666F','Paula','1006','Díaz','Castro','1992-08-30','2015-05-12',2700.50,'22222222B'),
('77777777G','Jorge','1007','Romero','Núñez','1988-03-12','2014-11-23',2800.00,'33333333C'),
('88888888H','Sara','1008','Molina','Prieto','1993-07-01','2018-02-14',2600.20,'33333333C');


INSERT INTO casos VALUES
(101,'Madrid'),
(102,'Barcelona'),
(103,'Valencia'),
(104,'Sevilla'),
(105,'Bilbao'),
(106,'Zaragoza'),
(107,'Málaga'),
(108,'Murcia'),
(109,'A Coruña'),
(110,'Vigo'),
(111,'Salamanca'),
(112,'Cádiz'),
(113,'Granada'),
(114,'Toledo'),
(115,'Santander'),
(116,'Oviedo'),
(117,'Pamplona'),
(118,'Logroño'),
(119,'Badajoz'),
(120,'León');


INSERT INTO secretarios VALUES
('99999999A',200,'Elena','Rey','Campos','1982-03-11','2010-05-20',2300.40),
('88888888B',201,'Manuel','Gil','Domínguez','1979-10-02','2008-01-15',2400.00),
('77777777C',202,'Beatriz','Arce','Rivas','1990-12-28','2016-03-07',2200.60),
('66666666D',203,'Raúl','Paz','García','1985-04-19','2012-11-09',2250.30);


INSERT INTO sospechosos VALUES
('12345678A','Luis','Martínez','Soto','1990-01-05'),
('23456789B','Ana','García','Lago','1985-11-22'),
('34567890C','Pedro','Lamas','Solís','1978-04-17'),
('45678901D','Sofía','Nadal','Pérez','1993-06-09'),
('56789012E','Hugo','Cano','Morales','1989-12-12'),
('67890123F','Laura','Blanco','Vera','2000-07-18'),
('78901234G','Marcos','Iglesias','López','1995-09-26'),
('89012345H','Clara','Vidal','Serrano','1998-03-14'),
('90123456J','Iván','Santos','Otero','1981-05-30'),
('01234567K','Julia','Campos','Rubio','1987-08-25');


INSERT INTO gestionar VALUES
(101,'11111111A'),(101,'33333333C'),
(102,'22222222B'),(102,'44444444D'),
(103,'33333333C'),
(104,'55555555E'),
(105,'66666666F'),(105,'77777777G'),
(106,'11111111A'),
(107,'22222222B'),(107,'88888888H'),
(108,'44444444D'),
(109,'55555555E'),
(110,'66666666F'),
(111,'77777777G'),
(112,'88888888H'),
(113,'11111111A'),
(114,'22222222B'),
(115,'33333333C'),
(116,'44444444D'),
(117,'55555555E'),
(118,'66666666F'),
(119,'77777777G'),
(120,'88888888H');


INSERT INTO interrogar VALUES
('2025-01-05','11111111A','El sospechoso mostró nerviosismo.',101,'12345678A'),
('2025-01-06','33333333C','No aporta coartada válida.',101,'12345678A'),
('2025-02-10','22222222B','La sospechosa cooperó plenamente.',102,'23456789B'),
('2025-02-11','44444444D','Incongruencias en el testimonio.',102,'23456789B'),
('2025-03-01','33333333C','Se contradice varias veces.',103,'34567890C'),
('2025-03-02','44444444D','Afirma estar lejos del lugar.',108,'45678901D'),
('2025-03-15','55555555E','Testimonio frío y distante.',109,'56789012E'),
('2025-04-01','66666666F','Reconoce conocer a la víctima.',110,'67890123F'),
('2025-04-02','77777777G','Muestra evasivas.',111,'78901234G'),
('2025-04-03','88888888H','Niega participación.',112,'89012345H'),
('2025-04-04','11111111A','Admite haber discutido con la víctima.',113,'90123456J'),
('2025-04-05','22222222B','Declara no recordar.',114,'01234567K'),
('2025-04-06','33333333C','Testimonio inconcluso.',115,'23456789B'),
('2025-04-07','44444444D','Muestra contradicciones.',116,'34567890C'),
('2025-04-08','55555555E','Evita responder varias preguntas.',117,'45678901D'),
('2025-04-09','66666666F','Coopera sin problemas.',118,'56789012E'),
('2025-04-10','77777777G','Aporta coartada sólida.',119,'67890123F'),
('2025-04-11','88888888H','Testimonio dudoso.',120,'78901234G');


INSERT INTO pruebasCaso VALUES
(101,'Huella dactilar en arma'),
(101,'Zapatos con barro'),
(102,'Cámara de seguridad'),
(102,'Factura falsificada'),
(103,'ADN en escena'),
(104,'Testigos presenciales'),
(105,'Maletín con dinero'),
(106,'Correo electrónico sospechoso'),
(107,'Vídeos del lugar'),
(108,'Llamadas telefónicas'),
(109,'Arma encontrada'),
(110,'Documento falso'),
(111,'Vehículo abandonado'),
(112,'Grabación sonora'),
(113,'Mancha de sangre'),
(114,'Llave encontrada'),
(115,'Huella en cristal'),
(116,'Telegramas en móvil'),
(117,'Cuchillo con ADN'),
(118,'Ropa rasgada'),
(119,'Restos biológicos'),
(120,'Papeles quemados');


INSERT INTO serCulpable VALUES
(101,'12345678A'),
(102,'23456789B'),
(103,'34567890C'),
(105,'56789012E'),
(109,'89012345H'),
(113,'90123456J'),
(117,'45678901D');


INSERT INTO victimasCasos VALUES
(101,'Alberto Pérez'),
(102,'Marta Domínguez'),
(103,'Julián Vivas'),
(104,'Ana Torres'),
(105,'Carlos Rey'),
(106,'Inés López'),
(107,'Laura Gómez'),
(108,'Héctor García'),
(109,'Manuel Díaz'),
(110,'Cristina Vela'),
(111,'Bea Ramos'),
(112,'Sergio Campos'),
(113,'Pablo Álvarez'),
(114,'Carmen Soria'),
(115,'Gonzalo Lago'),
(116,'Tomás Varela'),
(117,'Pedro Lamas'),
(118,'Helena Font'),
(119,'Clara Vidal'),
(120,'Óscar Montes');


INSERT INTO denuncias VALUES
(1,101,'99999999A','2025-01-02','Raquel Mota','Denuncia por robo en domicilio.'),
(2,102,'88888888B','2025-02-05','Mario Ruiz','Fraude bancario detectado.'),
(3,103,'77777777C','2025-03-03','Lucía Pérez','Agresión sufrida en el parque.'),
(4,107,'99999999A','2025-03-29','Ana Lago','Amenazas recibidas por teléfono.'),
(5,109,'66666666D','2025-04-10','Patricia Ruy','Hallazgo de arma sospechosa.'),
(6,113,'88888888B','2025-04-15','Santiago Moya','Aparece cuerpo en un descampado.');


INSERT INTO asociar VALUES
(101,1),(101,8),
(102,4),(102,10),
(103,2),
(104,5),
(105,4),(105,9),
(106,7),
(107,6),
(108,3),
(109,2),
(110,10),
(111,1),
(112,6),
(113,2),
(114,1),
(115,7),
(116,5),
(117,2),
(118,8),
(119,6),
(120,4);


INSERT INTO serSospechoso VALUES
(101,'12345678A'),
(102,'23456789B'),
(103,'34567890C'),
(104,'45678901D'),
(105,'56789012E'),
(106,'67890123F'),
(107,'78901234G'),
(108,'89012345H'),
(109,'90123456J'),
(110,'01234567K'),
(111,'78901234G'),
(112,'23456789B'),
(113,'67890123F'),
(114,'89012345H'),
(115,'34567890C'),
(116,'12345678A'),
(117,'45678901D'),
(118,'56789012E'),
(119,'78901234G'),
(120,'01234567K');