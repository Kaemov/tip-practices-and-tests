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
