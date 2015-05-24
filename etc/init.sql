DROP TABLE IF EXISTS provider CASCADE;
DROP TABLE IF EXISTS material CASCADE;
DROP TABLE IF EXISTS machine CASCADE;
DROP TABLE IF EXISTS worker CASCADE;
DROP TABLE IF EXISTS event CASCADE;
DROP TABLE IF EXISTS log CASCADE;
DROP TABLE IF EXISTS task CASCADE;
DROP TABLE IF EXISTS production CASCADE;
DROP TABLE IF EXISTS survey CASCADE;

CREATE TABLE provider
(
  id int NOT NULL UNIQUE,
  "name" character varying(100),
  CONSTRAINT pkey_provider PRIMARY KEY (id)
);

CREATE TABLE material
(
  id int NOT NULL UNIQUE,
  "name" character varying(200),
  batches smallint,
  CONSTRAINT pkey_material PRIMARY KEY (id)
);

CREATE TABLE machine
(
  id int NOT NULL UNIQUE,
  "type" smallint,
  "name" character varying(100),
  ip character varying(15),
  CONSTRAINT pkey_machine PRIMARY KEY (id)
);

CREATE TABLE worker
(
  id int NOT NULL UNIQUE,
  id_internal int NOT NULL UNIQUE,
  "name" character varying(100),
  pin character varying(4),
  CONSTRAINT pkey_worker PRIMARY KEY (id)
);

CREATE TABLE event
(
    id smallint NOT NULL UNIQUE,
    "name" character varying(200),
    CONSTRAINT pkey_event PRIMARY KEY (id)
);


CREATE TABLE log
(
    id int NOT NULL UNIQUE,
    id_event int,
    id_worker int,
    id_machine int,
    id_extra int,
    dt timestamp,
    "desc" character varying(200),
    CONSTRAINT pkey_log PRIMARY KEY (id)
);

CREATE TABLE task
(
    id int NOT NULL UNIQUE,
    id_provider int,
    id_machine int,
    quantity float,
    circulacions int,
    status smallint,
    "desc" text,
    CONSTRAINT pkey_task PRIMARY KEY (id)
);

CREATE TABLE production
(
    id int NOT NULL UNIQUE,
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
    id int NOT NULL UNIQUE,
    id_machine int,
    phase int,
    optional boolean,
    "desc" character varying(150),
    CONSTRAINT pkey_survey PRIMARY KEY (id)
);
