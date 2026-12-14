/* Практическая работа № 11. Выборка задач в SQLite
Создал таблицу tasks и индекс из 01_schema.sql. Загрузил пять записей
из seed.sql. Выбрал невыполненные задачи высокого приоритета и отсортировал
их по дате создания, а при совпадении дат — по id.
Получил задачи 4, 13 и 34. У задачи 7 средний приоритет, а задача 10 выполнена.
*/

SELECT id, title, created_at
FROM tasks
WHERE completed = 0 AND priority = 'high'
ORDER BY created_at ASC, id ASC;
