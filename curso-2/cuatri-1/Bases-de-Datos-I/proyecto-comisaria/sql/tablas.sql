create table delitos (
	codigo integer primary key,
	nombre varchar(20),
	tipo varchar(20)
);


create table policias (
	dni char(9) primary key,
	nombre varchar(50),
	numero integer unique,
	apellido1 varchar(50),
	apellido2 varchar(50),
	fechaNacimiento date,
	fechaContratacion date,
	sueldo decimal(10,2),
	comandante char(9),
	foreign key (comandante) references policias (dni)
);


create table casos(
	numero integer primary key,
	lugar varchar(50)
);


create table secretarios (
	dni char(9) primary key,
	placa int unique,
	nombre varchar(50),
	apellido1 varchar(50),
	apellido2 varchar(50),
	fechaNacimiento date,
	fechaContratacion date,
	sueldo decimal(10,2)
);


create table sospechosos(
	dni char(9) primary key,
	nombre varchar(50),
	apellido1 varchar(50),
	apellido2 varchar(50),
	fechaNacimiento date	
);


create table gestionar (
	numeroCaso int,
	dniPolicia char (9),
	primary key (numeroCaso, dniPolicia),
	foreign key (numeroCaso) references casos(numero),
	foreign key (dniPolicia) references policias(dni)
);


create table interrogar (
	fecha date,
	dniPolicia char(9),
	testimonio text,
	numeroCaso integer,
	dniSospechoso char(9),
	primary key (fecha, dniPolicia, numeroCaso, dniSospechoso),
	foreign key (dniPolicia) references policias (dni),
	foreign key (numeroCaso) references casos (numero),
	foreign key (dniSospechoso) references sospechosos (dni)
);


create table pruebasCaso(
	caso integer,
	prueba text,
	primary key(caso,prueba),
	foreign key (caso) references casos (numero)
);


create table serCulpable (
	numeroCaso integer,
	dniCulpable char (9),
	primary key (numeroCaso, dniCulpable),
	foreign key (numeroCaso) references casos(numero),
	foreign key (dniCulpable) references sospechosos(dni)
);


create table victimasCasos (
	caso integer,
	victima varchar(50),
	primary key (caso, victima),
	foreign key (caso) references casos(numero)
);


create table denuncias(
	numDenuncia integer primary key,
	numeroCaso integer,
	dniSecretario char(9),
	fecha date,
	denunciante varchar(50),
	descripcion text,
	foreign key (numeroCaso) references casos(numero),
	foreign key (dniSecretario) references secretarios(dni)
);


create table asociar(
	numeroCaso integer,
	codigoDelito integer,
	primary key (numeroCaso, codigoDelito),
	foreign key (numeroCaso) references casos(numero),
	foreign key (codigoDelito) references delitos(codigo)
);


create table serSospechoso(
	numeroCaso integer,
	dniSospechoso char(9),
    primary key (numeroCaso, dniSospechoso),
    foreign key (numeroCaso) references casos(numero),
    foreign key (dniSospechoso) references sospechosos(dni)
);

