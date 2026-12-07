#include "../report_snapshot.h"
#include <QApplication>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QWidget>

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
    QWidget window;
    window.setWindowTitle("ПР № 2 — калькулятор");
    auto *form = new QFormLayout(&window);
    auto *left = new QLineEdit;
    auto *right = new QLineEdit;
    auto *result = new QLabel;
    auto *buttons = new QHBoxLayout;
    form->addRow("Первое число", left);
    form->addRow("Второе число", right);
    for (const QString &op : {QString("+"), QString("-"), QString("*"), QString("/")}) {
        auto *button = new QPushButton(op);
        buttons->addWidget(button);
        QObject::connect(button, &QPushButton::clicked, &window, [=] {
            bool leftOk, rightOk;
            const auto a = left->text().toInt(&leftOk);
            const auto b = right->text().toInt(&rightOk);
            result->setText(leftOk && rightOk ? calculate(a, b, op) : "Введите два целых числа");
        });
    }
    form->addRow(buttons);
    form->addRow("Результат", result);
    if (app.arguments().contains("--self-test")) {
        left->setText("12");
        right->setText("5");
        qobject_cast<QPushButton *>(buttons->itemAt(0)->widget())->click();
        return result->text() == "17" && calculate(12, 5, "-") == "7"
            && calculate(12, 5, "*") == "60" && calculate(12, 4, "/") == "3"
            && calculate(1, 0, "/") == "Деление на ноль" ? 0 : 1;
    }
    if (app.arguments().contains("--snapshot-dir")) {
        const auto dir = snapshotDirectory(app);
        window.resize(550, 170);
        left->setText("12");
        right->setText("5");
        qobject_cast<QPushButton *>(buttons->itemAt(2)->widget())->click();
        const bool product = result->text() == "60" && captureResult(window, dir, "kr1-product");
        right->setText("0");
        qobject_cast<QPushButton *>(buttons->itemAt(3)->widget())->click();
        return product && result->text() == "Деление на ноль" && captureResult(window, dir, "kr1-zero") ? 0 : 1;
    }
    window.show();
    return app.exec();
}
