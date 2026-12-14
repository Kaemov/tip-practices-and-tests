import { demoTasks } from '../common/tasks.mjs';
import { validateTaskDraft } from './validation.mjs';
import { loadTasks, saveTasks } from './storage.mjs';
import { draft, filter, reset, renderTasks } from '../common/ui.mjs';

let tasks = loadTasks(demoTasks);
draft.hidden = false;
filter.addEventListener('change', render);
reset.addEventListener('click', () => {
  tasks = structuredClone(demoTasks);
  saveTasks(tasks);
  filter.value = 'all';
  render();
});

draft.addEventListener('submit', event => {
  event.preventDefault();
  const raw = Object.fromEntries(new FormData(draft));
  const result = validateTaskDraft(raw, tasks);
  if (!result.ok) return;
  tasks = [...tasks, result.value];
  saveTasks(tasks);
  render();
});

function render() {
  renderTasks(filter.value === 'pending'
    ? tasks.filter(task => !task.completed) : tasks);
}
render();
document.body.dataset.ready = 'yes';
