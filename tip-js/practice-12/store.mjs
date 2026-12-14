/* Практическая работа № 12. Проверка хранилища SQLite
Для фильтра completed=false проверил SQL и параметры отдельно.
В условии получил completed = ?, в массиве параметров — [0].
В тесте изменил статус задачи 4, закрыл базу и снова открыл тот же файл.
У задачи сохранилось значение completed = 1 и прежнее название.
Запрос невыполненных задач вернул пустой массив. Тест прошёл.
*/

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
