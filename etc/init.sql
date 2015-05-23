DROP TABLE IF EXISTS provider CASCADE;
DROP TABLE IF EXISTS material CASCADE;
DROP TABLE IF EXISTS machine CASCADE;
DROP TABLE IF EXISTS worker CASCADE;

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
  "name" character varying(100),
  CONSTRAINT pkey_machine PRIMARY KEY (id)
);

CREATE TABLE worker
(
  id int NOT NULL UNIQUE,
  "name" character varying(100),
  CONSTRAINT pkey_worker PRIMARY KEY (id)
);
