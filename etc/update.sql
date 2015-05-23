CREATE TABLE version
(
	id integer PRIMARY KEY NOT NULL,
	description text
);

/*********************************/
/* Version 100 */
INSERT INTO version(id, description) VALUES(100, '-');

ALTER TABLE delivery_batch ADD COLUMN processed boolean NOT NULL DEFAULT FALSE;
ALTER TABLE label_print DROP CONSTRAINT fk_delivery_batch;
ALTER TABLE label_print ADD  CONSTRAINT fk_delivery_batch FOREIGN KEY (id_delivery_batch)
      REFERENCES delivery_batch (id) MATCH SIMPLE
      ON UPDATE NO ACTION ON DELETE CASCADE;

CREATE OR REPLACE VIEW v_columns_work_plan AS 
	SELECT cc.*, crc.position, conf.work_station_id, conf.id AS conf_id  FROM configurator_column AS cc
	LEFT JOIN configurator_relation_type AS crt ON crt.type2_column_id = cc.id
	LEFT JOIN configurator_column AS cc2 ON cc2.id =  crt.type1_column_id
	LEFT JOIN configurator_relation_column AS crc ON crc.configurator_column_id = cc2.id
	LEFT JOIN configurator_conf AS conf ON conf.id = crc.configurator_conf_id
	WHERE cc.type = 1 
	AND cc2.type = 3 AND conf.is_default = true AND conf.is_active = true AND conf.is_confirmed = true
	ORDER BY cc.id;