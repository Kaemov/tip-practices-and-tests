import assert from 'node:assert/strict';
import { validateTaskDraft } from './validation.mjs';
const tasks = [];
const draft = { id: '20', priority: 'high' };

const valid = validateTaskDraft({ ...draft, title: ' Изучить localStorage ' }, tasks);
const blank = validateTaskDraft({ ...draft, title: ' ' }, tasks);
assert.equal(valid.ok, true);
assert.equal(valid.value.title, 'Изучить localStorage');
assert.equal(blank.ok, false);
assert.ok(blank.errors.title);
console.log('title = " Изучить localStorage "');
console.log(JSON.stringify({ ok: valid.ok, title: valid.value.title }));
console.log('title = " "');
console.log(JSON.stringify(blank));
