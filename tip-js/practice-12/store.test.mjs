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
