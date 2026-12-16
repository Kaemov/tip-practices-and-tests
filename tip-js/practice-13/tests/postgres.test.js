import { test, after } from 'node:test'
import assert from 'node:assert/strict'
import { randomUUID } from 'node:crypto'
import { once } from 'node:events'
import { connect, createTask } from '../store.js'
import { makeServer } from '../api.js'

const pool = await connect(process.env.TEST_DATABASE_URL)
const server = makeServer(pool).listen(0, '127.0.0.1')
await once(server, 'listening')
const url = 'http://127.0.0.1:' + server.address().port + '/api/tasks'
const title = 'Практика ' + randomUUID()
after(async () => {
  server.close()
  await pool.query('DELETE FROM tasks WHERE title = $1', [title])
  await pool.end()
})

test('Откат при ошибке в журнале', async () => {
  await assert.rejects(createTask(pool, title, 'bad'), { code: '23514' })
  const rows = await pool.query('SELECT id FROM tasks WHERE title = $1', [title])
  assert.equal(rows.rowCount, 0)
  process.stdout.write('CHECK 23514 -> ROLLBACK, tasks = 0\n')
})

test('POST сохраняет задачу и событие', async () => {
  const response = await fetch(url, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ title })
  })
  assert.equal(response.status, 201)
  const task = await response.json()
  const result = await pool.query(
    'SELECT title, action FROM tasks JOIN events ON tasks.id = task_id WHERE tasks.id = $1',
    [task.id]
  )
  assert.deepEqual(result.rows, [{ title, action: 'created' }])
  const list = await (await fetch(url)).json()
  assert.ok(list.some(item => item.id === task.id))
})

test('Пустое название даёт 400', async () => {
  const response = await fetch(url, { method: 'POST', body: '{"title":" "}' })
  assert.equal(response.status, 400)
})
