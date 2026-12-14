/* Практическая работа № 9. Проверка GET и POST на сервере
Для GET /api/tasks?completed=true сравнил параметр со строкой 'true'
и отобрал выполненные задачи. Получил код 200 и записи с id 1 и 10.
Затем отправил POST /api/tasks с пустым названием. Сервер вернул 400
и сообщение «Введите название задачи.» в errors.title. Запись не добавилась.
*/

export function readTasks(tasks, params) {
  const completed = params.get('completed');
  const priority = params.get('priority');
  if (completed !== null && !['true', 'false'].includes(completed)) {
    return { status: 400, body: { errors: { completed: 'Ожидается true или false.' } } };
  }
  const data = tasks.filter(task =>
    (completed === null || task.completed === (completed === 'true')) &&
    (priority === null || task.priority === priority)
  );
  return { status: 200, body: data };
}

export function createTask(tasks, draft) {
  const title = typeof draft?.title === 'string' ? draft.title.trim() : '';
  if (!title) {
    return {
      status: 400,
      body: { errors: { title: 'Введите название задачи.' } }
    };
  }
  const id = Math.max(0, ...tasks.map(task => task.id)) + 1;
  const task = { id, title, completed: false, priority: 'medium' };
  tasks.push(task);
  return { status: 201, body: task };
}
