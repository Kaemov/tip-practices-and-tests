# Практическая работа № 5. Запросы к API

## Задание

Запросить невыполненные задачи высокого приоритета. Сравнить число полученных записей с meta.total.

Запросить задачу 999 и вывести тип ошибки и код ответа сервера.

## Решение

В URLSearchParams передаю completed=false и priority=high. Проверка на undefined позволяет передать false как значение фильтра.

При HTTP 404 fetch возвращает объект ответа. Клиент проверяет response.ok и передаёт ошибку в catch. Поле kind позволяет отличить ответ сервера от сбоя соединения.

[client.mjs](client.mjs)

~~~js
export function createTaskClient(baseUrl) {
  async function requestJson(path, options) {
    const response = await fetch(new URL(path, baseUrl), options);
    if (!response.ok) {
      throw Object.assign(new Error('HTTP ' + response.status), {
        kind: 'http',
        status: response.status
      });
    }
    return response.json();
  }

  function getTasks(filters = {}) {
    const query = new URLSearchParams();
    for (const [key, value] of Object.entries(filters)) {
      if (value !== undefined) query.set(key, String(value));
    }
    return requestJson('/api/tasks?' + query);
  }

  function getTaskById(id) {
    return requestJson('/api/tasks/' + id);
  }

  function updateTask(id, changes) {
    return requestJson('/api/tasks/' + id, {
      method: 'PATCH',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify(changes)
    });
  }

  return { getTasks, getTaskById, updateTask };
}
~~~

[check-client.mjs](check-client.mjs)

~~~js
import assert from 'node:assert/strict';
import { createTaskClient } from './client.mjs';

const api = createTaskClient('http://127.0.0.1:5505');
if (process.argv[2] === 'list') {
  const result = await api.getTasks({ completed: false, priority: 'high' });
  const ids = result.tasks.map(task => task.id);
  assert.deepEqual(ids, [4, 13, 34]);
  assert.equal(result.meta.total, 3);
  console.log('GET /api/tasks?completed=false&priority=high');
  console.log('id:', ids);
  console.log('meta.total:', result.meta.total);
} else {
  try {
    await api.getTaskById(999);
    assert.fail('Ожидался HTTP 404');
  } catch (error) {
    assert.equal(error.kind, 'http');
    assert.equal(error.status, 404);
    console.log('GET /api/tasks/999');
    console.log({ kind: error.kind, status: error.status });
  }
}
~~~

## Результат

Сервер вернул задачи 4, 13 и 34. Длина массива совпала с meta.total и равна 3.

![Запрос списка через API](result-1.png)

Для задачи 999 получены kind = http и status = 404. Клиент обработал ответ в блоке catch.

![Обработка ответа HTTP 404](result-2.png)
