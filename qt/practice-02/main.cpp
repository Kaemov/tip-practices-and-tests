#include "../report_snapshot.h"
#include "ui_mainwindow.h"

QString calculate(int a, int b, const QString &operation)
{
    const qint64 left = a;
    if (operation == "+") return QString::number(left + b);
    if (operation == "-") return QString::number(left - b);
    if (operation == "*") return QString::number(left * b);
    return b == 0 ? QString("Деление на ноль") : QString::number(left / b);
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QMainWindow window;
    Ui::MainWindow ui;
    ui.setupUi(&window);
    auto *left = ui.firstNumber;
    auto *right = ui.secondNumber;
    auto *result = ui.resultValue;
    auto connectOperation = [&](QPushButton *button, const QString &operation) {
        QObject::connect(button, &QPushButton::clicked, &window, [=] {
            bool leftOk, rightOk;
            const auto a = left->text().toInt(&leftOk);
            const auto b = right->text().toInt(&rightOk);
            result->setText(leftOk && rightOk ? calculate(a, b, operation)
                                               : "Введите два целых числа");
        });
    };
    connectOperation(ui.addButton, "+");
    connectOperation(ui.subtractButton, "-");
    connectOperation(ui.multiplyButton, "*");
    connectOperation(ui.divideButton, "/");
    if (app.arguments().contains("--self-test")) {
        left->setText("12");
        right->setText("5");
        ui.addButton->click();
        return result->text() == "17" && calculate(12, 5, "-") == "7"
            && calculate(12, 5, "*") == "60" && calculate(12, 4, "/") == "3"
            && calculate(1, 0, "/") == "Деление на ноль" ? 0 : 1;
    }
    if (app.arguments().contains("--snapshot-dir")) {
        const auto dir = snapshotDirectory(app);
        window.resize(550, 170);
        left->setText("12");
        right->setText("5");
        ui.multiplyButton->click();
        const bool product = result->text() == "60" && captureResult(window, dir, "kr1-product");
        right->setText("0");
        ui.divideButton->click();
        return product && result->text() == "Деление на ноль" && captureResult(window, dir, "kr1-zero") ? 0 : 1;
    }
    window.show();
    return app.exec();
}
