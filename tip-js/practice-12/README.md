# Практическая работа № 12. Запросы и сохранение данных в SQLite

## Задание

Построить запрос с фильтром completed=false. Проверить текст SQL и массив параметров.

Обновить задачу 4, закрыть соединение и прочитать запись после повторного открытия файла SQLite.

## Решение

Проверяю наличие поля через сравнение с undefined. Значение false преобразуется в 0 и передаётся отдельно от текста SQL. Порядок параметров совпадает с порядком условий.

Тест создаёт базу во временной папке. Первое соединение записывает изменение, второе проверяет его и повторяет выборку с обоими фильтрами.

[query-builders.mjs](query-builders.mjs)

~~~js
export function buildListTasksQuery(filters = {}) {
  const conditions = [];
  const params = [];
  if (filters.completed !== undefined) {
    conditions.push('completed = ?');
    params.push(Number(filters.completed));
  }
  if (filters.priority !== undefined) {
    conditions.push('priority = ?');
    params.push(filters.priority);
  }
  const where = conditions.length ? ' WHERE ' + conditions.join(' AND ') : '';
  const sql = 'SELECT id, title, completed, priority FROM tasks' +
    where + ' ORDER BY created_at ASC, id ASC';
  return { sql, params };
}
~~~

[store.mjs](store.mjs)

~~~js
import { buildListTasksQuery } from './query-builders.mjs';

export class Store {
  constructor(db) {
    this.db = db;
  }

  update(id, completed) {
    const result = this.db.prepare(
      'UPDATE tasks SET completed = ? WHERE id = ?'
    ).run(Number(completed), id);
    return result.changes === 1;
  }

  list(filters = {}) {
    const { sql, params } = buildListTasksQuery(filters);
    return this.db.prepare(sql).all(...params);
  }

  getById(id) {
    return this.db.prepare('SELECT * FROM tasks WHERE id = ?').get(id);
  }
}
~~~

[store.test.mjs](store.test.mjs)

~~~js
import test from 'node:test';
import assert from 'node:assert/strict';
import { DatabaseSync } from 'node:sqlite';
import { mkdtempSync, readFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { Store } from './store.mjs';

const schema = readFileSync(new URL('../practice-11/01_schema.sql', import.meta.url), 'utf8');

test('Статус задачи сохраняется после повторного открытия БД', t => {
  const dir = mkdtempSync(join(tmpdir(), 'task-store-'));
  t.after(() => rmSync(dir, { recursive: true, force: true }));
  const file = join(dir, 'tasks.db');
  const writer = new DatabaseSync(file);
  try {
    writer.exec(schema);
    writer.prepare('INSERT INTO tasks (id, title) VALUES (?, ?)')
      .run(4, 'Подготовить отчёт');
    const store = new Store(writer);
    assert.equal(store.getById(4).completed, 0);
    assert.equal(store.update(4, true), true);
  } finally {
    writer.close();
  }

  const reader = new DatabaseSync(file);
  try {
    const saved = new Store(reader).getById(4);
    assert.equal(saved.completed, 1);
    assert.equal(saved.title, 'Подготовить отчёт');
    assert.deepEqual(new Store(reader).list({ completed: false }), []);
    assert.equal(new Store(reader).list({ completed: true })[0].id, 4);
  } finally {
    reader.close();
  }
});
~~~

## Результат

В запросе появилось условие completed = ?. Массив параметров содержит одно значение [0].

![Параметры SQL-запроса](result-1.png)

Тест пройден. После открытия базы completed равен 1, название не изменилось. Фильтр невыполненных задач вернул пустой список.

![Сохранение статуса в базе](result-2.png)
