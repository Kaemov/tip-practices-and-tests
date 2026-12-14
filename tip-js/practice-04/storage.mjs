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
