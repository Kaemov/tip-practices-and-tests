import { createServer } from 'node:http'
import { createTask } from './store.js'

export function makeServer(pool, monitor = () => false) {
  return createServer(async (req, res) => {
    function send(code, data) {
      res.writeHead(code, { 'Content-Type': 'application/json; charset=utf-8' })
      res.end(JSON.stringify(data))
    }

    try {
      if (await monitor(req, res, send, pool)) return
      if (req.url !== '/api/tasks') return send(404, { error: 'Нет такого адреса' })
      if (req.method === 'GET') {
        const result = await pool.query('SELECT * FROM tasks ORDER BY id')
        return send(200, result.rows)
      }
      if (req.method !== 'POST') return send(405, { error: 'Нужен GET или POST' })
      let body = ''
      req.setEncoding('utf8')
      for await (const part of req) {
        body += part
        if (body.length > 4096) return send(413, { error: 'Слишком большой запрос' })
      }
      const title = JSON.parse(body)?.title
      if (typeof title !== 'string' || !title.trim() || title.trim().length > 100)
        return send(400, { error: 'Введите название от 1 до 100 символов' })
      send(201, await createTask(pool, title.trim()))
    } catch (error) {
      if (error instanceof SyntaxError) return send(400, { error: 'Ошибка в JSON' })
      send(500, { error: 'Не удалось выполнить запрос' })
    }
  })
}
