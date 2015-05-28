INSERT INTO event(id, "name") VALUES('0','Неизвестно събитие');
INSERT INTO event(id, "name") VALUES('1','Вход');
INSERT INTO event(id, "name") VALUES('2','Изход');
INSERT INTO event(id, "name") VALUES('3','Задача Избрана');
INSERT INTO event(id, "name") VALUES('4','Задача Стартирана');
INSERT INTO event(id, "name") VALUES('5','Задача Завършена');
INSERT INTO event(id, "name") VALUES('6','Задача Отказана');
INSERT INTO event(id, "name") VALUES('7','Прекъсване Стартирано');
INSERT INTO event(id, "name") VALUES('8','Прекъсване Завършено');
INSERT INTO event(id, "name") VALUES('9','Зареждане на Суровина');
INSERT INTO event(id, "name") VALUES('10','Продукция');


INSERT INTO machine("type", "name", ip) VALUES('1','R700','192.168.0.101');
INSERT INTO machine("type", "name", ip) VALUES('1','R900','192.168.0.102');

INSERT INTO worker(id_internal, "name", pin, {0, 1}) VALUES('2891','Владимир Иванов','0000');
INSERT INTO worker(id_internal, "name", pin, {0, 1}) VALUES('1025','Николай Герасимов','0000');
INSERT INTO worker(id_internal, "name", pin, {0, 1}) VALUES('1990','Станимир Пеев','0000');
INSERT INTO worker(id_internal, "name", pin, {0, 1}) VALUES('320','Мариян Велев','0000');

INSERT INTO material("name" ) VALUES('Копърлайт 124х76');
INSERT INTO material("name" ) VALUES('Картон 127х50');

INSERT INTO provider("name" ) VALUES('Булгартабак');
INSERT INTO provider("name" ) VALUES('ЗЗ Варна');
INSERT INTO provider("name" ) VALUES('Милка България');

INSERT INTO task(id_provider, id_material, id_machine, quantity, circulacions, status, "desc", note)
            VALUES('2','2', '1', '400000', '1', '1', 'Кутии за бонбони', 'някаква забележка');
INSERT INTO task(id_provider, id_material, id_machine, quantity, circulacions, status, "desc", note)
        VALUES('1','1','1', '220000', '1', '1', 'Victory Black', 'просто забележка');


