export const draft = document.querySelector('#draft');
export const filter = document.querySelector('#filter');
export const reset = document.querySelector('#reset');
export const list = document.querySelector('#task-list');
document.querySelector('#filters').hidden = false;
document.querySelector('#tasks').hidden = false;

export function renderTasks(tasks, toggleTask) {
  list.replaceChildren(...tasks.map(task => {
    const row = document.createElement('li');
    row.dataset.id = task.id;
    if (toggleTask) {
      const control = document.createElement('input');
      control.type = 'checkbox';
      control.checked = task.completed;
      control.addEventListener('change', () => toggleTask(task.id, control.checked));
      row.append(control);
    }
    row.append('#' + task.id + ' ' + task.title + ' · ' + task.priority);
    return row;
  }));
}
