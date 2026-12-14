import { createTask } from '../practice-09/task-service.mjs';

export async function readJson(request) {
  let body = '';
  for await (const chunk of request) body += chunk;
  return JSON.parse(body);
}

export async function writeRoute(request, url, tasks) {
  const { method } = request;
  if (method === 'POST' && url.pathname === '/api/tasks') {
    return createTask(tasks, await readJson(request));
  }
  const match = url.pathname.match(/^\/api\/tasks\/(\d+)$/);
  if (!match) return null;
  const index = tasks.findIndex(task => task.id === Number(match[1]));
  if (index < 0) return null;

  if (method === 'DELETE') {
    tasks.splice(index, 1);
    return { status: 200, body: { ok: true } };
  }
  if (method !== 'PATCH') return null;
  const draft = await readJson(request);
  if (typeof draft?.completed !== 'boolean') {
    return { status: 400, body: { errors: { completed: 'Ожидается true или false.' } } };
  }
  const task = { ...tasks[index], completed: draft.completed };
  tasks[index] = task;
  return { status: 200, body: task };
}
