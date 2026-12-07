#include <QHash>
#include <QMap>
#include <QSet>
#include <QStringList>
#include <QTextStream>

int main()
{
    QMap<QString, int> grades{{"Иванов", 4}, {"Петров", 5}};
    grades.insert("Данилов", 3);
    grades["Иванов"] = 5;
    const auto fallback = grades.value("Сидоров", 0);
    const bool removed = grades.remove("Данилов") == 1;
    QSet<QString> passed;
    QHash<int, QString> byId{{1, "Иванов"}, {2, "Петров"}};
    QTextStream out(stdout);
    for (auto it = grades.cbegin(); it != grades.cend(); ++it) {
        out << it.key() << ": " << it.value() << Qt::endl;
        if (it.value() >= 3) passed.insert(it.key());
    }
    QStringList names(passed.begin(), passed.end());
    names.sort();
    out << "Сдали: " << names.join(", ") << "\nСтудент 2: " << byId.value(2) << Qt::endl;
    return grades.size() == 2 && grades.value("Иванов") == 5 && fallback == 0
        && removed && passed.size() == 2 && byId.contains(2) ? 0 : 1;
}
