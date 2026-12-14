import assert from 'node:assert/strict';
import { buildListTasksQuery } from './query-builders.mjs';

const query = buildListTasksQuery({ completed: false });
assert.match(query.sql, /WHERE completed = \?/);
assert.deepEqual(query.params, [0]);
console.log(query.sql);
console.log('Параметры:', query.params);
