#include <QCoreApplication>
#include <QDate>
#include <QRegularExpression>
#include <QTextStream>

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    const QRegularExpression datePattern(R"(\A(?<day>[0-9]{2})/(?<month>[0-9]{2})/(?<year>[0-9]{4})\z)");
    auto parse = [&](const QString &text) {
        const auto match = datePattern.match(text);
        if (!match.hasMatch()) return QDate{};
        return QDate(match.captured("year").toInt(), match.captured("month").toInt(), match.captured("day").toInt());
    };
    if (app.arguments().contains("--self-test"))
        return parse("29/02/2024").isValid() && !parse("29/02/2025").isValid()
            && !parse("8/12/1985").isValid() ? 0 : 1;
    const auto text = app.arguments().value(1, "08/12/1985");
    QTextStream out(stdout);
    const auto date = parse(text);
    if (!date.isValid()) {
        out << "Некорректная дата. Формат ДД/ММ/ГГГГ." << Qt::endl;
        return 1;
    }
    out << "День: " << date.day() << ", месяц: " << date.month() << ", год: " << date.year() << Qt::endl;
}
