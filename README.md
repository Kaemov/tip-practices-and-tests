# Технологии индустриального программирования

[КР № 1–4 по бланкам «ТИП (3 семестр)» и соответствующие практики № 1–12](tip-js). В этом разделе находятся отчёты Word, исходники и команды запуска для JavaScript, React, Node.js и SQLite.

## Материалы по Qt

| № | Практическая работа | Исходник | Отчёт |
| --- | --- | --- | --- |
| 1 | Первый проект Qt Widgets | [Код](qt/practice-01/main.cpp) | [Проверка](qt/practice-01/README.md) |
| 2 | Интерфейс и операции калькулятора | [Код](qt/practice-02/main.cpp) | [Проверка](qt/practice-02/README.md) |
| 3 | Целые числа и системы счисления | [Код](qt/practice-03/main.cpp) | [Проверка](qt/practice-03/README.md) |
| 4 | Вещественные числа и тригонометрия | [Код](qt/practice-04/main.cpp) | [Проверка](qt/practice-04/README.md) |
| 5 | QString и форма регистрации | [Код](qt/practice-05/main.cpp) | [Проверка](qt/practice-05/README.md) |
| 6 | Именованные группы регулярного выражения | [Код](qt/practice-06/main.cpp) | [Проверка](qt/practice-06/README.md) |
| 7 | Текстовый редактор, потоки и выбор файла | [Код](qt/practice-07/main.cpp) | [Проверка](qt/practice-07/README.md) |
| 8 | Запись и чтение двоичного потока | [Код](qt/practice-08/main.cpp) | [Проверка](qt/practice-08/README.md) |
| 9 | Запись и чтение JSON | [Код](qt/practice-09/main.cpp) | [Проверка](qt/practice-09/README.md) |
| 10 | Функции, процедуры и передача параметров | [Код](qt/practice-10/main.cpp) | [Проверка](qt/practice-10/README.md) |
| 11 | Указатели и разыменование | [Код](qt/practice-11/main.cpp) | [Проверка](qt/practice-11/README.md) |
| 12 | REST-клиент и локальный тестовый сервер | [Код](qt/practice-12/main.cpp) | [Проверка](qt/practice-12/README.md) |
| 13 | Базовые контейнеры QList | [Код](qt/practice-13/main.cpp) | [Проверка](qt/practice-13/README.md) |
| 14 | QMap, QSet и QHash | [Код](qt/practice-14/main.cpp) | [Проверка](qt/practice-14/README.md) |

## Контрольные работы

| № | Тема | Отчёт | Цель сборки |
| --- | --- | --- | --- |
| 1 | Простой калькулятор | [Word](controls/kr01-qt.docx) | `practice_02` |
| 2 | Калькулятор с системами счисления | [Word](controls/kr02-qt.docx) | `practice_03` |
| 3 | Вещественные числа и тригонометрия | [Word](controls/kr03-qt.docx) | `practice_04` |
| 4 | Проверка полей формы регистрации | [Word](controls/kr04-qt.docx) | `practice_05` |



## Запуск

Для проекта нужны Qt 6.8+ с модулями Widgets, Network и HttpServer, CMake 3.21+ и компилятор C++17. В Qt Creator откройте `qt/CMakeLists.txt` и выберите нужную цель сборки. Из терминала можно выполнить:

```sh
qt-cmake -S qt -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```


