# Практическая работа № 2. Отбор задач и изменение статуса

## Задание

Из четырёх задач выбрать те, у которых completed равен false. Повторить проверку с пустым массивом.

Отметить задачу 4 выполненной, сохранив исходный массив. Проверить обращение к задаче 777.

## Решение

Метод filter создаёт массив из элементов, прошедших проверку. Порядок задач сохраняется. Отдельная ветка для пустого списка не нужна.

После поиска по id копирую массив методом slice. В копии заменяю найденную задачу новым объектом. Если findIndex вернул −1, функция сообщает об ошибке.

[tasks.mjs](tasks.mjs)

~~~js
export const demoTasks = [
   { id: 1, title: 'Проверить расписание', completed: true },
   { id: 4, title: 'Подготовить отчёт', completed: false },
   { id: 7, title: 'Повторить JavaScript', completed: false },
   { id: 10, title: 'Разобрать конспект', completed: true }
];

export function getPendingTasks(tasks) {
  return tasks.filter(task => task.completed === false);
}

export function setTaskCompleted(tasks, id, completed) {
  if (!Array.isArray(tasks) || !Number.isSafeInteger(id) ||
      id <= 0 || typeof completed !== 'boolean') {
    return { ok: false, error: 'Неверные аргументы.' };
  }
  const index = tasks.findIndex(task => task?.id === id);
  if (index === -1) return { ok: false, error: 'Задача не найдена.' };

    const updatedTasks = tasks.slice();
    updatedTasks[index] = { ...tasks[index], completed };
    return { ok: true, tasks: updatedTasks };
}
~~~

[check.mjs](check.mjs)

~~~js
import { demoTasks, getPendingTasks, setTaskCompleted } from './tasks.mjs';

console.log('demoTasks → id', getPendingTasks(demoTasks).map(task => task.id));
console.log('[] →', getPendingTasks([]));

const result = setTaskCompleted(demoTasks, 4, true);
console.log('id = 4, статус в исходном массиве:', demoTasks[1].completed);
console.log('id = 4, статус в новом массиве:', result.tasks[1].completed);

const missing = setTaskCompleted(demoTasks, 777, true);
console.log('id = 777 →', missing);
console.log('После отказа, исходный id = 4:', demoTasks[1].completed);
~~~

## Результат

Из четырёх задач остались две с id 4 и 7. Для пустого массива функция вернула [].

![Отбор невыполненных задач](result-1.png)

Проверил задачу 4 в обоих массивах. В копии статус стал true, в исходном списке остался false. Задача 777 не найдена.

![Изменение статуса задачи](result-2.png)
