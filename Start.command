#!/bin/bash
export PATH="/usr/local/bin:/opt/homebrew/bin:/Applications/Docker.app/Contents/Resources/bin:$PATH"
cd "$(dirname "$0")/tip-js" || exit 1

stop_server() {
  if [ -n "$server_pid" ]; then
    kill "$server_pid" 2>/dev/null
    wait "$server_pid" 2>/dev/null
    server_pid=''
  fi
}
trap stop_server EXIT
trap 'exit 130' INT TERM

web_task() {
  local port url page
  port=$((5500 + $1))
  page='/api/tasks'
  case "$1" in
    3) page='/practice-03/index.html' ;;
    4) page='/?mode=storage' ;;
    6) page='/?mode=api' ;;
    7) page='/?mode=react' ;;
    8) page='/?mode=async' ;;
    9) port=5505; page='/api/tasks?completed=true' ;;
  esac
  if curl -s --max-time 1 "http://127.0.0.1:$port/" >/dev/null; then
    echo "Порт $port уже занят. Если запущены работы 13–14, выберите 15."
    return 1
  fi
  url="http://127.0.0.1:$port"
  node "$(printf 'practice-%02d/start.mjs' "$1")" "$port" &
  server_pid=$!
  for ((i=0;i<60;i++)); do
    sleep .1
    kill -0 "$server_pid" 2>/dev/null || { echo "Не удалось запустить сервер. Проверьте порт $port."; return 1; }
    curl -fs "$url$page" >/dev/null && break
  done
  curl -fsS "$url$page" >/dev/null || return 1
  case "$1" in
    4) node practice-04/check-2-1.mjs || return 1 ;;
    5) node practice-05/check-client.mjs list && node practice-05/check-client.mjs error || return 1 ;;
    9) curl -fsS "$url$page" || return 1; echo ;;
    10) curl -fsS -X PATCH "$url/api/tasks/4" -H 'Content-Type: application/json' -d '{"completed":true}' || return 1; echo ;;
  esac
  echo "$url$page"
  if [ "$batch" != yes ]; then
    open "$url$page"
    read -r -p "Нажмите Enter, чтобы остановить сервер. " _
  fi
}
run_task() {
  case "$1" in
    1) node practice-01/progress.js ;;
    2) node practice-02/check.mjs ;;
    3|4|5|6|7|8|9|10) web_task "$1" ;;
    11) cat practice-11/{01_schema,seed,03_queries}.sql | sqlite3 -bail -header -column :memory: ;;
    12) node practice-12/check-query.mjs && node --test practice-12/store.test.mjs ;;
    13|14)
      if ! command -v docker >/dev/null; then
        echo "Для практик 13 и 14 нужен Docker Desktop для Apple Silicon."
        if [ -f "$HOME/Downloads/Docker.dmg" ]; then
          echo "Откройте Docker.dmg в Загрузках и перенесите Docker в Программы."
        else
          read -r -p "Скачать Docker Desktop с сайта Docker? [y/N] " answer
          [ "$answer" = y ] && open 'https://desktop.docker.com/mac/main/arm64/Docker.dmg'
        fi
        return 1
      fi
      docker info >/dev/null 2>&1 || { echo "Запустите Docker Desktop и дождитесь его готовности."; return 1; }
      if [ "$1" = 13 ]; then
        sh practice-14/check.sh || return 1
      else
        docker compose -f practice-14/compose.yaml up --build -d --wait || return 1
      fi
      echo "http://127.0.0.1:5505/api/health"
      open http://127.0.0.1:5505/api/health
      echo "Для остановки контейнеров выберите 15."
      ;;
    15) docker compose -f practice-14/compose.yaml down ;;
    16) open reports ;;
    *) echo "Выберите пункт от 0 до 16."; return 1 ;;
  esac
}
if [ "$#" -gt 0 ]; then
  batch=yes
  run_task "$1"
  exit $?
fi
while true; do
  echo
  echo "ТИП • 1–14 — номер практики"
  echo "15 — остановить Docker для этих работ"
  echo "16 — открыть отчёты    0 — выход"
  read -r -p "Ваш выбор > " number || exit 0
  [ "$number" = 0 ] && exit 0
  run_task "$number"
  stop_server
done
