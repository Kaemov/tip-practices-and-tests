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
