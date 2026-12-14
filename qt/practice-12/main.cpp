#include "../report_snapshot.h"
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QVBoxLayout>
#include <QEventLoop>
#include <QHash>
#include <QHttpServer>
#include <QHttpServerResponse>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTcpServer>
#include <QTextStream>
#include <QTimer>

using Response = QHttpServerResponse;
using Status = QHttpServerResponse::StatusCode;
using Method = QHttpServerRequest::Method;

class HttpClient {
    QNetworkAccessManager manager;
    QUrl base;
public:
    explicit HttpClient(const QUrl &url) : base(url) {}

    struct Result {
        int status;
        QByteArray payload;
    };

    Result send(const QByteArray &method, const QString &path, const QJsonObject &body = {})
    {
        QNetworkRequest request(base.resolved(QUrl(path)));
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        request.setTransferTimeout(4000);
        const QByteArray payload = body.isEmpty() ? QByteArray{} : QJsonDocument(body).toJson(QJsonDocument::Compact);
        auto *reply = manager.sendCustomRequest(request, method, payload);
        QEventLoop loop;
        QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
        if (!reply->isFinished()) loop.exec();
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        QByteArray response = reply->readAll();
        if (status == 0) response = reply->errorString().toUtf8();
        reply->deleteLater();
        return {status, response};
    }
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    QHash<QString, QJsonObject> records;
    QHttpServer server;
    const auto missing = [] { return Response(QJsonObject{{"error", "Запись не найдена"}}, Status::NotFound); };

    server.route("/register", Method::Get, [&] {
        QJsonArray result;
        for (const auto &record : records) result.append(record);
        return Response(result);
    });
    server.route("/register/<arg>", Method::Get, [&](const QString &login) {
        return records.contains(login) ? Response(records.value(login)) : missing();
    });
    server.route("/register", Method::Post, [&](const QHttpServerRequest &request) {
        auto record = QJsonDocument::fromJson(request.body()).object();
        const auto login = record.value("login").toString().trimmed();
        if (login.isEmpty()) return Response(QJsonObject{{"error", "Укажите логин"}}, Status::BadRequest);
        if (records.contains(login)) return Response(QJsonObject{{"error", "Логин занят"}}, Status::Conflict);
        record.insert("login", login);
        records.insert(login, record);
        return Response(record, Status::Created);
    });
    server.route("/register/<arg>", Method::Put, [&](const QString &login, const QHttpServerRequest &request) {
        if (!records.contains(login)) return missing();
        auto record = QJsonDocument::fromJson(request.body()).object();
        if (record.isEmpty()) return Response(QJsonObject{{"error", "Пустая запись"}}, Status::BadRequest);
        record.insert("login", login);
        records.insert(login, record);
        return Response(record);
    });
    server.route("/register/<arg>", Method::Delete, [&](const QString &login) {
        return records.remove(login) ? Response(Status::NoContent) : missing();
    });

    auto *listener = new QTcpServer(&server);
    if (!listener->listen(QHostAddress::LocalHost) || !server.bind(listener)) return 1;
    const QString address = QString("http://127.0.0.1:%1").arg(listener->serverPort());
    HttpClient client{QUrl(address)};
    if (app.arguments().contains("--self-test")) {
        QTimer::singleShot(0, &app, [&] {
            auto expect = [&](const QByteArray &method, const QString &path, int status,
                              const QJsonObject &body = {}, const QString &fio = {}) {
                const auto reply = client.send(method, path, body);
                QTextStream(stdout) << method << " " << path << " → " << reply.status << " "
                                    << reply.payload << Qt::endl;
                return reply.status == status && (fio.isEmpty() ||
                    QJsonDocument::fromJson(reply.payload).object().value("fio").toString() == fio);
            };
            const bool ok =
                expect("POST", "/register", 201, {{"login", "student"}, {"fio", "Иван"}}) &&
                expect("GET", "/register", 200) &&
                expect("GET", "/register/student", 200, {}, "Иван") &&
                expect("PUT", "/register/student", 200, {{"fio", "Иван Иванов"}}) &&
                expect("GET", "/register/student", 200, {}, "Иван Иванов") &&
                expect("DELETE", "/register/student", 204) &&
                expect("GET", "/register/student", 404);
            app.exit(ok ? 0 : 1);
        });
        return app.exec();
    }

