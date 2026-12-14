# Практическая работа № 3. Фильтрация в браузере

## Задание

Выбрать «В работе», отметить задачу 4 выполненной и проверить список и процент выполнения.

## Решение

Обработчик change получает номер задачи из data-id, а новый статус — из checked. После изменения массива render заново применяет фильтр. Для расчёта процента учитываются все четыре задачи.

[app.mjs](app.mjs)

~~~js
import { demoTasks, getPendingTasks, setTaskCompleted } from '../practice-02/tasks.mjs';

let tasks = demoTasks;
const taskList = document.querySelector('#tasks');
const filter = document.querySelector('#filter');
const summary = document.querySelector('#summary');

function render() {
  const visible = filter.value === 'pending' ? getPendingTasks(tasks) : tasks;
  taskList.replaceChildren(...visible.map(task => {
    const row = document.createElement('li');
    const label = document.createElement('label');
    const checkbox = document.createElement('input');
    checkbox.type = 'checkbox';
    checkbox.dataset.id = task.id;
    checkbox.checked = task.completed;
    label.append(checkbox, ' #' + task.id + ' ' + task.title);
    row.append(label);
    return row;
  }));

  const count = tasks.length;
  const done = tasks.filter(task => task.completed).length;
  summary.textContent = 'Всего: ' + count + ' · Выполнено: ' + done +
    ' · Осталось: ' + (count - done) +
    ' · Прогресс: ' + (100 * done / count).toFixed(1) + '%';
}

taskList.addEventListener('change', event => {
  const checkbox = event.target;
  if (!checkbox.matches('input[type="checkbox"][data-id]')) return;

  const change = setTaskCompleted(tasks, Number(checkbox.dataset.id),
    checkbox.checked);
  if (!change.ok) {
    checkbox.checked = !checkbox.checked;
    return;
  }
  tasks = change.tasks;
  render();
});

filter.addEventListener('change', render);
render();
~~~

## Результат

В списке осталась задача 7. Выполнены три задачи из четырёх, поэтому индикатор показывает 75,0 %.

![Фильтрация в браузере](result-1.png)
