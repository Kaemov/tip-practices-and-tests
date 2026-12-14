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
