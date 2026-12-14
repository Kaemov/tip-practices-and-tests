/* Практическая работа № 2. Отбор задач и смена статуса
Через filter выбрал задачи с completed === false. Получил id 4 и 7.
Для пустого массива результат тоже пустой.
Затем отметил задачу 4 в копии массива. В исходном списке её статус остался
false. При попытке изменить задачу 777 получил «Задача не найдена».
*/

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

