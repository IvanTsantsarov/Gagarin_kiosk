/* 
DROP TABLE IF EXISTS headoffice CASCADE;
DROP TABLE IF EXISTS department CASCADE;
DROP TABLE IF EXISTS work_station CASCADE;
DROP TABLE IF EXISTS privilege CASCADE;
DROP TABLE IF EXISTS group_privilege CASCADE;
DROP TABLE IF EXISTS relation_group_privilege CASCADE;
DROP TABLE IF EXISTS "user" CASCADE;
*/

CREATE TABLE headoffice (
    id integer PRIMARY KEY NOT NULL,
    name varchar(45)
);

CREATE TABLE department (
    id integer PRIMARY KEY NOT NULL,
    parent_id integer,
    headoffice_id integer,
    mandant_id integer,
    name varchar(45),
    description varchar(100),
    is_machine smallint,
    CONSTRAINT fk_headoffice FOREIGN KEY (headoffice_id)
      REFERENCES headoffice (id) MATCH SIMPLE
      ON UPDATE NO ACTION ON DELETE RESTRICT
);

CREATE TABLE work_station_state
(
  id smallint PRIMARY KEY NOT NULL,
  name varchar(50)
);

CREATE TABLE work_station
(
  id serial PRIMARY KEY NOT NULL,
  department_id integer,
  name character varying(45),
  description text,
  is_controller boolean NOT NULL DEFAULT true,
  ip character varying(15),
  is_active boolean NOT NULL DEFAULT false,
  is_virtual boolean NOT NULL DEFAULT false,
  state smallint DEFAULT 1,
  username varchar(20) DEFAULT 'default',
  userpass varchar(20) DEFAULT 'default',
  work_plan_file varchar(20),
  log_dir varchar(50) DEFAULT '/at0/log/Trend/',
  count_quantity boolean NOT NULL DEFAULT false,
  CONSTRAINT fk_department FOREIGN KEY (department_id)
      REFERENCES department (id) MATCH SIMPLE
      ON UPDATE NO ACTION ON DELETE RESTRICT,
  CONSTRAINT fk_state FOREIGN KEY (state)
      REFERENCES work_station_state (id) MATCH SIMPLE
      ON UPDATE NO ACTION ON DELETE RESTRICT
);


CREATE TABLE privilege (
    id integer PRIMARY KEY NOT NULL,
    name varchar(45)
);

CREATE TABLE group_privilege (
    id integer PRIMARY KEY NOT NULL,
    name varchar(30),
    description text
);

CREATE TABLE relation_group_privilege (
    id serial PRIMARY KEY NOT NULL,
    privilege_id integer,
    group_privilege_id integer,
    CONSTRAINT fk_privilege FOREIGN KEY (privilege_id)
      REFERENCES privilege (id) MATCH SIMPLE
      ON UPDATE NO ACTION ON DELETE RESTRICT,
    CONSTRAINT fk_group_privilege FOREIGN KEY (group_privilege_id)
      REFERENCES group_privilege (id) MATCH SIMPLE
      ON UPDATE NO ACTION ON DELETE RESTRICT
);


CREATE TABLE "user" (
    id serial PRIMARY KEY NOT NULL,
    work_station_id integer,
    group_privilege_id integer,
    status_active smallint DEFAULT 1,
    user_login varchar(45),
    user_pass varchar(45),
    user_fname varchar(45),
    user_mname varchar(45),
    user_lname varchar(45),
    email1 varchar(60),
    phone1 varchar(18),
    email2 varchar(60),
    phone2 varchar(18),
    user_notes text,
    "position" varchar(200),
    headoffice_id integer,
    department_id integer,
    CONSTRAINT fk_work_station FOREIGN KEY (work_station_id)
      REFERENCES work_station (id) MATCH SIMPLE
      ON UPDATE NO ACTION ON DELETE RESTRICT,
    CONSTRAINT fk_relation_group_privilege FOREIGN KEY (group_privilege_id)
      REFERENCES relation_group_privilege (id) MATCH SIMPLE
      ON UPDATE NO ACTION ON DELETE RESTRICT
);

CREATE TABLE idle_code
(
  id integer PRIMARY KEY NOT NULL,
  workshop integer,
  code varchar(4),
  name varchar(255),
  type varchar(50),
  internal varchar(50),
  "position" integer NOT NULL DEFAULT (-1)
);


INSERT INTO headoffice(id, name) VALUES(1 , 'Производствена Дирекция');
INSERT INTO headoffice(id, name) VALUES(2 , 'ИТ');
INSERT INTO headoffice(id, name) VALUES(4 , 'ДМТ');
INSERT INTO headoffice(id, name) VALUES(5 , 'Гл.изпълн.директор');
INSERT INTO headoffice(id, name) VALUES(7 , 'Дирекция Качество');
INSERT INTO headoffice(id, name) VALUES(8 , 'Тихерт ЕАД');
INSERT INTO headoffice(id, name) VALUES(9, 'Дирекция Верига за доставки');
INSERT INTO headoffice(id, name) VALUES(10, 'Финансова Дирекция');
INSERT INTO headoffice(id, name) VALUES(12, 'ЧР и АД');
INSERT INTO headoffice(id, name) VALUES(13, 'Дъщерни дружества');



INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(2, 1	, 'Лакиране и Литография', 'Лакиране и Литография', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(3, 1	, 'СП', 'СП', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(6, 1	, 'Ролинзи', 'Ролинзи', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(11, 2	, 'ИТ', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(12, 1	, 'Малки капачки', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(14, 1	, 'Комплектация', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(16, 4	, 'Дизайн и предп.подг.', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(18, 9	, 'Склад Материали', 'Склад Материали', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(19, 9	, 'Експедиция', 'Експедиция', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(20, 9	, 'Управление-ДУВД', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(21, 4	, 'Управление ДМТ', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(23, 5	, 'Гл.изпълн.директор ', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(26, 10	, 'Управление -ДФ', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(30, 7	, 'Качество', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(33, 8	, 'Конструктивен', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(36, 12	, 'Управление-ЧР', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(38, 1	, 'Планиране', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(39, 1	, 'Автоматизация', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(41, 1	, 'Конструктори-ОГМ', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(42, 1	, 'Главен механик', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(43, 1	, 'Главен технолог', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(44, 1	, 'Пластмаси', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(46, 1	, 'Преси ', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(48, 1	, 'Обслужващи дейности', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(49, 1	, 'Управление на ДП', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(52, 1	, 'Главен инженер,предприятие', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(53, 1	, 'подразбиране', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(54, 13	, 'herti.co.uk', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(55, 1	, 'Технолози', '', 0);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(56, 1	, 'цех Лакиране и Литография', '', 1);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(57, 1	, 'цех страничен печат (СП)', '', 1);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(58, 1	, 'цех ролинзи', '', 1);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(59, 1	, 'цех Пресов (ДК МК) ', '', 1);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(60, 1	, 'цех Пластмасово п-во ', '', 1);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(61, 1	, 'цех Сортиране', '', 1);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(62, 4	, 'ДМТ', '', 1);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(63, 9	, 'Склад Материали', '', 1);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(64, 9	, 'Скалад Експедиция', '', 1);
INSERT INTO department(id, headoffice_id, name, description, is_machine) VALUES(65, 7	, 'Развойна дейност', '', 0);


INSERT INTO work_station_state VALUES(1, 'Подготовка');
INSERT INTO work_station_state VALUES(2, 'Програмиране контролер');
INSERT INTO work_station_state VALUES(3, 'Верификация');
INSERT INTO work_station_state VALUES(4, 'Заключен');

INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('1001', 3, 'Линия 1 (1001: Лакиране и Литография)', 'Лакиране и Литография Линия', TRUE, '192.168.3.180', TRUE, FALSE,1, 'default', 'default', 'ds1001.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('1002', 56, 'Линия 2 (1002:Лакиране и Литография)', 'Лакиране и Литография Линия 2', TRUE, '192.168.3.182', TRUE, FALSE,4, 'default', 'default', 'ds1002.csv', '/at0/log/Trend/', TRUE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('1003', 56, 'Линия 3 (1003: Лакиране и Литография)', 'Лакиране и Литография Линия 3', TRUE, '192.168.3.184', TRUE, FALSE,4, 'default', 'default', 'ds1003.csv', '/at0/log/Trend/', TRUE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2001', 59, 'Малки капачки Линия 1', '', TRUE, '192.168.3.186', FALSE, FALSE,1, 'default', 'default', 'ds2001.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2002', 59, 'Малки капачки Линия 2', '', TRUE, '192.168.3.188', FALSE, FALSE,1, 'default', 'default', 'ds2002.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2003', 59, 'Малки капачки Линия 3', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds2003.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2004', 59, 'Малки капачки сакми', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds2004.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2005', 59, 'Малки капачки челен релеф', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds2005.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2006', 59, 'Малки капачки сряз', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds2006.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2007', 59, 'Малки капачки Успокоител', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds2007.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2008', 59, 'Малки капачки Лайнинг 43х24', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds2008.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2200', 64, 'Експедиция', 'Експедиция', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds2200.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2501', 59, 'Малки капачки Алкоцел', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds2501.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2601', 59, 'Малки капачки Студен поасон 28х15.4', '', TRUE, '192.168.3.177', FALSE, FALSE,1, 'default', 'default', 'ds2601.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2602', 59, 'Малки капачки Студен поасон ДК', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds2602.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2603', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds2603.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('2604', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds2604.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3001', 59, 'Преси ДК Преса 3', '', TRUE, '192.168.3.190', FALSE, FALSE,1, 'default', 'default', 'ds3001.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3002', 59, 'Преси ДК Преса 7', '', TRUE, '192.168.3.192', FALSE, FALSE,1, 'default', 'default', 'ds3002.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3003', 59, 'Преси ДК Преса 1', '', TRUE, '192.168.3.194', FALSE, FALSE,1, 'default', 'default', 'ds3003.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3004', 59, 'Преси ДК Преса 2', '', TRUE, '192.168.3.196', FALSE, FALSE,1, 'default', 'default', 'ds3004.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3005', 59, 'Преси ДК Преса 6', '', TRUE, '192.168.3.198', FALSE, FALSE,1, 'default', 'default', 'ds3005.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3006', 59, 'Преси ДК Преса 8', '', TRUE, '192.168.3.202', FALSE, FALSE,1, 'default', 'default', 'ds3006.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3007', 59, 'Преси ДК Преса ротационна', '', TRUE, '192.168.3.200', FALSE, FALSE,1, 'default', 'default', 'ds3007.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3008', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds3008.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3009', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds3009.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3010', 23, '----', '', TRUE, '192.168.3.204', FALSE, FALSE,1, 'default', 'default', 'ds3010.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3011', 23, '----', '', TRUE, '192.168.3.208', FALSE, FALSE,1, 'default', 'default', 'ds3011.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3012', 23, '----', '', TRUE, '192.168.3.210', FALSE, FALSE,1, 'default', 'default', 'ds3012.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3015', 23, '----', '', TRUE, '192.168.3.212', FALSE, FALSE,1, 'default', 'default', 'ds3015.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3016', 23, '----', '', TRUE, '192.168.3.214', FALSE, FALSE,1, 'default', 'default', 'ds3016.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3017', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds3017.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('3018', 23, '----', '', TRUE, '192.168.3.221', FALSE, FALSE,1, 'default', 'default', 'ds3018.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('4001', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds4001.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('4002', 57, 'Вифаг (4002:СП)', 'Вифаг', TRUE, '192.168.3.223', FALSE, FALSE,1, 'default', 'default', 'ds4002.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('4003', 57, 'Монтоли (4003:Монтоли)', 'Монтоли', TRUE, '192.168.3.225', FALSE, FALSE,1, 'default', 'default', 'ds4003.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('4004', 57, ' Мал (4004:СП)', 'Мал', TRUE, '192.168.3.227', FALSE, FALSE,1, 'default', 'default', 'ds4004.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('4005', 57, 'Хинтер 1(4005:СП)', 'Хинтер 1', TRUE, '192.168.3.229', FALSE, FALSE,1, 'default', 'default', 'ds4005.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('4006', 57, 'Хинтер 2 (4006:СП)', 'Хинтер 2', TRUE, '192.168.3.231', FALSE, FALSE,1, 'default', 'default', 'ds4006.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('4007', 3, 'Kalf', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds4007.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('4008', 57, 'Калф (4008:СП)', 'Калф', TRUE, '192.168.3.233', FALSE, FALSE,1, 'default', 'default', 'ds4008.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('4009', 57, 'Сушилня (4009:СП)', 'Сушилня', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds4009.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('4010', 57, 'Тампонен печат (4010:СП)', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds4010.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5001', 58, 'Ролинг 1 (5001:Ролинзи)', '', TRUE, '192.168.3.235', FALSE, FALSE,1, 'default', 'default', 'ds5001.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5002', 58, 'Ролинг 2 (5002:Ролинзи)', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds5002.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5003', 58, 'Ролинг 4  (5003:Ролинзи)', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds5003.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5004', 58, 'Ролинг 5  (5004:Ролинзи)', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds5004.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5005', 58, 'Ролинг 6 (5005:Ролинзи)', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds5005.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5006', 58, 'Ролинг 7 (5006:Ролинзи)', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds5006.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5007', 58, 'МФЛ  (5007:Ролинзи)', '', TRUE, '192.168.3.172', FALSE, FALSE,1, 'default', 'default', 'ds5007.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5008', 58, 'Бертване  (5008:Ролинзи)', '', TRUE, '192.168.3.174', FALSE, FALSE,1, 'default', 'default', 'ds5008.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5009', 58, 'МПДУ  (5009:Ролинзи)', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds5009.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5010', 58, 'Емб1  (5010:Ролинзи)', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds5010.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5011', 58, 'Емб2  (5011:Ролинзи)', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds5011.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5012', 58, 'МТП  (5012:Ролинзи)', '', TRUE, '192.168.3.238', FALSE, FALSE,1, 'default', 'default', 'ds5012.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5013', 58, 'Винстар Смарт (5013:Ролинзи)', 'Винстар Смарт', TRUE, '192.168.3.179', FALSE, FALSE,1, 'default', 'default', 'ds5013.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5014', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds5014.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5015', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds5015.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('5601', 6, 'PMH 120', 'Машина за Винстар Смарт- за PVC free уплътнител', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds5601.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6001', 60, 'Пластмаси машини КМ 120-1', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6001.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6002', 60, 'Пластмаси машини КМ 130-2', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6002.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6003', 60, 'Пластмаси машини КМ 130-3', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6003.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6004', 60, 'Пластмаси машини КМ 130-4', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6004.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6005', 60, 'Пластмаси машини КМ 130-5', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6005.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6006', 2, 'Пластмаси машини Engel 80', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6006.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6007', 60, 'Пластмаси машини Engel 150-1', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6007.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6008', 60, 'Пластмаси машини Engel 150-2', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6008.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6009', 60, 'Пластмаси машини Engel 150-3', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6009.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6010', 60, 'Пластмаси машини Engel 100-1', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6010.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6011', 60, 'Пластмаси машини Engel 100-2', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6011.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6012', 60, 'Пластмаси машини Engel 175', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6012.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6013', 60, 'Пластмаси машини Engel 250', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6013.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6014', 60, 'Пластмаси машини FM 175', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6014.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6015', 60, 'Пластмаси машини Demag 125', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6015.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6016', 60, 'Пластмаси машини Meiki 70-1', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6016.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6017', 60, 'Пластмаси машини Meiki 70-3', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6017.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6018', 60, 'Пластмаси машини Arburg 700', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6018.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6019', 60, 'Пластмаси машини Boy 30', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6019.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6020', 60, 'Капсулна машина', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6020.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6021', 60, 'Лайнинг за набиване на алкоцел', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6021.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6022', 60, 'Пластмаси машини Demag 150', 'Пластмаси машини Demag 150', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6022.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6024', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6024.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6025', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6025.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6501', 60, 'Пластмаси комплектация Машина за зехтин', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6501.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6502', 60, 'Пласт. компл.маш. за дозатор Д-30 и Д-31', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6502.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6503', 60, 'Пласт. компл.маш. за дозатор Д-28', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6503.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6504', 60, 'Пласт. комплект. р.сглоб. дозатор Д-28', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6504.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6505', 60, 'Пластмаси комплектация Сириус лепене/капак', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6505.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6507', 60, 'Пластмаси комплектация Сириус резбово', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6507.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6508', 60, 'Пластмаси комплектация Сириус бертване', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6508.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6509', 60, 'Пластмаси комплектация Астра външно тяло', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6509.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6510', 60, 'Пласт. комплектация Астра резбово тяло', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6510.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6511', 60, 'Пластмаси комплектация Астра лепене', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6511.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6512', 60, 'Пласт. комплектация Ареон преден панел', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6512.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6513', 60, 'Пласт. комплектация Ареон среден панел', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6513.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6514', 60, 'Пластмаси комплектация Ареон плъзгач', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6514.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6515', 60, 'р. сглобяване дозатор Д-30 и Д-31', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6515.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6516', 60, 'Пластмаси комплектация Сириус уплътнител', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6516.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6517', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6517.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('6518', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds6518.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('8001', 61, 'Балирпреса', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds8001.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('9001', 61, 'Сортиране АЛ', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds9001.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('9002', 61, 'Сортиране МК', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds9002.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('9003', 61, 'Сортиране ДК', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds9003.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('9004', 61, 'Сортиране КК', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds9004.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('9005', 61, 'Сортиране ПК', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds9005.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('9006', 61, 'Ръчни операции', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds9006.csv', '/at0/log/Trend/', FALSE);
INSERT INTO work_station(id, department_id, name, description, is_controller, ip, is_active, is_virtual, state, username, userpass, work_plan_file, log_dir, count_quantity) VALUES('9900', 23, '----', '', FALSE, '', FALSE, FALSE,1, 'default', 'default', 'ds9900.csv', '/at0/log/Trend/', FALSE);


INSERT INTO privilege(id, name) VALUES(1, 'Мониторинг');
INSERT INTO privilege(id, name) VALUES(2, 'Импорт SAP');
INSERT INTO privilege(id, name) VALUES(3, 'Експорт SAP');
INSERT INTO privilege(id, name) VALUES(4, 'Администратор');
INSERT INTO privilege(id, name) VALUES(5,  'Склад');
INSERT INTO privilege(id, name) VALUES(6, 'Право обработка графици');
INSERT INTO privilege(id, name) VALUES(7, 'Право печат на междинни етикети');
INSERT INTO privilege(id, name) VALUES(8, 'Право печат на етикети за клиента');

INSERT INTO group_privilege(id, name, description) VALUES(1, 'Мониторинг', 'Модул мониторинг');
INSERT INTO group_privilege(id, name, description) VALUES(2, 'Админ', 'Админ');
INSERT INTO group_privilege(id, name, description) VALUES(7, 'Склад', 'Склад');

INSERT INTO relation_group_privilege(privilege_id, group_privilege_id) VALUES(1, 1);
INSERT INTO relation_group_privilege(privilege_id, group_privilege_id) VALUES(1, 2);
INSERT INTO relation_group_privilege(privilege_id, group_privilege_id) VALUES(2, 2);
INSERT INTO relation_group_privilege(privilege_id, group_privilege_id) VALUES(3, 2);
INSERT INTO relation_group_privilege(privilege_id, group_privilege_id) VALUES(4, 2);
INSERT INTO relation_group_privilege(privilege_id, group_privilege_id) VALUES(5, 2);
INSERT INTO relation_group_privilege(privilege_id, group_privilege_id) VALUES(6, 2);
INSERT INTO relation_group_privilege(privilege_id, group_privilege_id) VALUES(7, 2);
INSERT INTO relation_group_privilege(privilege_id, group_privilege_id) VALUES(8, 2);
INSERT INTO relation_group_privilege(privilege_id, group_privilege_id) VALUES(1, 7);
INSERT INTO relation_group_privilege(privilege_id, group_privilege_id) VALUES(5, 7);

INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'admin', 'despair89', 'Николай ', '', 'Славов', 'n.slavov@pl.herti.bg', '0879353975', '', '', '', 'IT специалист. Координатор качество ', 7, 30
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'diliana', 'diliana', 'Диляна', 'Ангелова', 'Райкова', 'otchetnik_mk@pl.herti.bg', '', '', '', '', 'Отчетник,планиране на материали', 1, 12
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'Milena', 'mt1mt259', 'Милена', 'Богомилова', 'Цанева', 'lil_otchetnik@pl.herti.bg', '', '', '', '', 'Отчетник, планиране на материали', 1, 2
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'o.petrova', 'o.petrova', 'Олга', 'Станиславовна', 'Петрова', 'o.petrova@herti.bg', '+359879353910', '', '', '', 'Ръководител отдел', 4, 16
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'galia', '35812', 'Галина', 'Христова', 'Чолакова', 'g.cholakova@herti.bg', '+359887887019', '', '', '', 'Ръководител отдел', 4, 21
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'Nachmkotchet', 'Nachmkotchet', 'Nachmkotchet', '', '', '', '', '', '', '', 'Организатор производство', 1, 12
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'n.dencheva', '89G98S', 'Наталия', 'Славчева', 'Денчева', 'n.dencheva@pl.herti.bg', '+359879353916', '', '', '', 'Ръководител отдел/Планиране на производството', 1, 49
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'z.zahariev', 'z.zahariev', 'Захари', 'Ганев', 'Захариев', 'z.zahariev@herti.bg', '+359888772055', '', '', '', 'Гл.изпълн.директор', 5, 23
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'gerganov', 'gerganov', 'Гергин', 'Герганов', 'Георгиев', 'g.gerganov@herti.bg', '+359879353935', '', '', '', 'Ръководител отдел/Европейски проекти', 5, 23
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'peeva', 'peeva', 'Милена', 'Ненкова', 'Пеева', 'm.peeva@pl.herti.bg', '+359877464616', '', '', '', 'Икономист,плановик', 1, 38
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'e.gochev', '3m!1G', 'Емил', 'Димитров', 'Гочев', 'e.gochev@pl.herti.bg', '+359879353946', '', '', '', 'Ръководител отдел', 1, 39
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'sasho', 'sasho', 'Александър', 'Благоев', 'Юлиянов', 'a.julianov@herti.bg', '+359887348860', '', '', '', '', 5, 23
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'm.nedelchev', 'mn1', 'Милчо', 'Дацев', 'Неделчев', 'm.nedelchev@pl.herti.bg', '+359879353914', '', '', '', 'Началник производство', 1, 49
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'm.kirova', 'm.kirova', 'Мария', 'Василева', 'Кирова', 'pl.inspector@pl.herti.bg', '', '', '', '', 'Инспектор качество ПЛ', 7, 30
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'i.simeonova', 'i.simeonova', 'Илияна', 'Великова', 'Симеонова', 'i.simeonova@pl.herti.bg', '+359879353917', '', '', '', 'Икономист,плановик', 1, 38
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'inspector', 'iso', 'Инспектор', 'Качество', '', 'qinspector@pl.herti.bg', '+359879353964', '', '', '', 'Инспектор качество', 7, 30
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'ivanov', 'ivanov', 'Иво', 'Тодоров', 'Иванов', 'i.ivanov@herti.bg', '+359886739890', '', '', '', 'Търговски директор', 4, 21
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'i.boyanova', '27061983', 'Ина', 'Боянова', 'Иванова', 'i.boyanova@herti.bg', '+359885525007', '', '', '', 'Ръководител отдел продажби/външни пазари', 4, 21
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 's.dimitrova', 's.dimitrova', 'Стела', 'Димитрова', 'Димитрова', 's.dimitrova@tihert.bg', '+359879353951', '', '', '', 'Главен конструктор', 8, 33
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'n.trifonova', 'n.trifonova', 'Нели', 'Николова', 'Трифонова', 'n.trifonova@pl.herti.bg', '+359879353955', '', '', '', 'Конструктор', 1, 41
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'm.nikova', 'm.nikova', 'Мария', 'Стилиянова', 'Никова', 'm.nikova@herti.bg', '+359878288996', '', '', '', 'Ръководител отдел доставки', 9, 20
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'kamburov', 'kamburov', 'Младен', 'Великов', 'Камбуров', 'm.kamburov@pl.herti.bg', '+359879353918', '', '', '', 'Икономист,плановик', 1, 38
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'm.chitian', 'm.chitian', 'Михран', 'Степан', 'Читиян', 'm.chitian@pl.herti.bg', '+359879353931', '', '', '', 'Механик промишлено оборудване', 1, 42
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'i.kasabov', 'i.kasabov', 'Ивайло', 'Иванов', 'Касабов', 'i.kasabov@pl.herti.bg', '+359879353929', '', '', '', 'Механик промишлено оборудване', 1, 42
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'h.radev', 'h.radev', 'Христо', 'Димитров', 'Радев', 'h.radev@herti.bg', '+359877525009', '', '', '', 'Специалист, продажби', 4, 21
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'y.petrov', 'y.petrov', 'Янко', 'Маринов', 'Петров', 'y.petrov@tihert.bg', '+359879353950', '', '', '', 'Директор предприятие', 8, 33
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'v.velichkov', 'v.velichkov', 'Венелин', 'Крумов', 'Величков', 'v.velichkov@pl.herti.bg', '+359879353952', '', '', '', 'Механик промишлено оборудване', 1, 42
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'rumi', 'rumi', 'Румяна', 'Томова', 'Карастоянова', 'r.tomova@pl.herti.bg', '+359879353941', '', '', '', 'Ръководител лаборатория', 7, 30
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'j.grozeva', 'jg1', 'Йорданка', 'Йорданова', 'Грозева', 'j.grozeva@pl.herti.bg', '+359877464615', '', '', '', 'Главен технолог', 1, 43
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'k.angelova', 'k.angelova', 'Калушка', 'Андонова', 'Ангелова', 'k.angelova@tihert.bg', '', '', '', '', 'Конструктор', 8, 33
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 't.atanasov', 't.atanasov', 'Тодор', 'Йорданов', 'Атанасов', 't.atanasov@tihert.bg', '', '', '', '', 'Конструктор', 8, 33
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'd.nikolova', 'd.nikolova', 'Диана', 'Кирилова', 'Николова', 'd.nikolova@herti.bg', '+359879353965', '', '', '', 'Специалист, продажби', 4, 21
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'i.nikolova', 'i.nikolova', 'Ирина', 'Стоянова', 'Николова', 'i.nikolova@pl.herti.bg', '+359879353919', '', '', '', 'Икономист,плановик', 1, 38
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 's.ivanova', 's.ivanova', 'Соня', 'Веселинова', 'Иванова', 's.ivanova@herti.bg', '+359879212028', '', '', '', 'Ръководител фин.отдел/Контролинг', 10, 26
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'd.vidinliev', 'd.vidinliev', 'Даниел', 'Христов', 'Видинлиев', 'd.vidinliev@pl,herti.bg', '+359879353921', '', '', '', 'Икономист,плановик', 1, 38
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'i.petrov', 'i.petrov', 'Ивайло', 'Светославов', 'Петров', 'i.petrov@herti.bg', '+359877200534', '', '', '', 'Финансов директор', 10, 26
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 's.davkova', 's.davkova', 'Силвия', 'Пенчева', 'Давкова', 's.davkova@herti.bg', '+359879353909', '', '', '', 'Специалист, предпечатна подготовка', 4, 16
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 't.tomova', 't.tomova', 'Таня', 'Константинова', 'Томова', 't.tomova@herti.bg', '+359879353960', '', '', '', 'Специалист, предпечатна подготовка', 4, 16
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'cr.yaneva', 'cr.yaneva', 'Кристина', 'Павлова', 'Янева', 'c.yaneva@herti.bg', '+359879353953', '', '', '', 'Специалист, продажби', 4, 21
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'e.zaharieva', 'e.zaharieva', 'Елена', 'Петкова', 'Захариева', 'e.zaharieva@herti.bg', '+359887808642', '', '', '', 'Директор за връзка с инвеститорите', 5, 23
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'pavel.zahariev', 'pavel.zahariev', 'Павел', 'Захариев', 'Захариев', 'office@herti.co.uk', '', '', '', '', '', 13, 54
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'j.jeliazkov', 'j.jeliazkov', 'Живко', 'Тодоров', 'Желязков', 'j.jeliazkov@pl.herti.bg', '+359879353925', '', '', '', 'Експерт/настройчик', 1, 44
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'p.penev', 'p.penev', 'Пламен', 'Станиславов', 'Пенев', 'p.penev@tihert.bg', '+359879353947', '', '', '', 'Ръководител направление/внедряване и развитие', 1, 52
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'd.gabrovska', 'd.gabrovska', 'Дияна', 'Димитрова', 'Габровска', 'd.gabrovska@herti.bg', '+359879353967', '', '', '', 'Директор чов.ресурси и адм.дейности', 12, 36
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'v.yankova', 'v.yankova', 'Виолета', 'Атанасова', 'Янкова', 'v.yankova@herti.bg', '+359879353938', '', '', '', 'Главен счетоводител', 10, 26
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'm.petrova', 'm.petrova', 'Мила', 'Янкова', 'Петрова', 'm.petrova@herti.bg', '+359879353968', '', '', '', 'Директор,качество', 7, 30
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'e.ivanova', 'e.ivanova', 'Емилия', 'Цветанова', 'Иванова', 'e.ivanova@herti.bg', '', '', '', '', 'Счетоводител/контролинг', 10, 26
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'i.hristov', 'i.hristov', 'Ивайло', 'Светославов', 'Христов', 'i.hristov@herti.bg', '+359878852564', '', '', '', 'Специалист, продажби', 4, 21
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'p.penchev', 'qawsed', 'Пламен', 'Кондов', 'Пенчев', 'p.penchev@pl.herti.bg', '+359879353969', '', '', '', 'Главен механик', 1, 42
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'presiotchet', 'presiotchet', 'Организатор', 'Производство', 'Преси', '', '', '', '', '', 'Организатор производство', 1, 46
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 's.stoyanov', 'stoyan12', 'Стоян', 'Жеков', 'Стоянов', 's.stoyanov@pl.herti.bg', '+359879353912', '', '', '', 'Н-к производство', 1, 49
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 's.ahmed', 's.ahmed', 'Сибел ', '', 'Ахмед', 's.ahmed@herti.bg', '+359879353901', '', '', '', 'Специалист, доставки', 9, 20
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'v.ilieva', 'v.ilieva', 'Веселина', 'Свиленова', 'Илиева', 'v.ilieva@herti.bg', '+359879353904', '', '', '', 'Специалист, доставки', 9, 20
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'j.petkov', 'j.petkov', 'Живко', 'Русев', 'Петков', 'j.petkov@herti.bg', '+359876668630', '', '', '', 'Директор/Управление на Веригата за доставки', 9, 20
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'n.bozhilov', 'n.bozhilov', 'Николай', 'Димов', 'Божилов', 'n.bozhilov@pl.herti.bg', '+359879353913', '', '', '', 'Координатор/производство', 1, 48
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'b.yordanov', 'b.yordanov', 'Борислав', 'Дочев', 'Йорданов', 'b.yordanov@pl.herti.bg', '+359879353928', '', '', '', 'Н-к производство', 1, 49
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 't.georgiev', 't.georgiev', 'Тони', 'Цветанов', 'Георгиев', 't.georgiev@tihert.bg', '', '', '', '', 'Метролог,специалист', 8, 33
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'b.stoykov', 'b.stoykov', 'Борислав', 'Атанасов', 'Стойков', 'b.stoykov@pl.herti.bg', '+359879211986', '', '', '', 'Н-к производство', 1, 49
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'r.dochev', 'r.dochev', 'Радослав', 'Йорданов', 'Дочев', '', '', '', '', '', 'Организатор производство', 1, 2
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'g.uzunov', 'uzunov12', 'Георги', 'Димитров', 'Узунов', 'g.uzunov@pl.herti.bg', '+359879353966', '', '', '', 'Директор производство', 1, 49
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'd.habilov', 'd.habilov', 'Денис', 'Саджитов', 'Хабилов', 'd.habilov@herti.bg', '+359879353902', '', '', '', 'Специалист, доставки', 9, 20
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'e.georgiev', 'e.georgiev', 'Емил', 'Стефанов', 'Георгиев', 'e.georgiev@pl.herti.bg', '+359879353927', '', '', '', 'Ръководител отдел/Комплектация/Гл.технолог', 1, 14
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'p.krustev', 'p.krustev', 'Петър', 'Кръстев', 'Петров', 'p.krustev@pl.herti.bg', '+359879353934', '', '', '', 'Главен инженер', 1, 52
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'v.velev', 'v.velev', 'Валентин', 'Йорданов', 'Велев', 'v.velev@pl.herti.bg', '+359879353932', '', '', '', 'Експерт/комплектация', 1, 14
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'p.petrov', 'p.petrov', 'Петър', 'Андреев', 'Петров', 'p.petrov@tihert.bg', '+359879353954', '', '', '', 'Конструктор', 8, 33
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'admin2', 'admin2', 'АДМИНИСТРАТОР', 'АДМИНИСТРАТОР', 'АДМИНИСТРАТОР', 'it@herti.bg', '0879353936', '', '0879353937', '', '', 2, 11
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'tehnolog', 'tehnolog', 'tehnolog', '', '', 'technolog_sap1@pl.herti.bg', '', '', '', '', '', 1, 55
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 't.paskaleva', 't.paskaleva', 'Татяна', 'Иванова', 'Паскалева', '', '', '', '', '', 'Гл.технолог,преработваща промишл./полимери', 1, 44
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(1001, 2, 1, 'gert', 'gert2015', 'Gertcho', 'Ivanov', 'Karakachev', 'Gert', '0896468520', '', '', '', 'test', 1, 56
);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(NULL, 1, 1, 'yani', 'yani', 'Яни', 'Георгиев', 'Доброджалиев', 'yani@xweb.bg', '', '', '', '', '', 2, 11);
INSERT INTO "user"(work_station_id, group_privilege_id, status_active, user_login, user_pass, user_fname, user_mname, user_lname, email1, phone1, email2, phone2, user_notes, "position", headoffice_id, department_id) VALUES(1001, 7, 1, 'sklad', 'sklad', '', '', '', '', '', '', '', '', '', 2, 11);



INSERT INTO idle_code VALUES(1, 10, 'A111', 'Смяна на гума', '2 Вътрешни оперативни', 'A111 Смяна на гума', 1);
INSERT INTO idle_code VALUES(2, 10, 'A112', 'Смяна на вал', '2 Вътрешни оперативни', 'A112 Смяна на вал', 2);
INSERT INTO idle_code VALUES(3, 10, 'A113', 'Смяна на ракел', '2 Вътрешни оперативни', 'A113 Смяна на ракел', 3);
INSERT INTO idle_code VALUES(4, 10, 'A114', 'Смяна на плака', '2 Вътрешни оперативни', 'A114 Смяна на плака', 4);
INSERT INTO idle_code VALUES(5, 10, 'A115', 'Пране на валове', '2 Вътрешни оперативни', 'A115 Пране на валове', 5);
INSERT INTO idle_code VALUES(6, 10, 'A116', 'Авариен технологичен', '2 Вътрешни оперативни', 'A116 Авариен технологичен', 6);
INSERT INTO idle_code VALUES(7, 10, 'A117', 'Авариен ремонт-механичен', '1 Вътрешни технически', 'A117 Авариен ремонт-механичен', 7);
INSERT INTO idle_code VALUES(8, 10, 'A118', 'Авариен ремонт- КИП и А', '1 Вътрешни технически', 'A118 Авариен ремонт- КИП и А', 8);
INSERT INTO idle_code VALUES(9, 10, 'A119', 'Спиране ток', '3 Външни', 'A119 Спиране ток', 9);
INSERT INTO idle_code VALUES(10, 10, 'A120', 'Липса на материал', '3 Външни', 'A120 Липса на материал', 10);
INSERT INTO idle_code VALUES(11, 10, 'A121', 'Липса дневен график', '4 Планирани', 'A121 Липса дневен график', 11);
INSERT INTO idle_code VALUES(12, 10, 'A122', 'Неявяване, заболяване на работ', '3 Външни', 'A122 Неявяване, заболяване на работ', 12);
INSERT INTO idle_code VALUES(13, 10, 'A123', 'Трудова злополука', '3 Външни', 'A123 Трудова злополука', 13);
INSERT INTO idle_code VALUES(14, 10, 'A124', 'Липса на резервна част', '3 Външни', 'A124 Липса на резервна част', 14);
INSERT INTO idle_code VALUES(15, 10, 'A125', 'Други', '3 Външни', 'A125 Други', 15);
INSERT INTO idle_code VALUES(16, 10, 'A126', 'Изработка на мостри', '2 Вътрешни оперативни', 'A126 Изработка на мостри', 16);
INSERT INTO idle_code VALUES(17, 20, 'A201', 'Авариен технологичен', '2 Вътрешни оперативни', 'A201 Авариен технологичен', -1);
INSERT INTO idle_code VALUES(18, 20, 'A202', 'проби за цех Лакиране и Литогр', '2 Вътрешни оперативни', 'A202 проби за цех Лакиране и Литогр', -1);
INSERT INTO idle_code VALUES(19, 20, 'A203', 'налепи', '2 Вътрешни оперативни', 'A203 налепи', -1);
INSERT INTO idle_code VALUES(20, 20, 'A204', 'нарушена литография', '2 Вътрешни оперативни', 'A204 нарушена литография', -1);
INSERT INTO idle_code VALUES(21, 20, 'A205', 'смяна на варел пластизол', '2 Вътрешни оперативни', 'A205 смяна на варел пластизол', -1);
INSERT INTO idle_code VALUES(22, 20, 'A206', 'проби пастозаливане', '2 Вътрешни оперативни', 'A206 проби пастозаливане', -1);
INSERT INTO idle_code VALUES(23, 20, 'A207', 'промиване на системата', '2 Вътрешни оперативни', 'A207 промиване на системата', -1);
INSERT INTO idle_code VALUES(24, 20, 'A211', 'Налепи', '2 Вътрешни оперативни', 'A211 Налепи', -1);
INSERT INTO idle_code VALUES(25, 20, 'A212', 'Нарушена литография', '2 Вътрешни оперативни', 'A212 Нарушена литография', -1);
INSERT INTO idle_code VALUES(26, 20, 'A213', 'други', '2 Вътрешни оперативни', 'A213 други', -1);
INSERT INTO idle_code VALUES(27, 20, 'A216', 'Авариен технологичен', '2 Вътрешни оперативни', 'A216 Авариен технологичен', -1);
INSERT INTO idle_code VALUES(28, 20, 'A217', 'Авариен ремонт-механичен', '1 Вътрешни технически', 'A217 Авариен ремонт-механичен', -1);
INSERT INTO idle_code VALUES(29, 20, 'A218', 'Авариен ремонт- КИП и А', '1 Вътрешни технически', 'A218 Авариен ремонт- КИП и А', -1);
INSERT INTO idle_code VALUES(30, 20, 'A219', 'Спиране ток', '3 Външни', 'A219 Спиране ток', -1);
INSERT INTO idle_code VALUES(31, 20, 'A220', 'Липса на материал', '3 Външни', 'A220 Липса на материал', -1);
INSERT INTO idle_code VALUES(32, 20, 'A221', 'Липса дневен график', '4 Планирани', 'A221 Липса дневен график', -1);
INSERT INTO idle_code VALUES(33, 20, 'A222', 'Неявяване, заболяване на работ', '3 Външни', 'A222 Неявяване, заболяване на работ', -1);
INSERT INTO idle_code VALUES(34, 20, 'A223', 'Трудова злополука', '3 Външни', 'A223 Трудова злополука', -1);
INSERT INTO idle_code VALUES(35, 20, 'A224', 'Липса на резервна част', '3 Външни', 'A224 Липса на резервна част', -1);
INSERT INTO idle_code VALUES(36, 20, 'A225', 'Други', '3 Външни', 'A225 Други', -1);
INSERT INTO idle_code VALUES(37, 20, 'A226', 'Изработка на мостри', '2 Вътрешни оперативни', 'A226 Изработка на мостри', -1);
INSERT INTO idle_code VALUES(38, 30, 'A301', 'Авариен технологичен', '2 Вътрешни оперативни', 'A301 Авариен технологичен', -1);
INSERT INTO idle_code VALUES(39, 30, 'A317', 'Авариен ремонт-механичен', '1 Вътрешни технически', 'A317 Авариен ремонт-механичен', -1);
INSERT INTO idle_code VALUES(40, 30, 'A318', 'Авариен ремонт- КИП и А', '1 Вътрешни технически', 'A318 Авариен ремонт- КИП и А', -1);
INSERT INTO idle_code VALUES(41, 30, 'A319', 'Спиране ток', '3 Външни', 'A319 Спиране ток', -1);
INSERT INTO idle_code VALUES(42, 30, 'A320', 'Липса на материал', '3 Външни', 'A320 Липса на материал', -1);
INSERT INTO idle_code VALUES(43, 30, 'A321', 'Липса дневен график', '4 Планирани', 'A321 Липса дневен график', -1);
INSERT INTO idle_code VALUES(44, 30, 'A322', 'Неявяване, заболяване на работ', '3 Външни', 'A322 Неявяване, заболяване на работ', -1);
INSERT INTO idle_code VALUES(45, 30, 'A323', 'Трудова злополука', '3 Външни', 'A323 Трудова злополука', -1);
INSERT INTO idle_code VALUES(46, 30, 'A324', 'Липса на резервна част', '3 Външни', 'A324 Липса на резервна част', -1);
INSERT INTO idle_code VALUES(47, 30, 'A325', 'Други', '3 Външни', 'A325 Други', -1);
INSERT INTO idle_code VALUES(48, 30, 'A326', 'Изработка на мостри', '2 Вътрешни оперативни', 'A326 Изработка на мостри', -1);
INSERT INTO idle_code VALUES(49, 40, 'A401', 'Авариен технологичен', '2 Вътрешни оперативни', 'A401 Авариен технологичен', -1);
INSERT INTO idle_code VALUES(50, 40, 'A417', 'Авариен ремонт-механичен', '1 Вътрешни технически', 'A417 Авариен ремонт-механичен', -1);
INSERT INTO idle_code VALUES(51, 40, 'A418', 'Авариен ремонт- КИП и А', '1 Вътрешни технически', 'A418 Авариен ремонт- КИП и А', -1);
INSERT INTO idle_code VALUES(52, 40, 'A419', 'Спиране ток', '3 Външни', 'A419 Спиране ток', -1);
INSERT INTO idle_code VALUES(53, 40, 'A420', 'Липса на материал', '3 Външни', 'A420 Липса на материал', -1);
INSERT INTO idle_code VALUES(54, 40, 'A421', 'Липса дневен график', '4 Планирани', 'A421 Липса дневен график', -1);
INSERT INTO idle_code VALUES(55, 40, 'A422', 'Неявяване, заболяване на работ', '3 Външни', 'A422 Неявяване, заболяване на работ', -1);
INSERT INTO idle_code VALUES(56, 40, 'A423', 'Трудова злополука', '3 Външни', 'A423 Трудова злополука', -1);
INSERT INTO idle_code VALUES(57, 40, 'A424', 'Липса на резервна част', '3 Външни', 'A424 Липса на резервна част', -1);
INSERT INTO idle_code VALUES(58, 40, 'A425', 'Други', '3 Външни', 'A425 Други', -1);
INSERT INTO idle_code VALUES(59, 40, 'A426', 'Изработка на мостри', '2 Вътрешни оперативни', 'A426 Изработка на мостри', -1);
INSERT INTO idle_code VALUES(60, 50, 'A501', 'Авариен технологичен', '2 Вътрешни оперативни', 'A501 Авариен технологичен', -1);
INSERT INTO idle_code VALUES(61, 50, 'A517', 'Авариен ремонт-механичен', '1 Вътрешни технически', 'A517 Авариен ремонт-механичен', -1);
INSERT INTO idle_code VALUES(62, 50, 'A518', 'Авариен ремонт- КИП и А', '1 Вътрешни технически', 'A518 Авариен ремонт- КИП и А', -1);
INSERT INTO idle_code VALUES(63, 50, 'A519', 'Спиране ток', '3 Външни', 'A519 Спиране ток', -1);
INSERT INTO idle_code VALUES(64, 50, 'A520', 'Липса на материал', '3 Външни', 'A520 Липса на материал', -1);
INSERT INTO idle_code VALUES(65, 50, 'A521', 'Липса дневен график', '4 Планирани', 'A521 Липса дневен график', -1);
INSERT INTO idle_code VALUES(66, 50, 'A522', 'Неявяване, заболяване на работ', '3 Външни', 'A522 Неявяване, заболяване на работ', -1);
INSERT INTO idle_code VALUES(67, 50, 'A523', 'Трудова злополука', '3 Външни', 'A523 Трудова злополука', -1);
INSERT INTO idle_code VALUES(68, 50, 'A524', 'Липса на резервна част', '3 Външни', 'A524 Липса на резервна част', -1);
INSERT INTO idle_code VALUES(69, 50, 'A525', 'Други', '3 Външни', 'A525 Други', -1);
INSERT INTO idle_code VALUES(70, 50, 'A526', 'Изработка на мостри', '2 Вътрешни оперативни', 'A526 Изработка на мостри', -1);
INSERT INTO idle_code VALUES(71, 60, 'A601', 'Авариен технологичен', '2 Вътрешни оперативни', 'A601 Авариен технологичен', -1);
INSERT INTO idle_code VALUES(72, 60, 'A617', 'Авариен ремонт-механичен', '1 Вътрешни технически', 'A617 Авариен ремонт-механичен', -1);
INSERT INTO idle_code VALUES(73, 60, 'A618', 'Авариен ремонт- КИП и А', '1 Вътрешни технически', 'A618 Авариен ремонт- КИП и А', -1);
INSERT INTO idle_code VALUES(74, 60, 'A619', 'Спиране ток', '3 Външни', 'A619 Спиране ток', -1);
INSERT INTO idle_code VALUES(75, 60, 'A620', 'Липса на материал', '3 Външни', 'A620 Липса на материал', -1);
INSERT INTO idle_code VALUES(76, 60, 'A621', 'Липса дневен график', '4 Планирани', 'A621 Липса дневен график', -1);
INSERT INTO idle_code VALUES(77, 60, 'A622', 'Неявяване, заболяване на работ', '3 Външни', 'A622 Неявяване, заболяване на работ', -1);
INSERT INTO idle_code VALUES(78, 60, 'A623', 'Трудова злополука', '3 Външни', 'A623 Трудова злополука', -1);
INSERT INTO idle_code VALUES(79, 60, 'A624', 'Липса на резервна част', '3 Външни', 'A624 Липса на резервна част', -1);
INSERT INTO idle_code VALUES(80, 60, 'A625', 'Други', '3 Външни', 'A625 Други', -1);
INSERT INTO idle_code VALUES(81, 60, 'A626', 'Изработка на мостри', '4 Планирани', 'A626 Изработка на мостри', -1);
INSERT INTO idle_code VALUES(82, 10, 'S111', 'Подгряване на пещ', '4 Планирани', 'S111 Подгряване на пещ', -1);
INSERT INTO idle_code VALUES(83, 10, 'S112', 'Жарене', '4 Планирани', 'S112 Жарене', -1);
INSERT INTO idle_code VALUES(84, 10, 'S113', 'Преход лак към печат', '4 Планирани', 'S113 Преход лак към печат', -1);
INSERT INTO idle_code VALUES(85, 10, 'S121', 'Преход печат към лак', '4 Планирани', 'S121 Преход печат към лак', -1);
INSERT INTO idle_code VALUES(86, 10, 'S131', 'Смяна формат', '4 Планирани', 'S131 Смяна формат', -1);
INSERT INTO idle_code VALUES(87, 10, 'S132', 'Смяна мастило', '4 Планирани', 'S132 Смяна мастило', -1);
INSERT INTO idle_code VALUES(88, 10, 'S133', 'Смяна мастило и проба цвят', '4 Планирани', 'S133 Смяна мастило и проба цвят', -1);
INSERT INTO idle_code VALUES(89, 10, 'S134', 'Смяна лак', '4 Планирани', 'S134 Смяна лак', -1);
INSERT INTO idle_code VALUES(90, 10, 'S135', 'Смяна лак и проба цвят', '4 Планирани', 'S135 Смяна лак и проба цвят', -1);
INSERT INTO idle_code VALUES(91, 10, 'S136', 'Смяна лак и проба адхезия', '4 Планирани', 'S136 Смяна лак и проба адхезия', -1);
INSERT INTO idle_code VALUES(92, 10, 'S137', 'Смяна лак, проба цвят, адхезия', '4 Планирани', 'S137 Смяна лак, проба цвят, адхезия', -1);
INSERT INTO idle_code VALUES(93, 10, 'S138', 'Смяна на плака', '4 Планирани', 'S138 Смяна на плака', -1);
INSERT INTO idle_code VALUES(94, 20, 'S211', 'Смяна на щанца и ролинг', '4 Планирани', 'S211 Смяна на щанца и ролинг', -1);
INSERT INTO idle_code VALUES(95, 20, 'S212', 'Смяна на преса  и ролинг', '4 Планирани', 'S212 Смяна на преса  и ролинг', -1);
INSERT INTO idle_code VALUES(96, 20, 'S213', 'Смяна размер на линия', '4 Планирани', 'S213 Смяна размер на линия', -1);
INSERT INTO idle_code VALUES(97, 20, 'S214', 'Смяна на ролинг', '4 Планирани', 'S214 Смяна на ролинг', -1);
INSERT INTO idle_code VALUES(98, 20, 'S215', 'Смяна на преса', '4 Планирани', 'S215 Смяна на преса', -1);
INSERT INTO idle_code VALUES(99, 20, 'S216', 'Смяна на лайнинг', '4 Планирани', 'S216 Смяна на лайнинг', -1);
INSERT INTO idle_code VALUES(100, 20, 'S217', 'Смяна на щанца', '4 Планирани', 'S217 Смяна на щанца', -1);
INSERT INTO idle_code VALUES(101, 20, 'S218', 'Смяна на ролинг и лайнинг', '4 Планирани', 'S218 Смяна на ролинг и лайнинг', -1);
INSERT INTO idle_code VALUES(102, 20, 'S219', 'Смяна на изт.поансони', '2 Вътрешни оперативни', 'S219 Смяна на изт.поансони', -1);
INSERT INTO idle_code VALUES(103, 20, 'S220', 'Смяна на инструмент', '2 Вътрешни оперативни', 'S220 Смяна на инструмент', -1);
INSERT INTO idle_code VALUES(104, 20, 'S221', 'Смяна поансони и ролинг', '2 Вътрешни оперативни', 'S221 Смяна поансони и ролинг', -1);
INSERT INTO idle_code VALUES(105, 20, 'S222', 'няма смяна', '4 Планирани', 'S222 няма смяна', -1);
INSERT INTO idle_code VALUES(106, 20, 'S223', 'Подгряване на пещ', '4 Планирани', 'S223 Подгряване на пещ', -1);
INSERT INTO idle_code VALUES(107, 20, 'S224', 'Подгряване', '108 Вътрешни оперативни', 'S224 Подгряване', -1);
INSERT INTO idle_code VALUES(108, 20, 'S231', 'Смяна на размер', '4 Планирани', 'S231 Смяна на размер', -1);
INSERT INTO idle_code VALUES(109, 20, 'S232', 'Смяна на уплътнител', '4 Планирани', 'S232 Смяна на уплътнител', -1);
INSERT INTO idle_code VALUES(110, 30, 'S301', 'Смяна на размер', '4 Планирани', 'S301 Смяна на размер', -1);
INSERT INTO idle_code VALUES(111, 30, 'S302', 'Смяна на изтегл. поансони', '2 Вътрешни оперативни', 'S302 Смяна на изтегл. поансони', -1);
INSERT INTO idle_code VALUES(112, 30, 'S303', 'Смяна на инструмент', '2 Вътрешни оперативни', 'S303 Смяна на инструмент', -1);
INSERT INTO idle_code VALUES(113, 30, 'S304', 'Без смяна на размер', '2 Вътрешни оперативни', 'S304 Без смяна на размер', -1);
INSERT INTO idle_code VALUES(114, 30, 'S311', 'Смяна разм.', '4 Планирани', 'S311 Смяна разм.', -1);
INSERT INTO idle_code VALUES(115, 30, 'S312', 'Смяна разм. удълж.', '2 Вътрешни оперативни', 'S312 Смяна разм. удълж.', -1);
INSERT INTO idle_code VALUES(116, 30, 'S314', 'Смяна разм. по вис.', '2 Вътрешни оперативни', 'S314 Смяна разм. по вис.', -1);
INSERT INTO idle_code VALUES(117, 30, 'S316', 'Смяна разм. по диам.', '2 Вътрешни оперативни', 'S316 Смяна разм. по диам.', -1);
INSERT INTO idle_code VALUES(118, 30, 'S317', 'Смяна изтегл.поансони', '2 Вътрешни оперативни', 'S317 Смяна изтегл.поансони', -1);
INSERT INTO idle_code VALUES(119, 30, 'S319', 'Без смяна на размер', '2 Вътрешни оперативни', 'S319 Без смяна на размер', -1);
INSERT INTO idle_code VALUES(120, 30, 'S320', 'Смяна на операция', '2 Вътрешни оперативни', 'S320 Смяна на операция', -1);
INSERT INTO idle_code VALUES(121, 40, 'S411', 'Подгряване на пещ', '122 Вътрешни оперативни', 'S411 Подгряване на пещ', -1);
INSERT INTO idle_code VALUES(122, 40, 'S412', 'Смяна размер', '4 Планирани', 'S412 Смяна размер', -1);
INSERT INTO idle_code VALUES(123, 40, 'S413', 'Смяна размер', '4 Планирани', 'S413 Смяна размер', -1);
INSERT INTO idle_code VALUES(124, 40, 'S414', 'Смяна лак', '4 Планирани', 'S414 Смяна лак', -1);
INSERT INTO idle_code VALUES(125, 40, 'S415', 'Смяна мастило 1 цвят', '4 Планирани', 'S415 Смяна мастило 1 цвят', -1);
INSERT INTO idle_code VALUES(126, 40, 'S416', 'Смяна мастило 2 цвята', '4 Планирани', 'S416 Смяна мастило 2 цвята', -1);
INSERT INTO idle_code VALUES(127, 40, 'S417', 'Смяна мастило 3 цвята', '4 Планирани', 'S417 Смяна мастило 3 цвята', -1);
INSERT INTO idle_code VALUES(128, 40, 'S418', 'Смяна мастило 4 цвята', '4 Планирани', 'S418 Смяна мастило 4 цвята', -1);
INSERT INTO idle_code VALUES(129, 40, 'S419', 'Смяна мастило 5 цвята', '4 Планирани', 'S419 Смяна мастило 5 цвята', -1);
INSERT INTO idle_code VALUES(130, 40, 'S420', 'Смяна лак и проба цвят', '4 Планирани', 'S420 Смяна лак и проба цвят', -1);
INSERT INTO idle_code VALUES(131, 40, 'S421', 'Смяна мастило 1 цвят, проба цв', '4 Планирани', 'S421 Смяна мастило 1 цвят, проба цв', -1);
INSERT INTO idle_code VALUES(132, 40, 'S422', 'Смяна мастило 2 цвята, проба ц', '4 Планирани', 'S422 Смяна мастило 2 цвята, проба ц', -1);
INSERT INTO idle_code VALUES(133, 40, 'S423', 'Смяна мастило 3 цвята, проба ц', '4 Планирани', 'S423 Смяна мастило 3 цвята, проба ц', -1);
INSERT INTO idle_code VALUES(134, 40, 'S424', 'Смяна мастило 4 цвята, проба ц', '4 Планирани', 'S424 Смяна мастило 4 цвята, проба ц', -1);
INSERT INTO idle_code VALUES(135, 40, 'S425', 'Смяна мастило 5 цвята, проба ц', '4 Планирани', 'S425 Смяна мастило 5 цвята, проба ц', -1);
INSERT INTO idle_code VALUES(136, 40, 'S426', 'Смяна лак мокро/мокро', '4 Планирани', 'S426 Смяна лак мокро/мокро', -1);
INSERT INTO idle_code VALUES(137, 40, 'S427', 'Смяна лак мокро/мокро, проба', '4 Планирани', 'S427 Смяна лак мокро/мокро, проба', -1);
INSERT INTO idle_code VALUES(138, 40, 'S428', 'Смяна на клише', '4 Планирани', 'S428 Смяна на клише', -1);
INSERT INTO idle_code VALUES(139, 40, 'S429', 'Смяна на клишета, 2 цвята', '4 Планирани', 'S429 Смяна на клишета, 2 цвята', -1);
INSERT INTO idle_code VALUES(140, 40, 'S430', 'Смяна на клишета, 3 цвята', '4 Планирани', 'S430 Смяна на клишета, 3 цвята', -1);
INSERT INTO idle_code VALUES(141, 40, 'S431', 'Смяна на клишета, 4 цвята', '4 Планирани', 'S431 Смяна на клишета, 4 цвята', -1);
INSERT INTO idle_code VALUES(142, 50, 'S511', 'Смяна размер', '4 Планирани', 'S511 Смяна размер', -1);
INSERT INTO idle_code VALUES(143, 50, 'S513', 'Смяна висoчина', '4 Планирани', 'S513 Смяна висoчина', -1);
INSERT INTO idle_code VALUES(144, 50, 'S514', 'Смяна вид ролинг', '4 Планирани', 'S514 Смяна вид ролинг', -1);
INSERT INTO idle_code VALUES(145, 50, 'S516', 'Смяна размер и диаметър', '4 Планирани', 'S516 Смяна размер и диаметър', -1);
INSERT INTO idle_code VALUES(146, 50, 'S518', 'Смяна модул и размер', '4 Планирани', 'S518 Смяна модул и размер', -1);
INSERT INTO idle_code VALUES(147, 50, 'S520', 'Смяна сегм. реж.', '2 Вътрешни оперативни', 'S520 Смяна сегм. реж.', -1);
INSERT INTO idle_code VALUES(148, 50, 'S524', 'Смяна диам.пълн.', '2 Вътрешни оперативни', 'S524 Смяна диам.пълн.', -1);
INSERT INTO idle_code VALUES(149, 50, 'S525', 'Смяна уплътнител', '2 Вътрешни оперативни', 'S525 Смяна уплътнител', -1);
INSERT INTO idle_code VALUES(150, 50, 'S526', 'Смяна пластмасово тяло', '2 Вътрешни оперативни', 'S526 Смяна пластмасово тяло', -1);
INSERT INTO idle_code VALUES(151, 50, 'S527', 'Смяна пластм. тяло и уплътните', '4 Планирани', 'S527 Смяна пластм. тяло и уплътните', -1);
INSERT INTO idle_code VALUES(152, 50, 'S528', 'Смяна ФТП', '2 Вътрешни оперативни', 'S528 Смяна ФТП', -1);
INSERT INTO idle_code VALUES(153, 50, 'S529', 'Подгряване на ТП', '2 Вътрешни оперативни', 'S529 Подгряване на ТП', -1);
INSERT INTO idle_code VALUES(154, 50, 'S530', 'Смяна на клише ТП борд', '2 Вътрешни оперативни', 'S530 Смяна на клише ТП борд', -1);
INSERT INTO idle_code VALUES(155, 50, 'S531', 'Смяна на клише ТП капак', '2 Вътрешни оперативни', 'S531 Смяна на клише ТП капак', -1);
INSERT INTO idle_code VALUES(156, 50, 'S532', 'Смяна на клише релеф капак', '4 Планирани', 'S532 Смяна на клише релеф капак', -1);
INSERT INTO idle_code VALUES(157, 50, 'S533', 'Смяна на клише ембосинг', '4 Планирани', 'S533 Смяна на клише ембосинг', -1);
INSERT INTO idle_code VALUES(158, 60, 'S601', 'Подгряване на инструмент', '2 Вътрешни оперативни', 'S601 Подгряване на инструмент', -1);
INSERT INTO idle_code VALUES(159, 60, 'S602', 'Смяна на инструмент', '2 Вътрешни оперативни', 'S602 Смяна на инструмент', -1);
INSERT INTO idle_code VALUES(160, 60, 'S603', 'Смяна на цвят', '4 Планирани', 'S603 Смяна на цвят', -1);
INSERT INTO idle_code VALUES(161, 60, 'S604', 'Преоборудване на инструмент', '4 Планирани', 'S604 Преоборудване на инструмент', -1);
INSERT INTO idle_code VALUES(162, 60, 'S605', 'Смяна на вложки', '2 Вътрешни оперативни', 'S605 Смяна на вложки', -1);
INSERT INTO idle_code VALUES(163, 60, 'S606', 'Смяна на плъзгачи', '2 Вътрешни оперативни', 'S606 Смяна на плъзгачи', -1);
INSERT INTO idle_code VALUES(164, 60, 'S610', 'Смяна уплътнител', '2 Вътрешни оперативни', 'S610 Смяна уплътнител', -1);

