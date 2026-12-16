#include <QCoreApplication>
#include <QDataStream>
#include <QFile>
#include <QSaveFile>
#include <QTemporaryDir>
#include <QTextStream>

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    QTemporaryDir temporary;
    if (!temporary.isValid()) return 1;
    const QString path = temporary.filePath("data.bin");
    {
        QSaveFile file(path);
        if (!file.open(QIODevice::WriteOnly)) return 1;
        QDataStream out(&file);
        out.setVersion(QDataStream::Qt_6_8);
        out << QString("Строка Qt") << qint32(25) << 17.2;
        if (out.status() != QDataStream::Ok || !file.commit()) return 1;
    }
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) return 1;
    QString text;
    qint32 number = 0;
    double decimal = 0;
    QDataStream in(&file);
    in.setVersion(QDataStream::Qt_6_8);
    in >> text >> number >> decimal;
    if (in.status() != QDataStream::Ok || text != "Строка Qt" || number != 25 || decimal != 17.2) return 1;
    QTextStream(stdout) << text << " | " << number << " | " << decimal << Qt::endl;
}
