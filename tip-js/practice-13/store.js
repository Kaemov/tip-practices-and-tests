import { readFile } from 'node:fs/promises'
import pg from 'pg'

export async function connect(url) {
  if (!url) throw new Error('Укажите адрес базы данных')
  const pool = new pg.Pool({ connectionString: url })
  const sql = await readFile(new URL('./schema.sql', import.meta.url), 'utf8')
  await pool.query(sql)
  return pool
}

export async function createTask(pool, title, action = 'created') {
  const db = await pool.connect()
  try {
    await db.query('BEGIN')
    const result = await db.query(
      'INSERT INTO tasks(title) VALUES ($1) RETURNING *', [title]
    )
    const task = result.rows[0]
    await db.query(
      'INSERT INTO events(task_id, action) VALUES ($1, $2)',
      [task.id, action]
    )
    await db.query('COMMIT')
    return task
  } catch (error) {
    await db.query('ROLLBACK')
    throw error
  } finally {
    db.release()
  }
}
