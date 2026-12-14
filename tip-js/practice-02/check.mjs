import { demoTasks, getPendingTasks, setTaskCompleted } from './tasks.mjs';

console.log('demoTasks → id', getPendingTasks(demoTasks).map(task => task.id));
console.log('[] →', getPendingTasks([]));

const result = setTaskCompleted(demoTasks, 4, true);
console.log('id = 4, статус в исходном массиве:', demoTasks[1].completed);
console.log('id = 4, статус в новом массиве:', result.tasks[1].completed);

const missing = setTaskCompleted(demoTasks, 777, true);
console.log('id = 777 →', missing);
console.log('После отказа, исходный id = 4:', demoTasks[1].completed);
