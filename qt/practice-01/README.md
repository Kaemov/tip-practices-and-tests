# Практическая работа № 1. Первый проект на Qt Widgets

Каемов Егор Владиславович, ЭФБО-16-25

## Условие

Создать в Qt Creator проект Qt Widgets на CMake и запустить главное окно.

## Решение

В main.cpp создаётся QApplication и главное окно QMainWindow. Разметка окна лежит в mainwindow.ui. После setupUi() вызывается show(), а app.exec() запускает цикл событий.

## Проверка

Открывается окно с надписью «Первый проект на Qt Widgets». Этот текст проверяет режим --self-test.

![Окно программы при проверке](../evidence/practice-01.png)

## Запуск

После сборки проекта из корня репозитория запустить `./build/practice_01`. В Qt Creator выбрать цель `practice_01`.

[Исходник](main.cpp)
 · [Форма Qt Designer](mainwindow.ui)
