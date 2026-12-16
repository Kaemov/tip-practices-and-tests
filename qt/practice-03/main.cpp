#include "../report_snapshot.h"
#include <QApplication>
#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

QString calculate(const QString &left, const QString &right, int leftBase,
                  int rightBase, int outBase, const QString &op)
{
    bool leftOk, rightOk;
    const auto a = left.trimmed().toInt(&leftOk, leftBase);
    const auto b = right.trimmed().toInt(&rightOk, rightBase);
    if (!leftOk || !rightOk) return "Некорректное число для выбранной системы";
    if (op == "/" && b == 0) return "Деление на ноль";
    const qint64 value = a;
    qint64 result = 0;
    if (op == "+") result = value + b;
    if (op == "-") result = value - b;
    if (op == "*") result = value * b;
    if (op == "/") result = value / b;
    const auto magnitude = result < 0 ? -result : result;
    return (result < 0 ? "-" : "") + QString::number(magnitude, outBase).toUpper();
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (app.arguments().contains("--self-test")) {
        return calculate("AF", "1", 16, 2, 16, "+") == "B0"
            && calculate("2", "1", 2, 2, 10, "+").startsWith("Некорректное") ? 0 : 1;
    }
    QWidget window;
    window.setWindowTitle("ПР № 3 — системы счисления");
    auto *form = new QFormLayout(&window);
    auto addBase = [&](const QString &name) {
        auto *combo = new QComboBox;
        for (int base : {2, 8, 10, 16}) combo->addItem(QString::number(base), base);
        combo->setCurrentIndex(2);
        form->addRow(name, combo);
        return combo;
    };
    auto *a = new QLineEdit;
    auto *b = new QLineEdit;
    form->addRow("Первое число", a);
    auto *baseA = addBase("Основание первого числа");
    form->addRow("Второе число", b);
    auto *baseB = addBase("Основание второго числа");
    auto *baseOut = addBase("Основание результата");
    auto *operatorBox = new QComboBox;
    operatorBox->addItems({"+", "-", "*", "/"});
    form->addRow("Операция", operatorBox);
    auto *button = new QPushButton("Вычислить");
    auto *result = new QLabel;
    form->addRow(button);
    form->addRow("Результат", result);
    QObject::connect(button, &QPushButton::clicked, &window, [=] {
        result->setText(calculate(a->text(), b->text(), baseA->currentData().toInt(),
                                 baseB->currentData().toInt(), baseOut->currentData().toInt(),
                                 operatorBox->currentText()));
    });
    if (app.arguments().contains("--snapshot-dir")) {
        const auto dir = snapshotDirectory(app);
        window.resize(600, 265);
        a->setText("AF");
        b->setText("1");
        baseA->setCurrentIndex(3);
        baseB->setCurrentIndex(0);
        baseOut->setCurrentIndex(3);
        button->click();
        const bool converted = result->text() == "B0" && captureResult(window, dir, "kr2-bases");
        b->setText("2");
        button->click();
        return converted && result->text().startsWith("Некорректное")
            && captureResult(window, dir, "kr2-invalid") ? 0 : 1;
    }
    window.show();
    return app.exec();
}
