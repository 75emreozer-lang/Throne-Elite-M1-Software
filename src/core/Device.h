#pragma once

#include "Protocol.h"

#include <QObject>
#include <QString>
#include <QTimer>
#include <atomic>
#include <functional>
#include <mutex>
#include <thread>

struct hid_device_;
typedef struct hid_device_ hid_device;

namespace throne {

class Device : public QObject {
    Q_OBJECT
public:
    explicit Device(QObject* parent = nullptr);
    ~Device() override;

    void startMonitoring();
    void stopMonitoring();

    bool isConnected() const;
    DeviceStatus currentStatus() const;
    SensorInfo currentSensor() const;

    // Blocking single-shot probe for CLI (--probe)
    static bool probeOnce(DeviceStatus& outStatus, QString& outPath, QString& outError);

    // Send a 32-byte feature report command (thread-safe) and wait for ACK on report 0x06
    bool sendCommand(const Frame32& frame, int waitMs = 60, QString* errOut = nullptr, bool turkish = true);

    // Asynchronous profile apply & factory reset (emits progress & finished signals)
    void applyProfileAsync(const Profile& profile, bool turkish = true);
    void resetFactoryAsync(bool turkish = true);

    // Synchronous versions for worker/test use
    bool applyProfileSync(const Profile& profile, const std::function<void(int, const QString&)>& onProgress = nullptr, QString* errOut = nullptr, bool turkish = true);
    bool resetFactorySync(QString* errOut = nullptr, bool turkish = true);

signals:
    void connectedChanged(bool connected);
    void statusUpdated(const throne::DeviceStatus& status);
    void runAppTriggered(int buttonIndex);
    void applyProgress(int percent, const QString& step);
    void applyFinished(bool success, const QString& message);
    void errorOccurred(const QString& error);

private slots:
    void onScanTick();
    void onKeepAliveTick();

private:
    bool tryOpen();
    void closeDevice();
    bool readFeature05Locked(DeviceStatus& status);
    void readerLoop();

    static QString findDevicePath(uint16_t& outPid);
    static bool readBluetoothBattery(const QString& hidrawPath, int& outPercent);

    mutable std::mutex hidMutex_;
    hid_device* dev_ = nullptr;
    QString devPath_;
    DeviceStatus status_;

    std::atomic<bool> stopReader_{false};
    std::thread readerThread_;
    std::atomic<bool> busyApplying_{false};
    std::thread applyThread_;

    uint8_t seq_ = 1;
    int lastRunAppTrigger_ = 0;

    QTimer scanTimer_;
    QTimer keepAliveTimer_;
};

} // namespace throne
