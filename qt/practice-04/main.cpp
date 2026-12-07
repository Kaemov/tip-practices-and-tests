#include "../report_snapshot.h"
#include <QApplication>
#include <QComboBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <cmath>

QString calculate(const QString &first, const QString &second, int operation, bool degrees)
{
    bool aOk = false, bOk = false;
    const double a = first.toDouble(&aOk);
    const double b = second.toDouble(&bOk);
    if (!aOk || !std::isfinite(a) || (operation < 4 && (!bOk || !std::isfinite(b))))
        return "Некорректное входное число";
    const double factor = std::acos(-1.0) / 180.0;
    const double angle = degrees ? a * factor : a;
    double result = 0;
    switch (operation) {
    case 0: result = a + b; break;
    case 1: result = a - b; break;
    case 2: result = a * b; break;
    case 3: if (b == 0) return "Деление на ноль"; result = a / b; break;
    case 4: result = std::sin(angle); break;
    case 5: result = std::cos(angle); break;
    case 6:
        if (std::abs(std::cos(angle)) < 1e-14) return "Тангенс не определён";
        result = std::tan(angle);
        break;
    case 7:
        if (std::abs(std::sin(angle)) < 1e-14) return "Котангенс не определён";
        result = std::cos(angle) / std::sin(angle);
        break;
    case 8: result = std::asin(a); break;
    case 9: result = std::acos(a); break;
    }
    if (degrees && operation >= 8) result /= factor;
    if (!std::isfinite(result)) return "Результат не является конечным числом";
    if (operation >= 4 && std::abs(result) < 1e-14) result = 0;
    return QString::number(result, 'g', 12);
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (app.arguments().contains("--self-test")) {
        return calculate("30", "", 4, true) == "0.5"
            && calculate("0.5", "", 8, true) == "30"
            && calculate("1", "0", 3, true) == "Деление на ноль"
            && calculate("2", "", 9, false).startsWith("Результат") ? 0 : 1;
    }
    QWidget window;
    window.setWindowTitle("ПР № 4 — вещественные числа");
    auto *form = new QFormLayout(&window);
    auto *a = new QLineEdit;
    auto *b = new QLineEdit;
    auto *combo = new QComboBox;
    combo->addItems({"+", "-", "×", "÷", "sin", "cos", "tan", "cot", "asin", "acos"});
    auto *units = new QHBoxLayout;
    auto *degrees = new QRadioButton("Градусы");
    auto *radians = new QRadioButton("Радианы");
    degrees->setChecked(true);
    units->addWidget(degrees);
    units->addWidget(radians);
    auto *run = new QPushButton("Вычислить");
    auto *result = new QLabel;
    form->addRow("Число A", a);
    form->addRow("Число B", b);
    form->addRow("Операция", combo);
    form->addRow("Единицы", units);
    form->addRow(run);
    form->addRow("Результат", result);
    QObject::connect(combo, &QComboBox::currentIndexChanged, &window, [=](int index) {
        b->setEnabled(index < 4);
    });
    QObject::connect(run, &QPushButton::clicked, &window, [=] {
        result->setText(calculate(a->text(), b->text(), combo->currentIndex(), degrees->isChecked()));
    });
    if (app.arguments().contains("--snapshot-dir")) {
        const auto dir = snapshotDirectory(app);
        window.resize(560, 220);
        a->setText("30");
        combo->setCurrentIndex(4);
        run->click();
        const bool sin = result->text() == "0.5" && captureResult(window, dir, "kr3-sin");
        radians->setChecked(true);
        a->setText("2");
        combo->setCurrentIndex(8);
        run->click();
        return sin && result->text().startsWith("Результат")
            && captureResult(window, dir, "kr3-domain") ? 0 : 1;
    }
    window.show();
    return app.exec();
}
