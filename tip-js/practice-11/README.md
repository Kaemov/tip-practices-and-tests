# Практическая работа № 11. Таблица задач и выборка в SQLite

## Задание

Создать таблицу tasks, загрузить пять записей и выбрать невыполненные задачи высокого приоритета по возрастанию даты создания.

## Решение

Ограничение CHECK допускает для completed только 0 и 1. В составном индексе сначала идут поля фильтра, затем поля сортировки. При равной дате порядок определяет id.

[01_schema.sql](01_schema.sql)

~~~sql
CREATE TABLE tasks (
    id INTEGER PRIMARY KEY,
    title TEXT NOT NULL CHECK (length(trim(title)) > 0),
    completed INTEGER NOT NULL DEFAULT 0 CHECK (completed IN (0, 1)),
    priority TEXT NOT NULL DEFAULT 'medium'
        CHECK (priority IN ('low', 'medium', 'high')),
    created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE INDEX idx_tasks_completed_priority_created
    ON tasks (completed, priority, created_at, id);
~~~

[seed.sql](seed.sql)

~~~sql
INSERT INTO tasks (id, title, completed, priority, created_at) VALUES
  (4, 'Подготовить отчёт', 0, 'high', '2026-12-01 09:00:00'),
  (7, 'Повторить JavaScript', 0, 'medium', '2026-12-01 10:00:00'),
  (10, 'Разобрать конспект', 1, 'high', '2026-12-01 10:15:00'),
  (13, 'Проверить запросы API', 0, 'high', '2026-12-01 11:00:00'),
  (34, 'Подготовиться к защите', 0, 'high', '2026-12-02 09:00:00');
~~~

[03_queries.sql](03_queries.sql)

~~~sql
SELECT id, title, created_at
FROM tasks
WHERE completed = 0 AND priority = 'high'
ORDER BY created_at ASC, id ASC;
~~~

## Результат

Выбраны задачи 4, 13 и 34. Задача 7 имеет средний приоритет, а задача 10 уже выполнена.

![Таблица задач в SQLite](result-1.png)
