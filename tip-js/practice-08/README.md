# Практическая работа № 8. Загрузка задач в React

## Задание

Вынести запрос в хук useTaskData. Вывести в консоль признак загрузки и размер списка до и после ответа API.

## Решение

Сначала список пуст, а isLoading равен true. После ответа хук обновляет состояние. Флаг active не даёт применить устаревший ответ после очистки эффекта.

[useTaskData.mjs](useTaskData.mjs)

~~~js
const { useEffect, useState } = React;

export function useTaskData(api) {
  const [state, setState] = useState({
    tasks: [], isLoading: true, error: null
  });

  useEffect(() => {
    let active = true;
    async function load() {
      try {
        const { tasks } = await api.getTasks();
        if (active) setState({ tasks, isLoading: false, error: null });
      } catch (error) {
        if (active) setState({ tasks: [], isLoading: false, error });
      }
    }
    load();
    return () => { active = false; };
  }, [api]);

  useEffect(() => {
    console.log(state.isLoading, state.tasks.length);
  }, [state.isLoading, state.tasks.length]);
  return state;
}
~~~

## Результат

До ответа в консоли появилось true 0, после ответа — false 6. Приложение получило шесть задач.

![Загрузка данных в React](result-1.png)
