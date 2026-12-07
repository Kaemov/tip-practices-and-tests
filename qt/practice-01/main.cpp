#include <QApplication>
#include <QLabel>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QLabel window("Первый проект на Qt Widgets");
    window.setWindowTitle("Практическая работа № 1");
    window.setAlignment(Qt::AlignCenter);
    window.resize(360, 140);
    window.show();
    if (app.arguments().contains("--self-test"))
        return window.isVisible() ? 0 : 1;
    return app.exec();
}
