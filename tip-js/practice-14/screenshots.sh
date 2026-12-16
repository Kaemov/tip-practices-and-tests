#!/bin/bash
set -eu
mkdir -p screens
export LANG=C.UTF-8
capture() {
  export TARGET="$PWD/screens/$1.png" COMMAND="$3"
  xterm -u8 -fa 'DejaVu Sans Mono' -fs 12 -geometry "88x$2" -bg white -fg black -e bash -c '
    set -e
    echo "$ $COMMAND"
    eval "$COMMAND"
    sleep 1
    import -window "$WINDOWID" "$TARGET"
  '
  test -s "$TARGET"
}
capture 1 13 "docker compose exec -T app node --test --test-reporter=spec --test-name-pattern=Откат practice-13/tests/postgres.test.js"
capture 2 16 "docker compose exec -T app node --test --test-reporter=spec practice-13/tests/postgres.test.js"
capture 3 6 "docker ps --format 'table {{.Names}}\\t{{.Image}}\\t{{.Status}}' --filter label=com.docker.compose.service"
capture 4 8 'curl -fsS http://127.0.0.1:5505/api/health; echo; docker compose logs --no-log-prefix --tail 1 app'
