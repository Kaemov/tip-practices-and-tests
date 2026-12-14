/* Практическая работа № 5. Запросы к API
Запросил невыполненные задачи высокого приоритета. В строку запроса
передал completed=false и priority=high. Получил id 4, 13 и 34.
Количество записей совпало с meta.total (3).
Для id 999 сервер вернул 404. Проверка response.ok позволила обработать
этот ответ в catch и вывести тип ошибки http и код 404.
*/

export function createTaskClient(baseUrl) {
  async function requestJson(path, options) {
    const response = await fetch(new URL(path, baseUrl), options);
    if (!response.ok) {
      throw Object.assign(new Error('HTTP ' + response.status), {
        kind: 'http',
        status: response.status
      });
    }
    return response.json();
  }

  function getTasks(filters = {}) {
    const query = new URLSearchParams();
    for (const [key, value] of Object.entries(filters)) {
      if (value !== undefined) query.set(key, String(value));
    }
    return requestJson('/api/tasks?' + query);
  }

  function getTaskById(id) {
    return requestJson('/api/tasks/' + id);
  }

  function updateTask(id, changes) {
    return requestJson('/api/tasks/' + id, {
      method: 'PATCH',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify(changes)
    });
  }

  return { getTasks, getTaskById, updateTask };
}
