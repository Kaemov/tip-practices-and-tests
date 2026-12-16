#!/bin/sh
set -eu
cd "$(dirname "$0")"
docker compose up --build -d --wait
if ! docker compose exec -T db psql -U student -d tasks -Atc "SELECT 1 FROM pg_database WHERE datname='tasks_test'" | grep -q 1; then
  docker compose exec -T db createdb -U student tasks_test
fi
docker compose exec -T app npm --prefix practice-13 run test:integration
docker ps --filter label=com.docker.compose.project=practice-14 --format 'table {{.Names}}\t{{.Image}}\t{{.Status}}'
curl -fsS http://127.0.0.1:5505/api/health
echo
docker compose logs --no-log-prefix --tail 2 app
