SELECT id, title, created_at
FROM tasks
WHERE completed = 0 AND priority = 'high'
ORDER BY created_at ASC, id ASC;
