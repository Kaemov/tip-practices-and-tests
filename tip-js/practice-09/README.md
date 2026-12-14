# Практическая работа № 9. Обработка GET и POST в Node.js

## Задание

Выполнить GET /api/tasks?completed=true и проверить, какие задачи вернул сервер.

Отправить POST /api/tasks с пустым названием и проверить код ответа и поле ошибки.

## Решение

Маршрут передаёт параметры URL функции readTasks. Значение из адреса приходит строкой. Сравнение с «true» переводит его в логическое значение для фильтра.

Сервер проверяет title до добавления записи. Это нужно и при наличии проверки в браузере, поскольку запрос можно отправить напрямую из терминала.

[routes.mjs](routes.mjs)

~~~js
import { readTasks } from './task-service.mjs';

export function readRoute(url, tasks, envelope) {
  if (url.pathname === '/api/tasks') {
    const result = readTasks(tasks, url.searchParams);
    if (envelope && result.status === 200) {
      const tasks = result.body;
      return { status: 200, body: { tasks, meta: { total: tasks.length } } };
    }
    return result;
  }

  const match = url.pathname.match(/^\/api\/tasks\/(\d+)$/);
  const task = match && tasks.find(item => item.id === Number(match[1]));
  return task ? { status: 200, body: task } : null;
}
~~~

[task-service.mjs](task-service.mjs)

~~~js
export function readTasks(tasks, params) {
  const completed = params.get('completed');
  const priority = params.get('priority');
  if (completed !== null && !['true', 'false'].includes(completed)) {
    return { status: 400, body: { errors: { completed: 'Ожидается true или false.' } } };
  }
  const data = tasks.filter(task =>
    (completed === null || task.completed === (completed === 'true')) &&
    (priority === null || task.priority === priority)
  );
  return { status: 200, body: data };
}

export function createTask(tasks, draft) {
  const title = typeof draft?.title === 'string' ? draft.title.trim() : '';
  if (!title) {
    return {
      status: 400,
      body: { errors: { title: 'Введите название задачи.' } }
    };
  }
  const id = Math.max(0, ...tasks.map(task => task.id)) + 1;
  const task = { id, title, completed: false, priority: 'medium' };
  tasks.push(task);
  return { status: 201, body: task };
}
~~~

## Результат

Сервер вернул HTTP 200. В массиве остались только выполненные задачи с id 1 и 10.

![Фильтрация на сервере](result-1.png)

Получен HTTP 400. В ответе errors.title указано «Введите название задачи». Запись не добавлена.

![Проверка данных при создании](result-2.png)
