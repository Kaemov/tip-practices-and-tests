# Практические работы по Qt

В каждой папке есть условие, программа и пример проверки.

Откройте qt/CMakeLists.txt в Qt Creator. Выберите комплект Qt 6.8 или новее с модулями Widgets, Network, WebSockets и HttpServer. Для запуска выберите цель от practice_01 до practice_14.

Сборка из корня репозитория

```sh
cmake -S qt -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

В работе № 12 программа сама запускает сервер на свободном локальном порту. Данные хранятся до закрытия окна.
