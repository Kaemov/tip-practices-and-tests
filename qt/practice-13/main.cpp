#include <QList>
#include <QStringList>
#include <QTextStream>

int main()
{
    QList<QString> groups{"ИПТИП", "ИНТЕГУ", "ИПТИП"};
    const auto first = groups.indexOf("ИПТИП");
    const auto last = groups.lastIndexOf("ИПТИП");
    const bool found = groups.contains("ИНТЕГУ");
    groups.prepend("ИРИ");
    groups.insert(2, "ИТ");
    groups.replace(2, "ИТУ");
    groups.move(2, 0);
    groups.removeLast();
    groups.append("ИПТИП");
    QList<int> numbers(4);
    int *data = numbers.data();
    for (qsizetype i = 0; i < numbers.size(); ++i) data[i] = int(i * 2);
    QTextStream out(stdout);
    for (qsizetype i = 0; i < groups.size(); ++i) out << i << ": " << groups.at(i) << Qt::endl;
    out << "ИПТИП до изменений: " << first << ", " << last << Qt::endl;
    return first == 0 && last == 2 && found && groups.first() == "ИТУ" && numbers.at(3) == 6 ? 0 : 1;
}
