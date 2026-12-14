# Практическая работа № 1. Расчёт прогресса

## Задание

Рассчитать остаток и процент выполнения для 12 задач, из которых сделано 5. Проверить пустой список и случай, когда выполненных задач больше общего числа.

## Решение

Сначала проверяю целые числа и допустимый диапазон. При нуле задач функция завершает работу до деления. Метод toFixed(1) оставляет один знак после точки.

[progress.js](progress.js)

~~~js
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
~~~

## Результат

Осталось 7 задач, выполнено 41,7 %. Для (0, 0) выведено «Задач пока нет», для (5, 6) — сообщение об ошибке.

![Расчёт прогресса](result-1.png)
