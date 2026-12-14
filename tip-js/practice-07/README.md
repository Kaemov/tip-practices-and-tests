# Практическая работа № 7. Фильтры в React

## Задание

Выбрать «Завершенные» и проверить активную кнопку и состав списка. Для пустой выборки предусмотреть сообщение.

## Решение

App хранит выбранный фильтр в useState. TaskFilters передаёт новое значение через onChange. TaskList получает отобранные задачи и строит элементы списка методом map.

[react-app.mjs](react-app.mjs)

~~~js
import { demoTasks } from '../common/tasks.mjs';
import { createTaskClient } from '../practice-05/client.mjs';
import { useTaskData } from '../practice-08/useTaskData.mjs';
const { createElement: h, useState } = React;

function TaskList({ tasks }) {
  if (tasks.length === 0) return h('p', null, 'Список задач пуст');
  return h('ul', null, tasks.map(task =>
    h('li', { key: task.id },
      (task.completed ? '✓ ' : '○ ') + task.title,
      h('small', null, ' · ID ' + task.id))
  ));
}

function TaskFilters({ value, onChange }) {
  const filters = [
    ['all', 'Все'], ['pending', 'В работе'], ['done', 'Завершенные']
  ];
  return h('div', null, filters.map(([id, label]) =>
    h('button', {
      key: id, 'aria-pressed': value === id, onClick: () => onChange(id)
    }, label)
  ));
}

function App({ tasks }) {
  const [filter, setFilter] = useState('all');
  const visible = filter === 'all' ? tasks :
    tasks.filter(task => task.completed === (filter === 'done'));
  return h(React.Fragment, null,
    h(TaskFilters, { value: filter, onChange: setFilter }),
    h('section', null, h(TaskList, { tasks: visible }))
  );
}

const api = createTaskClient(location.origin);

function AsyncApp() {
  const { tasks, isLoading, error } = useTaskData(api);
  if (isLoading) return h('p', null, 'Загрузка…');
  if (error) return h('p', { role: 'alert' }, error.message);
  return h(App, { tasks });
}

export function boot(mode) {
  const root = ReactDOM.createRoot(document.querySelector('#root'));
  root.render(mode === 'async' ? h(AsyncApp) : h(App, { tasks: demoTasks }));
}
~~~

## Результат

При активном фильтре «Завершенные» видны только задачи 1 и 10. Обе отмечены галочкой.

![Компоненты и фильтры React](result-1.png)
