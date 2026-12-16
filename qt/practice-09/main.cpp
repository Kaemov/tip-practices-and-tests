#include <QCoreApplication>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QTemporaryDir>
#include <QTextStream>

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    const QJsonObject student{
        {"name", "Иванов Иван"}, {"group", "ЭФБО-00-00"},
        {"exams", QJsonObject{{"русский язык", 80}, {"математика", 91}, {"информатика", 95}}},
        {"phoneNumbers", QJsonArray{"+7-900-000-00-00", "+7-900-000-00-01"}}
    };
    QTemporaryDir temporary;
    if (!temporary.isValid()) return 1;
    const auto path = temporary.filePath("student.json");
    {
        QSaveFile output(path);
        if (!output.open(QIODevice::WriteOnly)) return 1;
        const auto bytes = QJsonDocument(student).toJson();
        if (output.write(bytes) != bytes.size() || !output.commit()) return 1;
    }
    QFile input(path);
    if (!input.open(QIODevice::ReadOnly)) return 1;
    QJsonParseError error;
    const auto document = QJsonDocument::fromJson(input.readAll(), &error);
    if (error.error != QJsonParseError::NoError || !document.isObject() || document.object() != student) return 1;
    const auto record = document.object();
    const auto exams = record.value("exams").toObject();
    const auto phones = record.value("phoneNumbers").toArray();
    QTextStream out(stdout);
    out << record.value("name").toString() << ", " << record.value("group").toString() << Qt::endl;
    for (auto i = exams.constBegin(); i != exams.constEnd(); ++i)
        out << i.key() << ": " << i.value().toInt() << Qt::endl;
    for (const auto phone : phones) out << phone.toString() << Qt::endl;
}
