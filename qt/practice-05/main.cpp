#include "../report_snapshot.h"
#include <QApplication>
#include <QHBoxLayout>
#include <QRadioButton>
#include <QDate>
#include <QFormLayout>
#include <QLineEdit>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QTimer>

struct Draft {
    QString login, name, gender, passport, birthday, phone, email;
};

QString validate(const Draft &draft)
{
    auto matches = [](const QString &pattern, const QString &text) {
        return QRegularExpression(QRegularExpression::anchoredPattern(pattern)).match(text).hasMatch();
    };
    if (!matches("[A-Za-z0-9]{1,15}", draft.login)) return "Логин: до 15 латинских букв или цифр.";
    const auto names = draft.name.simplified().split(' ');
    if (names.size() != 3) return "Запишите фамилию, имя и отчество через пробел.";
    for (const auto &word : names) {
        if (!matches(R"(\p{Lu}\p{L}{0,14})", word)) return "Каждое слово ФИО начинается с заглавной буквы и содержит до 15 букв.";
    }
    if (draft.gender.isEmpty()) return "Выберите пол.";
    if (!matches(R"([0-9]{4} [0-9]{6})", draft.passport)) return "Формат паспорта: 4211 324521.";
    const auto date = QDate::fromString(draft.birthday, "dd.MM.yyyy");
    if (!date.isValid() || date.toString("dd.MM.yyyy") != draft.birthday || date > QDate::currentDate())
        return "Укажите существующую дату в формате ДД.ММ.ГГГГ.";
    if (!matches(R"(\+7-[0-9]{3}-[0-9]{3}-[0-9]{2}-[0-9]{2})", draft.phone))
        return "Формат телефона: +7-XXX-XXX-XX-XX.";
    if (draft.email.size() > 20 || !matches(R"([A-Za-z0-9]+(?:[._+-][A-Za-z0-9]+)*@[A-Za-z0-9-]+(?:\.[A-Za-z0-9-]+)*\.[A-Za-z]{2,})", draft.email))
        return "Введите корректный e-mail длиной не более 20 символов.";
    return {};
}

QString summary(const Draft &d)
{
    const auto names = d.name.simplified().split(' ');
    const auto passport = d.passport.split(' ');
    QString phone = "8" + d.phone.mid(2);
    phone.remove('-');
    const auto date = QDate::fromString(d.birthday, "dd.MM.yyyy");
    const auto birthday = QLocale(QLocale::Russian).toString(date, "d MMMM yyyy");
    return QString("Вы успешно зарегистрировали аккаунт %1. Ваше имя: %2, ваша фамилия: %3, "
                   "ваше отчество: %4. Ваш пол: %5. Серия Вашего паспорта: %6, номер: %7. "
                   "Вы родились %8. Ваш номер телефона: %9. Ваш e-mail: %10. Спасибо за регистрацию!")
        .arg(d.login, names[1], names[0], names[2], d.gender, passport[0], passport[1], birthday, phone, d.email);
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (app.arguments().contains("--self-test")) {
        Draft d{"student", "Иванов Иван Иванович", "Мужской", "4211 324521",
                "01.08.2005", "+7-900-000-00-00", "demo@example.ru"};
        bool ok = validate(d).isEmpty() && summary(d).contains("89000000000");
        d.birthday = "31.02.2005";
        return ok && !validate(d).isEmpty() ? 0 : 1;
    }
    QWidget window;
    window.setWindowTitle("ПР № 5 — форма регистрации");
    auto *form = new QFormLayout(&window);
    auto input = [&](const QString &label) {
        auto *edit = new QLineEdit;
        form->addRow(label, edit);
        return edit;
    };
    auto *login = input("Логин");
    auto *name = input("Фамилия, имя, отчество");
    auto *gender = new QHBoxLayout;
    auto *female = new QRadioButton("Женский");
    auto *male = new QRadioButton("Мужской");
    gender->addWidget(female);
    gender->addWidget(male);
    form->addRow("Пол", gender);
    auto *passport = input("Паспорт");
    auto *birthday = input("Дата рождения");
    auto *phone = input("Телефон");
    auto *email = input("E-mail");
    auto *submit = new QPushButton("Зарегистрироваться");
    form->addRow(submit);
    bool saved = true;
    const bool snapping = app.arguments().contains("--snapshot-dir");
    const auto dir = snapshotDirectory(app);
    QObject::connect(submit, &QPushButton::clicked, &window, [&] {
        Draft draft{login->text().trimmed(), name->text(),
                    male->isChecked() ? male->text() : (female->isChecked() ? female->text() : QString{}),
                    passport->text(), birthday->text(), phone->text(), email->text().trimmed()};
        const auto error = validate(draft);
        QMessageBox message(error.isEmpty() ? QMessageBox::Information : QMessageBox::Warning,
                            error.isEmpty() ? "Регистрация" : "Проверьте данные",
                            error.isEmpty() ? summary(draft) : error, QMessageBox::Ok, &window);
        if (snapping) {
            QTimer::singleShot(50, &message, [&] {
                saved = saved && captureResult(message, dir, error.isEmpty() ? "kr4-valid" : "kr4-invalid");
                message.accept();
            });
        }
        message.exec();
    });
    if (snapping) {
        window.resize(590, 290);
        login->setText("student");
        name->setText("Иванов Иван Иванович");
        male->setChecked(true);
        passport->setText("4211 324521");
        birthday->setText("01.08.2005");
        phone->setText("+7-900-000-00-00");
        email->setText("demo@example.ru");
        window.show();
        if (!captureResult(window, dir, "kr4-form")) return 1;
        submit->click();
        birthday->setText("31.02.2005");
        submit->click();
        return saved ? 0 : 1;
    }
    window.show();
    return app.exec();
}
