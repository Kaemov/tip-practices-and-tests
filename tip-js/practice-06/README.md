# Практическая работа № 6. Изменение статуса через PATCH

## Задание

В режиме «В работе» отметить задачу 4 выполненной и проследить порядок запросов в браузере.

## Решение

Сначала ожидаю ответ на PATCH. Затем повторно запрашиваю список с completed=false, чтобы отобразить актуальные данные сервера.

[api-app.mjs](api-app.mjs)

~~~js
import { createTaskClient } from '../practice-05/client.mjs';
import { filter, reset, renderTasks } from '../common/ui.mjs';

const api = createTaskClient(location.origin);
filter.addEventListener('change', reloadTasks);
reset.addEventListener('click', async () => {
  await fetch('/demo/reset', { method: 'POST' });
  filter.value = 'all';
  await reloadTasks();
});

async function toggleTask(id, completed) {
  await api.updateTask(id, { completed });
  await reloadTasks();
}

async function reloadTasks() {
  const filters = filter.value === 'pending' ? { completed: false } : {};
  const data = await api.getTasks(filters);
  renderTasks(data.tasks, toggleTask);
}

await reloadTasks();
document.body.dataset.ready = 'yes';
~~~

## Результат

PATCH и следующий GET вернули HTTP 200. Задача 4 исчезла из списка невыполненных.

![Обновление задачи через PATCH](result-1.png)
