/* Практическая работа № 6. Изменение статуса через API
В списке «В работе» отметил задачу 4. Сначала дождался ответа на PATCH,
затем повторно запросил задачи с completed=false.
Во вкладке Network проверил порядок запросов. Оба вернули код 200.
После обновления списка задача 4 исчезла из него.
*/

import { createTaskClient } from '../practice-05/client.mjs';
import { filter, reset, renderTasks } from '../common/ui.mjs';

const api = createTaskClient(location.origin);
filter.addEventListener('change', reloadTasks);
reset.addEventListener('click', async () => {
  await fetch('/demo/reset', { method: 'POST' });
  filter.value = 'all';
  await reloadTasks();
});

async function toggleTask(id, completed) {
  await api.updateTask(id, { completed });
  await reloadTasks();
}

async function reloadTasks() {
  const filters = filter.value === 'pending' ? { completed: false } : {};
  const data = await api.getTasks(filters);
  renderTasks(data.tasks, toggleTask);
}

await reloadTasks();
document.body.dataset.ready = 'yes';
