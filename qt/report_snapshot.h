#pragma once

#include <QApplication>
#include <QDir>
#include <QFont>
#include <QWidget>

inline QDir snapshotDirectory(const QApplication &app)
{
    const auto args = app.arguments();
    const auto index = args.indexOf("--snapshot-dir");
    return QDir(index >= 0 ? args.value(index + 1) : QString());
}

inline bool captureResult(QWidget &window, const QDir &dir, const QString &name)
{
    window.setFont(QFont("Arial", 13));
    window.show();
    QApplication::processEvents();
    return window.grab().save(dir.filePath(name + ".png"));
}
