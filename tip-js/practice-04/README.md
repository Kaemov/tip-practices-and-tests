# Практическая работа № 4. Форма и localStorage

## Задание

Проверить два названия для задачи 20 с высоким приоритетом. В первом есть лишние пробелы по краям, второе состоит только из пробелов.

Добавить задачу 20 «Изучить localStorage» и перезагрузить страницу. Сравнить список с содержимым хранилища.

## Решение

Метод trim удаляет пробелы по краям строки. Длину проверяю после очистки, иначе строка из трёх пробелов прошла бы проверку на пустое значение.

После проверки формы сохраняю обновлённый массив в формате JSON. При открытии страницы loadTasks читает его из localStorage.

[validation.mjs](validation.mjs)

~~~js
export function validateTaskDraft(draft, tasks) {
  const title = typeof draft.title === 'string' ? draft.title.trim() : '';
  const errors = {};
  if (!title || title.length > 100) {
    errors.title = 'Введите название длиной от 1 до 100 символов.';
  }
  const id = Number(draft.id);
  if (!Number.isSafeInteger(id) || id < 1 || tasks.some(task => task.id === id)) {
    errors.id = 'Укажите свободный положительный ID.';
  }
  if (!['low', 'medium', 'high'].includes(draft.priority)) {
    errors.priority = 'Выберите приоритет.';
  }
  if (Object.keys(errors).length) return { ok: false, errors };
  return {
    ok: true,
    value: { id, title, priority: draft.priority, completed: false }
  };
}
~~~

[storage.mjs](storage.mjs)

~~~js
export const storageKey = 'tip-js-practice-04:demo';

export function saveTasks(tasks) {
  localStorage.setItem(storageKey, JSON.stringify({ version: 1, tasks }));
}

export function loadTasks(initialTasks) {
  try {
    const saved = JSON.parse(localStorage.getItem(storageKey));
    if (saved?.version === 1 && Array.isArray(saved.tasks)) return saved.tasks;
  } catch {
    return initialTasks;
  }
  return initialTasks;
}
~~~

[storage-app.mjs](storage-app.mjs)

~~~js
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
~~~

## Результат

После проверки получил «Изучить localStorage». Для второго получены ok = false и сообщение в errors.title.

![Проверка названия задачи](result-1.png)

После перезагрузки задача 20 осталась в списке. В хранилище у неё priority = high и completed = false.

![Сохранение в localStorage](result-2.png)
