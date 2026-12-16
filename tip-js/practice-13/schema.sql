CREATE TABLE IF NOT EXISTS tasks (
  id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
  title text NOT NULL CHECK (length(trim(title)) BETWEEN 1 AND 100),
  completed boolean NOT NULL DEFAULT false
);

CREATE TABLE IF NOT EXISTS events (
  id integer GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
  task_id integer NOT NULL REFERENCES tasks(id) ON DELETE CASCADE,
  action text NOT NULL CHECK (action IN ('created', 'updated'))
);
