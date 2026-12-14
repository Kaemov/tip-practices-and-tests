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
