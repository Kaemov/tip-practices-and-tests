#include "../report_snapshot.h"
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSaveFile>
#include <QTemporaryDir>
#include <QTextStream>
#include <QVBoxLayout>

bool saveText(const QString &path, const QString &text)
{
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
    QTextStream out(&file);
    out << text;
    out.flush();
    return out.status() == QTextStream::Ok && file.commit();
}

bool readText(const QString &path, QString &text)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
    QTextStream in(&file);
    text = in.readAll();
    return in.status() == QTextStream::Ok;
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (app.arguments().contains("--self-test")) {
        QTemporaryDir directory;
        QString result;
        const QString path = directory.filePath("text.txt");
        return directory.isValid() && saveText(path, "Первая\nВторая")
            && readText(path, result) && result == "Первая\nВторая" ? 0 : 1;
    }
    QWidget window;
    window.setWindowTitle("ПР № 7 — текстовый редактор");
    auto *layout = new QVBoxLayout(&window);
    auto *editor = new QPlainTextEdit;
    auto *open = new QPushButton("Открыть файл");
    auto *save = new QPushButton("Сохранить файл");
    layout->addWidget(editor);
    layout->addWidget(open);
    layout->addWidget(save);
    QObject::connect(open, &QPushButton::clicked, &window, [&] {
        const auto path = QFileDialog::getOpenFileName(&window, "Открыть", {}, "Текст (*.txt)");
        if (path.isEmpty()) return;
        QString contents;
        if (readText(path, contents)) editor->setPlainText(contents);
        else QMessageBox::warning(&window, "Ошибка", "Не удалось прочитать файл.");
    });
    QObject::connect(save, &QPushButton::clicked, &window, [&] {
        const auto path = QFileDialog::getSaveFileName(&window, "Сохранить", {}, "Текст (*.txt)");
        if (!path.isEmpty() && !saveText(path, editor->toPlainText()))
            QMessageBox::warning(&window, "Ошибка", "Не удалось записать файл.");
    });
    window.resize(520, 300);
    if (app.arguments().contains("--snapshot-dir")) {
        QTemporaryDir directory;
        const QString path = directory.filePath("text.txt");
        const QString sample = "Первая строка\nВторая строка";
        QString contents;
        if (!directory.isValid() || !saveText(path, sample) ||
            !readText(path, contents) || contents != sample) return 1;
        editor->setPlainText(contents);
        return captureResult(window, snapshotDirectory(app), "pr07") ? 0 : 1;
    }
    window.show();
    return app.exec();
}
