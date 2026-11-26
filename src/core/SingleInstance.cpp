#include "SingleInstance.h"

#include <QLocalServer>
#include <QLocalSocket>

namespace throne {

SingleInstance::SingleInstance(const QString& socketName, QObject* parent)
    : QObject(parent), socketName_(socketName) {}

SingleInstance::~SingleInstance() {
    closeListener();
}

bool SingleInstance::tryNotifyExisting() {
    QLocalSocket socket;
    socket.connectToServer(socketName_, QIODevice::WriteOnly);
    if (!socket.waitForConnected(300)) {
        return false;
    }

    static constexpr char kMsg[] = "SHOW\n";
    socket.write(kMsg, sizeof(kMsg) - 1);
    socket.flush();
    socket.waitForBytesWritten(300);
    socket.disconnectFromServer();
    if (socket.state() != QLocalSocket::UnconnectedState) {
        socket.waitForDisconnected(100);
    }
    return true;
}

bool SingleInstance::startListening() {
    closeListener();

    // A crashed instance can leave a stale Unix socket behind. Removing it is
    // harmless on Windows named pipes as well.
    QLocalServer::removeServer(socketName_);

    server_ = new QLocalServer(this);
    server_->setSocketOptions(QLocalServer::UserAccessOption);
    if (!server_->listen(socketName_)) {
        delete server_;
        server_ = nullptr;
        return false;
    }

    connect(server_, &QLocalServer::newConnection, this, &SingleInstance::onNewConnection);
    return true;
}

void SingleInstance::onNewConnection() {
    if (!server_) return;

    bool gotClient = false;
    while (QLocalSocket* client = server_->nextPendingConnection()) {
        gotClient = true;
        connect(client, &QLocalSocket::disconnected, client, &QLocalSocket::deleteLater);
        // Drain the optional payload, then close our side. The client only
        // needs a successful connect/write to know an instance is running.
        if (client->bytesAvailable() > 0) {
            client->readAll();
        }
        client->disconnectFromServer();
    }

    if (gotClient) {
        emit activateRequested();
    }
}

void SingleInstance::closeListener() {
    if (server_) {
        server_->close();
        delete server_;
        server_ = nullptr;
    }
    QLocalServer::removeServer(socketName_);
}

} // namespace throne
