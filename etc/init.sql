DROP TABLE IF EXISTS material CASCADE;
DROP TABLE IF EXISTS client CASCADE;
DROP TABLE IF EXISTS printer CASCADE;
DROP TABLE IF EXISTS machine CASCADE;
DROP TABLE IF EXISTS worker CASCADE;
DROP TABLE IF EXISTS task CASCADE;
DROP TABLE IF EXISTS event CASCADE;
DROP TABLE IF EXISTS log CASCADE;
DROP TABLE IF EXISTS production CASCADE;
DROP TABLE IF EXISTS survey CASCADE;


CREATE TABLE material
(
  id SERIAL,
  "name" character varying(200),
  CONSTRAINT pkey_material PRIMARY KEY (id)
);

CREATE TABLE client
(
  id SERIAL,
  "name" character varying(100),
  CONSTRAINT pkey_client PRIMARY KEY (id)
);

CREATE TABLE printer
(
  id SERIAL,
  "name" character varying(100),
  ip character varying(15),
  CONSTRAINT pkey_printer PRIMARY KEY (id)
);

CREATE TABLE machine
(
  id SERIAL,
  "type" smallint,
  "name" character varying(100),
  ip character varying(15),
  id_printer int,
  CONSTRAINT pkey_machine PRIMARY KEY (id)
);

CREATE TABLE worker
(
  id SERIAL,
  id_internal int NOT NULL UNIQUE,
  "name" character varying(100),
  pin character varying(4),
  machines integer[],
  CONSTRAINT pkey_worker PRIMARY KEY (id)
);

CREATE TABLE task
(
    id SERIAL,
    id_client int,
    id_material int,
    id_machine int,
    quantity int,
    remains int,
    circulacions int,
    status smallint,
    product text,
    note text,
    dt timestamp,
    CONSTRAINT pkey_task PRIMARY KEY (id)
);

CREATE TABLE event
(
    id smallint NOT NULL UNIQUE,
    "name" character varying(200),
    CONSTRAINT pkey_event PRIMARY KEY (id)
);


CREATE TABLE log
(
    id SERIAL,
    id_event int,
    id_worker int,
    id_machine int,
    id_extra int,
    dt timestamp,
    "desc" character varying(200),
    CONSTRAINT pkey_log PRIMARY KEY (id)
);


CREATE TABLE production
(
    id SERIAL,
    id_task int,
    waste_in float,
    waste_out float,
    waste_recycled float,
    quantity_in float,
    quantity_out float,
    circulacion int,
    CONSTRAINT pkey_production PRIMARY KEY (id)
);

CREATE TABLE survey
(
    id SERIAL,
    machine_type smallint,
    phase int,
    optional boolean,
    "desc" character varying(150),
    CONSTRAINT pkey_survey PRIMARY KEY (id)
);
