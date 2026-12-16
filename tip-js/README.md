# Технологии индустриального программирования, 3 семестр

JavaScript, React, Node.js, SQLite, PostgreSQL и Docker.

| Контрольная | Практики | Отчёт Word |
| --- | --- | --- |
| 1. Основы JavaScript | ПР 1–3 | [КР № 1](reports/КР1_ЭФБО-16-25_КаемовЕВ.docx) |
| 2. Формы, localStorage и API | ПР 4–6 | [КР № 2](reports/КР2_ЭФБО-16-25_КаемовЕВ.docx) |
| 3. React и Node.js | ПР 7–9 | [КР № 3](reports/КР3_ЭФБО-16-25_КаемовЕВ.docx) |
| 4. Маршруты, SQL и хранение | ПР 10–12 | [КР № 4](reports/КР4_ЭФБО-16-25_КаемовЕВ.docx) |
| 5. Транзакции и Docker | ПР 13–14 | [КР № 5](reports/КР5_ЭФБО-16-25_КаемовЕВ.docx) |

## Практики и запуск

Команды выполняются из папки `tip-js`. Для ПР № 12 нужна версия Node.js с модулем `node:sqlite`. Запуски проверены на Node.js 26. Для отдельного запуска ПР № 11 нужен клиент `sqlite3`.

| ПР | Что сделано | Команда и результат |
| --- | --- | --- |
| [1](practice-01) | Сводка задач | `node practice-01/progress.js` |
| [2](practice-02) | Отбор задач и обновление статуса без изменения исходного массива | `node practice-02/check.mjs` |
| [3](practice-03) | Фильтр и отметка выполнения в браузере | `npm --prefix practice-03 start` → `http://127.0.0.1:5503/practice-03/index.html` |
| [4](practice-04) | Проверка формы и сохранение в localStorage | `npm --prefix practice-04 start` → `http://127.0.0.1:5504/?mode=storage`. Отдельная проверка названия: `node practice-04/check-2-1.mjs` |
| [5](practice-05) | API и клиент с фильтрами и обработкой HTTP-ошибок | `npm --prefix practice-05 start`. Во втором терминале: `node practice-05/check-client.mjs list` и `node practice-05/check-client.mjs error` |
| [6](practice-06) | Изменение задачи через PATCH и перечитывание списка | `npm --prefix practice-06 start` → `http://127.0.0.1:5506/?mode=api` |
| [7](practice-07) | Компоненты React и фильтрация | `npm --prefix practice-07 start` → `http://127.0.0.1:5507/?mode=react` |
| [8](practice-08) | Загрузка задач через API в React | `npm --prefix practice-08 start` → `http://127.0.0.1:5508/?mode=async`. Состояния видны в консоли браузера |
| [9](practice-09) | GET с query-параметрами и валидация POST | Остановить ПР № 5 и запустить `npm --prefix practice-09 start`. Проверка: `curl -i 'http://127.0.0.1:5505/api/tasks?completed=true'` |
| [10](practice-10) | Раздельные маршруты чтения и записи | `npm --prefix practice-10 start`, затем отправить PATCH на `http://127.0.0.1:5510/api/tasks/4` с JSON `{"completed":true}` |
| [11](practice-11) | Схема, индекс и SQL-выборка | `cd practice-11`, затем `sqlite3 -header -column :memory:`. В SQLite выполнить `.read 01_schema.sql`, `.read seed.sql`, `.read 03_queries.sql` |
| [12](practice-12) | Построение SQL, Store и проверка сохранения в SQLite | `node practice-12/check-query.mjs`, затем `npm --prefix practice-12 test` |
| [13](practice-13) | Транзакции и тесты API | `sh practice-14/check.sh` |
| [14](practice-14) | Запуск сервера и базы | `cd practice-14 && docker compose up --build` |

При проверке ПР № 5 запрос списка возвращает объект с массивом `tasks` и `meta.total`. Для ПР № 9 тот же адрес выдаёт JSON-массив, как требуется в КР № 3. Оба режима слушают порт 5505. Серверы запускаются только на локальном адресе.
