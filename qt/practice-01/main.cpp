#include "../report_snapshot.h"
#include "ui_mainwindow.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QMainWindow window;
    Ui::MainWindow ui;
    ui.setupUi(&window);
    window.resize(360, 140);
    if (app.arguments().contains("--snapshot-dir"))
        return captureResult(window, snapshotDirectory(app), "pr01") ? 0 : 1;
    window.show();
    if (app.arguments().contains("--self-test"))
        return window.isVisible() && ui.welcomeLabel->text() == "Первый проект на Qt Widgets" ? 0 : 1;
    return app.exec();
}
