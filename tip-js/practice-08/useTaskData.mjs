/* Практическая работа № 8. Загрузка задач в React
Вынес запрос к API в хук useTaskData. Для проверки вывел в консоль
isLoading и длину массива задач.
До ответа получил true 0, после ответа — false 6. Загрузка завершилась,
в списке появилось шесть задач.
*/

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
