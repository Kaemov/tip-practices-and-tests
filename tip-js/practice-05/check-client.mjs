import assert from 'node:assert/strict';
import { createTaskClient } from './client.mjs';

const api = createTaskClient('http://127.0.0.1:5505');
if (process.argv[2] === 'list') {
  const result = await api.getTasks({ completed: false, priority: 'high' });
  const ids = result.tasks.map(task => task.id);
  assert.deepEqual(ids, [4, 13, 34]);
  assert.equal(result.meta.total, 3);
  console.log('GET /api/tasks?completed=false&priority=high');
  console.log('id:', ids);
  console.log('meta.total:', result.meta.total);
} else {
  try {
    await api.getTaskById(999);
    assert.fail('Ожидался HTTP 404');
  } catch (error) {
    assert.equal(error.kind, 'http');
    assert.equal(error.status, 404);
    console.log('GET /api/tasks/999');
    console.log({ kind: error.kind, status: error.status });
  }
}
