#include <QCoreApplication>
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

    int send(const QByteArray &method, const QString &path, const QJsonObject &body = {})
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
        QTextStream(stdout) << method << " " << path << " → " << status << " " << reply->readAll() << Qt::endl;
        reply->deleteLater();
        return status;
    }
};

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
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
        const auto record = QJsonDocument::fromJson(request.body()).object();
        const auto login = record.value("login").toString().trimmed();
        if (login.isEmpty()) return Response(QJsonObject{{"error", "Укажите логин"}}, Status::BadRequest);
        if (records.contains(login)) return Response(QJsonObject{{"error", "Логин занят"}}, Status::Conflict);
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
    QTimer::singleShot(0, &app, [&] {
        HttpClient client{QUrl(address)};
        const bool ok =
            client.send("POST", "/register", {{"login", "student"}, {"name", "Иван"}}) == 201 &&
            client.send("GET", "/register") == 200 &&
            client.send("GET", "/register/student") == 200 &&
            client.send("PUT", "/register/student", {{"name", "Иван Иванов"}}) == 200 &&
            client.send("DELETE", "/register/student") == 204 &&
            client.send("GET", "/register/student") == 404;
        app.exit(ok ? 0 : 1);
    });
    return app.exec();
}
