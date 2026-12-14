import { readTasks } from './task-service.mjs';

export function readRoute(url, tasks, envelope) {
  if (url.pathname === '/api/tasks') {
    const result = readTasks(tasks, url.searchParams);
    if (envelope && result.status === 200) {
      const tasks = result.body;
      return { status: 200, body: { tasks, meta: { total: tasks.length } } };
    }
    return result;
  }

  const match = url.pathname.match(/^\/api\/tasks\/(\d+)$/);
  const task = match && tasks.find(item => item.id === Number(match[1]));
  return task ? { status: 200, body: task } : null;
}