    QWidget window;
    window.setWindowTitle("ПР № 12 — клиент регистрации");
    auto *layout = new QVBoxLayout(&window);
    auto *form = new QFormLayout;
    layout->addLayout(form);

    const QStringList keys{"login", "fio", "passport", "birthday", "phoneNumber", "email"};
    const QStringList labels{"Логин", "ФИО", "Паспорт", "Дата рождения", "Телефон", "E-mail"};
    QList<QLineEdit *> inputs;
    for (const auto &label : labels) {
        auto *input = new QLineEdit;
        form->addRow(label, input);
        inputs.append(input);
    }
    auto *gender = new QHBoxLayout;
    auto *female = new QRadioButton("Женский");
    auto *male = new QRadioButton("Мужской");
    gender->addWidget(female);
    gender->addWidget(male);
    form->addRow("Пол", gender);

    auto *actions = new QHBoxLayout;
    layout->addLayout(actions);
    auto *output = new QPlainTextEdit;
    output->setReadOnly(true);
    layout->addWidget(output);

    const QStringList verbs{"GET", "GET", "POST", "PUT", "DELETE"};
    const QStringList buttons{"Все записи", "Найти", "Создать", "Изменить", "Удалить"};
    QList<QPushButton *> actionButtons;
    for (qsizetype i = 0; i < buttons.size(); ++i) {
        auto *button = new QPushButton(buttons.at(i));
        actions->addWidget(button);
        actionButtons.append(button);
        QObject::connect(button, &QPushButton::clicked, &window, [&, i] {
            const QString login = inputs.first()->text().trimmed();
            if (i != 0 && login.isEmpty()) {
                output->setPlainText("Введите логин.");
                return;
            }

            QJsonObject payload;
            if (i == 2 || i == 3) {
                for (qsizetype field = 0; field < keys.size(); ++field)
                    payload.insert(keys.at(field), inputs.at(field)->text().trimmed());
                payload.insert("gender", male->isChecked() ? "male" : female->isChecked() ? "female" : "");
            }
            const QString path = i == 0 || i == 2 ? QString("/register")
                : QString("/register/") + QString::fromLatin1(QUrl::toPercentEncoding(login));

            for (auto *action : actionButtons) action->setEnabled(false);
            const auto response = client.send(verbs.at(i).toLatin1(), path, payload);
            for (auto *action : actionButtons) action->setEnabled(true);

            output->setPlainText(QString("%1 %2 → %3\n%4")
                                 .arg(verbs.at(i), path, QString::number(response.status),
                                      QString::fromUtf8(response.payload)));
            if (i == 1 && response.status == 200) {
                const auto record = QJsonDocument::fromJson(response.payload).object();
                for (qsizetype field = 0; field < keys.size(); ++field)
                    inputs.at(field)->setText(record.value(keys.at(field)).toString());
                const auto value = record.value("gender").toString();
                if (value == "male") male->setChecked(true);
                else if (value == "female") female->setChecked(true);
                else {
                    male->setAutoExclusive(false);
                    female->setAutoExclusive(false);
                    male->setChecked(false);
                    female->setChecked(false);
                    male->setAutoExclusive(true);
                    female->setAutoExclusive(true);
                }
            }
        });
    }

    window.resize(650, 400);
    if (app.arguments().contains("--snapshot-dir")) {
        inputs.first()->setText("student");
        inputs.at(1)->setText("Иван Иванов");
        male->setChecked(true);
        actionButtons.at(2)->click();
        actionButtons.at(1)->click();
        return output->toPlainText().contains("→ 200") &&
            captureResult(window, snapshotDirectory(app), "pr12") ? 0 : 1;
    }
    window.show();
    return app.exec();
}
