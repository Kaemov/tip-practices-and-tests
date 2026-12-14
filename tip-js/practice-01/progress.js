function showProgress(totalTasks, completedTasks) {
  if (!Number.isInteger(totalTasks) || !Number.isInteger(completedTasks) ||
      totalTasks < 0 || totalTasks > 1000 ||
      completedTasks < 0 || completedTasks > totalTasks) {
    console.log('Ошибка: неверное количество задач.');
    return;
  }
  if (totalTasks === 0) {
    console.log('Задач пока нет');
    return;
  }
  const remaining = totalTasks - completedTasks;
  const progress = (completedTasks / totalTasks * 100).toFixed(1);
  let status = 'В работе';
  if (completedTasks === 0) status = 'Не начато';
  if (remaining === 0) status = 'Завершено';
  console.log(`Осталось: ${remaining}; прогресс: ${progress}%; ${status}`);
}

console.log('(12, 5)');
showProgress(12, 5);
console.log('(0, 0)');
showProgress(0, 0);
console.log('(5, 6)');
showProgress(5, 6);
