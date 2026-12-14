/* Практическая работа № 10. Маршруты чтения и записи
Для GET использовал readRoute, для POST, PATCH и DELETE — writeRoute.
В обработчике PATCH разобрал JSON и проверил, что completed имеет
логический тип. Отправил PATCH /api/tasks/4 с телом {"completed":true}.
В ответ получил код 200 и задачу 4 со статусом completed = true.
*/

import { createServer } from 'node:http';
import { readFile } from 'node:fs/promises';
import { demoTasks } from '../common/tasks.mjs';
import { readRoute } from '../practice-09/routes.mjs';
import { writeRoute } from './write-routes.mjs';

const port = Number(process.argv[2] ?? 5505);
const envelope = process.env.TIP_LIST_FORMAT !== 'array';
const tasks = structuredClone(demoTasks);
const server = createServer(async (request, response) => {
  const url = new URL(request.url, 'http://localhost');
  const writes = ['POST', 'PATCH', 'DELETE'];
  try {
    if (request.method === 'POST' && url.pathname === '/demo/reset') {
      tasks.splice(0, tasks.length, ...structuredClone(demoTasks));
      return response.writeHead(204).end();
    }
    if (!url.pathname.startsWith('/api/')) {
      const path = url.pathname === '/' ? '/common/app.html' : url.pathname;
      if (!/^\/(common|vendor|practice-0[2-8])\/[A-Za-z0-9_-]+\.(html|mjs|js|css)$/.test(path)) {
        return response.writeHead(404).end();
      }
      const mime = path.endsWith('.html') ? 'text/html' :
        path.endsWith('.css') ? 'text/css' : 'text/javascript';
      const content = await readFile(new URL('..' + path, import.meta.url)).catch(error => {
        if (error.code !== 'ENOENT') throw error;
        return null;
      });
      if (content === null) return response.writeHead(404).end();
      return response.writeHead(200, { 'Content-Type': mime + '; charset=utf-8' }).end(content);
    }

    let result;
    if (request.method === 'GET') result = readRoute(url, tasks, envelope);
    if (writes.includes(request.method)) result = await writeRoute(request, url, tasks);
    send(response, result ?? { status: 404, body: { error: 'Задача не найдена.' } });
  } catch (error) {
    if (error instanceof SyntaxError) {
      return send(response, { status: 400, body: { error: 'Некорректный JSON.' } });
    }
    send(response, { status: 500, body: { error: 'Ошибка сервера.' } });
  }
});
function send(response, { status, body }) {
  response.writeHead(status, { 'Content-Type': 'application/json; charset=utf-8' });
  response.end(JSON.stringify(body));
}
server.listen(port, '127.0.0.1', () => console.log('API: http://localhost:' + port));
