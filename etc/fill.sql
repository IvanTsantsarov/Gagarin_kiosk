INSERT INTO event(id, "name") VALUES('0','Неизвестно събитие');
INSERT INTO event(id, "name") VALUES('1','Старт');
INSERT INTO event(id, "name") VALUES('2','Стоп');
INSERT INTO event(id, "name") VALUES('3','Системна грешка');
INSERT INTO event(id, "name") VALUES('4','Вход');
INSERT INTO event(id, "name") VALUES('5','Изход');
INSERT INTO event(id, "name") VALUES('6','Съобщение');
INSERT INTO event(id, "name") VALUES('7','Задача Избрана');
INSERT INTO event(id, "name") VALUES('8','Задача Стартирана');
INSERT INTO event(id, "name") VALUES('9','Задача Завършена');
INSERT INTO event(id, "name") VALUES('10','Задача Отказана');
INSERT INTO event(id, "name") VALUES('11','Прекъсване Стартирано');
INSERT INTO event(id, "name") VALUES('12','Прекъсване Завършено');
INSERT INTO event(id, "name") VALUES('13','Зареждане на Суровина');
INSERT INTO event(id, "name") VALUES('14','Продукция');


INSERT INTO machine("type", "name", ip) VALUES('1','R706','192.168.0.101');
INSERT INTO machine("type", "name", ip) VALUES('1','R905','192.168.0.102');
INSERT INTO machine("type", "name", ip) VALUES('1','R705','192.168.0.103');
INSERT INTO machine("type", "name", ip) VALUES('2','BOBST 102','192.168.0.104');
INSERT INTO machine("type", "name", ip) VALUES('2','BOBST 130','192.168.0.105');

INSERT INTO worker(id_internal, "name", pin, machines ) VALUES('2891','Владимир Иванов','0000', '{0, 1}');
INSERT INTO worker(id_internal, "name", pin, machines ) VALUES('1025','Николай Герасимов','0000',  '{0, 1}');
INSERT INTO worker(id_internal, "name", pin, machines ) VALUES('1990','Станимир Пеев','0000',  '{0, 1}');
INSERT INTO worker(id_internal, "name", pin, machines ) VALUES('320','Мариян Велев','0000',  '{0, 1}');

INSERT INTO material("name" ) VALUES('Копърлайт 124х76');
INSERT INTO material("name" ) VALUES('Картон 127х50');

INSERT INTO client("name" ) VALUES('Булгартабак');
INSERT INTO client("name" ) VALUES('ЗЗ Варна');
INSERT INTO client("name" ) VALUES('Милка България');

INSERT INTO task(id_client, id_material, id_machine, quantity, circulacions, status, product, note, dt)
            VALUES('2','2', '2', '400000', '1', '1', 'Кутии за бонбони', 'някаква забележка', now());
INSERT INTO task(id_client, id_material, id_machine, quantity, circulacions, status, product, note, dt)
        VALUES('1','1','2', '220000', '1', '1', 'Victory Black', 'просто забележка', now());
INSERT INTO task(id_client, id_material, id_machine, quantity, circulacions, status, product, note, dt)
                VALUES('1','2','2', '220000', '1', '1', 'Victory Ultra', '', now());


