#pragma once

#include <QObject>
#include <QString>

class QLocalServer;

namespace throne {

/// Cross-platform single-instance guard that asks an already running instance
/// to raise its window instead of opening duplicate tray icons.
/// Uses QLocalServer (Unix domain sockets on Linux, named pipes on Windows).
class SingleInstance : public QObject {
    Q_OBJECT
public:
    explicit SingleInstance(const QString& socketName = "throne-m1", QObject* parent = nullptr);
    ~SingleInstance() override;

    bool tryNotifyExisting();
    bool startListening();
    QString socketPath() const { return socketName_; }

signals:
    void activateRequested();

private:
    void onNewConnection();
    void closeListener();

    QString socketName_;
    QLocalServer* server_ = nullptr;
};

} // namespace throne
