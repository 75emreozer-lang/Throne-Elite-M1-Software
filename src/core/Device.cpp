#include "Device.h"

#ifdef Q_OS_LINUX
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusVariant>
#endif
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMetaObject>
#include <algorithm>
#include <chrono>
#include <cstring>
#include <hidapi.h>

namespace throne {

namespace {

QString connectionNameForPid(uint16_t pid) {
    switch (pid) {
        case 0x026F: return "2.4G Wireless";
        case 0x026E: return "USB Wired";
        case 0x026D: return "Bluetooth";
        default:     return "USB HID";
    }
}

// hidapi returns UTF-8 paths on Windows and native/local bytes on Linux.
QString hidPathToQString(const char* path) {
#ifdef Q_OS_WIN
    return QString::fromUtf8(path);
#else
    return QString::fromLocal8Bit(path);
#endif
}

QByteArray hidPathFromQString(const QString& path) {
#ifdef Q_OS_WIN
    return path.toUtf8();
#else
    return path.toLocal8Bit();
#endif
}

// Windows does not always expose the control collection through usage_page or
// interface_number. As a last resort, open each candidate and check the '1010'
// header of feature report 0x05.
bool looksLikeControlInterface(const QString& path) {
    hid_device* h = hid_open_path(hidPathFromQString(path).constData());
    if (!h) return false;

    std::array<uint8_t, kFeatureReportSize> buf{};
    buf[0] = 0x05;
    const int ret = hid_get_feature_report(h, buf.data(), buf.size());
    bool ok = false;
    if (ret >= 10) {
        DeviceStatus tmp;
        ok = parseReport05(buf.data(), static_cast<size_t>(ret), tmp);
    }
    hid_close(h);
    return ok;
}

void applyBluetoothStatusFallback(DeviceStatus& st, bool hasBat, int pct) {
    if (st.productId != 0x026D || st.hasReport04) return;
    st.pollingRateHz = 0;
    if (hasBat) {
        st.batteryPercent = pct;
        st.chargingState = 0;
        st.hasBattery = true;
    }
}

} // namespace

Device::Device(QObject* parent) : QObject(parent) {
    hid_init();
    connect(&scanTimer_, &QTimer::timeout, this, &Device::onScanTick);
    connect(&keepAliveTimer_, &QTimer::timeout, this, &Device::onKeepAliveTick);
}

Device::~Device() {
    stopMonitoring();
    if (applyThread_.joinable()) {
        applyThread_.join();
    }
    hid_exit();
}

void Device::startMonitoring() {
    onScanTick();
    scanTimer_.start(1500);
    keepAliveTimer_.start(5000);
}

void Device::stopMonitoring() {
    scanTimer_.stop();
    keepAliveTimer_.stop();
    closeDevice();
}

bool Device::isConnected() const {
    std::lock_guard<std::mutex> lk(hidMutex_);
    return dev_ != nullptr;
}

DeviceStatus Device::currentStatus() const {
    std::lock_guard<std::mutex> lk(hidMutex_);
    return status_;
}

SensorInfo Device::currentSensor() const {
    std::lock_guard<std::mutex> lk(hidMutex_);
    return sensorInfoFromId(status_.sensorId);
}

QString Device::findDevicePath(uint16_t& outPid) {
    for (uint16_t pid : kProductIds) {
        QString fallbackPath;
        std::vector<QString> candidates;
        hid_device_info* devs = hid_enumerate(kVendorId, pid);
        for (hid_device_info* cur = devs; cur != nullptr; cur = cur->next) {
            if (!cur->path) continue;
            const QString path = hidPathToQString(cur->path);
            candidates.push_back(path);
            if (cur->usage_page == kControlUsagePage) {
                outPid = pid;
                hid_free_enumeration(devs);
                return path;
            }
            if (fallbackPath.isEmpty() &&
                (cur->interface_number == kControlInterfaceFallback || cur->bus_type == HID_API_BUS_BLUETOOTH)) {
                fallbackPath = path;
            }
        }
        hid_free_enumeration(devs);

        // Probe candidate collections when the OS does not report a usable
        // usage page/interface number (common with Windows Bluetooth HID).
        for (const QString& candidate : candidates) {
            if (looksLikeControlInterface(candidate)) {
                outPid = pid;
                return candidate;
            }
        }

        if (!fallbackPath.isEmpty()) {
            outPid = pid;
            return fallbackPath;
        }
    }
    outPid = 0;
    return {};
}

bool Device::readBluetoothBattery(const QString& hidrawPath, int& outPercent) {
#ifdef Q_OS_LINUX
    const QString base = QFileInfo(hidrawPath).fileName();
    if (base.isEmpty()) return false;

    QFile uevent(QString("/sys/class/hidraw/%1/device/uevent").arg(base));
    if (!uevent.open(QIODevice::ReadOnly | QIODevice::Text)) return false;

    QString macUnderscore;
    while (!uevent.atEnd()) {
        const QString line = QString::fromUtf8(uevent.readLine()).trimmed();
        if (line.startsWith("HID_UNIQ=")) {
            macUnderscore = line.mid(9).trimmed().toUpper();
            macUnderscore.replace(':', '_');
            break;
        }
    }
    if (macUnderscore.isEmpty() || !macUnderscore.contains('_')) return false;

    QStringList hcis = QDir("/sys/class/bluetooth").entryList({"hci*"}, QDir::Dirs | QDir::NoDotAndDotDot);
    if (hcis.isEmpty()) hcis << "hci0";

    QDBusConnection bus = QDBusConnection::systemBus();
    if (!bus.isConnected()) return false;

    for (const QString& hci : hcis) {
        const QString objPath = QString("/org/bluez/%1/dev_%2").arg(hci, macUnderscore);
        QDBusMessage msg = QDBusMessage::createMethodCall(
            "org.bluez", objPath, "org.freedesktop.DBus.Properties", "Get");
        msg << QString("org.bluez.Battery1") << QString("Percentage");
        QDBusMessage reply = bus.call(msg, QDBus::Block, 500);
        if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty()) {
            continue;
        }
        const QVariant& raw = reply.arguments().at(0);
        QVariant inner = raw.canConvert<QDBusVariant>() ? qvariant_cast<QDBusVariant>(raw).variant() : raw;
        bool ok = false;
        int pct = inner.toInt(&ok);
        if (ok) {
            outPercent = std::clamp(pct, 0, 100);
            return true;
        }
    }
    return false;
#else
    // Windows: Bluetooth battery is normally delivered by Report 0x04. If the
    // device does not expose it, leave the UI at "--%" for now.
    Q_UNUSED(hidrawPath);
    Q_UNUSED(outPercent);
    return false;
#endif
}

bool Device::probeOnce(DeviceStatus& outStatus, QString& outPath, QString& outError) {
    hid_init();
    uint16_t pid = 0;
    QString path = findDevicePath(pid);
    if (path.isEmpty()) {
        outError = "No Throne Elite M1 HID control interface (04F3:026F/026E/026D, usage_page 0x000A) found.";
        return false;
    }
    outPath = path;
    hid_device* h = hid_open_path(hidPathFromQString(path).constData());
    if (!h) {
        const wchar_t* err = hid_error(nullptr);
        outError = QString("Failed to open %1: %2").arg(path, err ? QString::fromWCharArray(err) : "permission denied or busy");
        return false;
    }

    outStatus = DeviceStatus{};
    outStatus.connected = true;
    outStatus.productId = pid;
    outStatus.connectionType = connectionNameForPid(pid);

    std::array<uint8_t, kFeatureReportSize> feat{};
    feat[0] = 0x05;
    int r05 = hid_get_feature_report(h, feat.data(), feat.size());
    if (r05 < 10) {
        const wchar_t* err = hid_error(h);
        outError = QString("hid_get_feature_report(0x05) returned %1: %2").arg(r05).arg(err ? QString::fromWCharArray(err) : "error");
        hid_close(h);
        return false;
    }
    if (!parseReport05(feat.data(), static_cast<size_t>(r05), outStatus)) {
        outError = "Report 0x05 did not return expected '1010' header.";
        hid_close(h);
        return false;
    }

    // Wait up to 300ms for the triggered Input Report 0x04
    std::array<uint8_t, 64> in{};
    for (int i = 0; i < 6; ++i) {
        int rin = hid_read_timeout(h, in.data(), in.size(), 60);
        if (rin >= 10 && in[0] == 0x04) {
            parseReport04(in.data(), static_cast<size_t>(rin), outStatus);
            break;
        }
    }

    hid_close(h);
    if (pid == 0x026D && !outStatus.hasReport04) {
        int pct = 0;
        const bool hasBat = readBluetoothBattery(path, pct);
        applyBluetoothStatusFallback(outStatus, hasBat, pct);
    }
    return true;
}

bool Device::tryOpen() {
    uint16_t pid = 0;
    QString path = findDevicePath(pid);
    if (path.isEmpty()) return false;

    hid_device* h = hid_open_path(hidPathFromQString(path).constData());
    if (!h) return false;

    DeviceStatus st;
    st.connected = true;
    st.productId = pid;
    st.connectionType = connectionNameForPid(pid);

    {
        std::lock_guard<std::mutex> lk(hidMutex_);
        dev_ = h;
        devPath_ = path;
        status_ = st;
        readFeature05Locked(status_);
    }

    if (pid == 0x026D) {
        int pct = 0;
        const bool hasBat = readBluetoothBattery(path, pct);
        std::lock_guard<std::mutex> lk(hidMutex_);
        if (dev_ && devPath_ == path) {
            applyBluetoothStatusFallback(status_, hasBat, pct);
        }
    }

    stopReader_.store(false);
    readerThread_ = std::thread(&Device::readerLoop, this);

    emit connectedChanged(true);
    emit statusUpdated(currentStatus());
    return true;
}

void Device::closeDevice() {
    stopReader_.store(true);
    if (readerThread_.joinable()) {
        readerThread_.join();
    }
    bool wasConnected = false;
    {
        std::lock_guard<std::mutex> lk(hidMutex_);
        if (dev_) {
            hid_close(dev_);
            dev_ = nullptr;
            devPath_.clear();
            status_ = DeviceStatus{};
            wasConnected = true;
        }
    }
    if (wasConnected) {
        emit connectedChanged(false);
        emit statusUpdated(DeviceStatus{});
    }
}

bool Device::readFeature05Locked(DeviceStatus& status) {
    if (!dev_) return false;
    std::array<uint8_t, kFeatureReportSize> buf{};
    buf[0] = 0x05;
    int ret = hid_get_feature_report(dev_, buf.data(), buf.size());
    if (ret < 10) return false;
    return parseReport05(buf.data(), static_cast<size_t>(ret), status);
}

void Device::onScanTick() {
    if (busyApplying_.load()) return;

    uint16_t pid = 0;
    QString bestPath = findDevicePath(pid);
    QString curPath;
    {
        std::lock_guard<std::mutex> lk(hidMutex_);
        if (dev_) curPath = devPath_;
    }

    if (bestPath.isEmpty()) {
        if (!curPath.isEmpty()) closeDevice();
        return;
    }
    if (curPath.isEmpty()) {
        tryOpen();
    } else if (bestPath != curPath) {
        closeDevice();
        tryOpen();
    }
}

void Device::onKeepAliveTick() {
    if (busyApplying_.load()) return;
    DeviceStatus st;
    QString path;
    uint16_t pid = 0;
    bool hasR04 = false;
    bool ok = false;
    {
        std::lock_guard<std::mutex> lk(hidMutex_);
        if (!dev_) return;
        ok = readFeature05Locked(status_);
        path = devPath_;
        pid = status_.productId;
        hasR04 = status_.hasReport04;
        st = status_;
    }
    if (!ok) {
        closeDevice();
        return;
    }
    if (pid == 0x026D && !hasR04) {
        int pct = 0;
        const bool hasBat = readBluetoothBattery(path, pct);
        std::lock_guard<std::mutex> lk(hidMutex_);
        if (dev_ && devPath_ == path) {
            applyBluetoothStatusFallback(status_, hasBat, pct);
            st = status_;
        }
    }
    emit statusUpdated(st);
}

void Device::readerLoop() {
    std::array<uint8_t, 64> buf{};
    while (!stopReader_.load()) {
        int n = 0;
        bool updated = false;
        int triggerBtn = -1;
        DeviceStatus snapshot;
        {
            std::lock_guard<std::mutex> lk(hidMutex_);
            if (!dev_) break;
            // hid_set_nonblocking is not reliable on the Windows backend;
            // a short timeout works consistently on all platforms.
            n = hid_read_timeout(dev_, buf.data(), buf.size(), 15);
            if (n >= 10 && buf[0] == 0x04) {
                parseReport04(buf.data(), static_cast<size_t>(n), status_);
                updated = true;
                snapshot = status_;
                if (status_.runAppTrigger == 0) {
                    lastRunAppTrigger_ = 0;
                } else if (status_.runAppTrigger != lastRunAppTrigger_) {
                    lastRunAppTrigger_ = status_.runAppTrigger;
                    triggerBtn = status_.runAppTrigger - 1;
                }
            }
        }
        if (n < 0) {
            // Device removed or I/O error; let scanTimer handle cleanup safely on main thread
            QMetaObject::invokeMethod(this, [this]() { closeDevice(); }, Qt::QueuedConnection);
            break;
        }
        if (updated) {
            QMetaObject::invokeMethod(this, [this, snapshot, triggerBtn]() {
                emit statusUpdated(snapshot);
                if (triggerBtn >= 0) {
                    emit runAppTriggered(triggerBtn);
                }
            }, Qt::QueuedConnection);
        }
    }
}

bool Device::sendCommand(const Frame32& frame, int waitMs, QString* errOut, bool turkish) {
    bool isBt = false;
    {
        std::lock_guard<std::mutex> lk(hidMutex_);
        if (!dev_) {
            if (errOut) *errOut = turkish ? "Cihaz bağlantısı kesildi" : "Device disconnected";
            return false;
        }
        isBt = (status_.productId == 0x026D);
        if (isBt) {
            // Drain any stale Feature 0x06 ACK bit before issuing a new command
            std::array<uint8_t, kFeatureReportSize> drain{};
            drain[0] = 0x06;
            hid_get_feature_report(dev_, drain.data(), drain.size());
        }
    }

    Frame32 pkt = frame;
    const int effWait = isBt ? std::max(waitMs, 80) : waitMs;
    for (int attempt = 0; attempt < 4; ++attempt) {
        if (attempt > 0) {
            pkt[2] = seq_++;
            pkt[4] = computeChecksum(pkt);
        }

        int wr = -1;
        {
            std::lock_guard<std::mutex> lk(hidMutex_);
            if (!dev_) {
                if (errOut) *errOut = turkish ? "Cihaz bağlantısı kesildi" : "Device disconnected";
                return false;
            }
            wr = hid_send_feature_report(dev_, pkt.data(), pkt.size());
        }
        // BLE GATT responds with ATT Error 0x80 (EIO) even after executing the write; verify via Feature 0x06 ACK
        if (wr < 0 && !isBt) {
            std::this_thread::sleep_for(std::chrono::milliseconds(60));
            continue;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(effWait));

        std::array<uint8_t, kFeatureReportSize> ack{};
        ack[0] = 0x06;
        int rd = -1;
        {
            std::lock_guard<std::mutex> lk(hidMutex_);
            if (!dev_) {
                if (errOut) *errOut = turkish ? "Cihaz bağlantısı kesildi" : "Device disconnected";
                return false;
            }
            rd = hid_get_feature_report(dev_, ack.data(), ack.size());
        }
        if (rd >= 2 && ack[1] != 0) {
            return true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(60));
    }
    if (errOut) {
        *errOut = turkish
            ? QString("0x%1 komutu başarısız oldu veya yanıt alınamadı").arg(pkt[1], 2, 16, QChar('0'))
            : QString("Command 0x%1 failed or timed out without ACK").arg(pkt[1], 2, 16, QChar('0'));
    }
    return false;
}

bool Device::applyProfileSync(const Profile& profile, const std::function<void(int, const QString&)>& onProgress, QString* errOut, bool turkish) {
    auto report = [&](int pct, const QString& label) {
        if (onProgress) onProgress(pct, label);
    };

    if (!isConnected()) {
        if (errOut) *errOut = turkish ? "Cihaz bağlı değil" : "Device is not connected";
        return false;
    }

    const DeviceStatus st = currentStatus();
    SensorInfo sensor = sensorInfoFromId(st.sensorId);
    const bool isBluetooth = (st.productId == 0x026D);

    // 1. Upload macros if any button uses macro (0x90)
    bool hasMacros = false;
    for (int i = 0; i < kButtonCount; ++i) {
        if (profile.keys[i][0] == 0x90 && !profile.keyMacros[i].actions.empty()) {
            hasMacros = true;
            break;
        }
    }
    if (hasMacros) {
        report(5, turkish ? "Makrolar temizleniyor..." : "Clearing macros...");
        if (!sendCommand(buildMacroClearPacket(seq_++), 60, errOut, turkish)) return false;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        for (int i = 0; i < kButtonCount; ++i) {
            if (profile.keys[i][0] == 0x90 && !profile.keyMacros[i].actions.empty()) {
                int slot = profile.keys[i][1] & 0x0F;
                if (slot <= 0) slot = i + 1;
                report(12, turkish ? QString("Makro #%1 yükleniyor...").arg(slot)
                                   : QString("Uploading macro #%1...").arg(slot));
                auto frames = buildMacroPackets(seq_, slot, profile.keyMacros[i].actions);
                for (const auto& f : frames) {
                    if (!sendCommand(f, 120, errOut, turkish)) return false;
                }
            }
        }
    }

    report(30, turkish ? "Tuş atamaları yazılıyor..." : "Writing button assignments...");
    if (!sendCommand(buildKeysPacket(seq_++, profile.keys), 60, errOut, turkish)) return false;

    report(45, turkish ? "DPI kademeleri yazılıyor..." : "Writing DPI stages...");
    auto [dpiX, dpiY] = buildDpiPackets(seq_, static_cast<uint8_t>(seq_ + 1), profile.dpi, sensor);
    seq_ += 2;
    if (!sendCommand(dpiX, 60, errOut, turkish)) return false;
    if (!sendCommand(dpiY, 60, errOut, turkish)) return false;

    const int targetPollingHz = isBluetooth
        ? std::min(profile.perf.pollingRateHz, st.btMaxPollingHz)
        : profile.perf.pollingRateHz;
    report(60, turkish ? "Raporlama hızı yazılıyor..." : "Writing polling rate...");
    if (!sendCommand(buildPollingPacket(seq_++, targetPollingHz), 60, errOut, turkish)) return false;

    report(70, turkish ? "Kalkış mesafesi yazılıyor..." : "Writing lift-off distance...");
    if (!sendCommand(buildLodPacket(seq_++, profile.perf.lod), 60, errOut, turkish)) return false;

    report(80, turkish ? "Tuş sekme süresi yazılıyor..." : "Writing debounce time...");
    if (!sendCommand(buildDebouncePacket(seq_++, profile.perf.debounceMs), 60, errOut, turkish)) return false;

    report(90, turkish ? "Güç yönetimi yazılıyor..." : "Writing power settings...");
    if (!sendCommand(buildPowerPacket(seq_++, profile.perf), 60, errOut, turkish)) return false;

    report(96, turkish ? "Sensör ayarları yazılıyor..." : "Writing sensor settings...");
    if (!sendCommand(buildSensorAdvancedPacket(seq_++, profile.perf), 60, errOut, turkish)) return false;

    report(100, turkish ? "Tamamlandı" : "Done");
    return true;
}

void Device::applyProfileAsync(const Profile& profile, bool turkish) {
    if (busyApplying_.exchange(true)) {
        emit applyFinished(false, turkish ? "Başka bir donanım yazma işlemi devam ediyor."
                                          : "Another hardware write is already in progress.");
        return;
    }
    if (applyThread_.joinable()) {
        applyThread_.join();
    }
    applyThread_ = std::thread([this, profile, turkish]() {
        QString err;
        bool ok = applyProfileSync(profile, [this](int pct, const QString& msg) {
            QMetaObject::invokeMethod(this, [this, pct, msg]() {
                emit applyProgress(pct, msg);
            }, Qt::QueuedConnection);
        }, &err, turkish);
        busyApplying_.store(false);
        QMetaObject::invokeMethod(this, [this, ok, err]() {
            emit applyFinished(ok, ok ? QString() : err);
        }, Qt::QueuedConnection);
    });
}

bool Device::resetFactorySync(QString* errOut, bool turkish) {
    return sendCommand(buildFactoryResetPacket(seq_++), 60, errOut, turkish);
}

void Device::resetFactoryAsync(bool turkish) {
    if (busyApplying_.exchange(true)) {
        emit applyFinished(false, turkish ? "Başka bir donanım yazma işlemi devam ediyor."
                                          : "Another hardware write is already in progress.");
        return;
    }
    if (applyThread_.joinable()) {
        applyThread_.join();
    }
    applyThread_ = std::thread([this, turkish]() {
        QString err;
        QMetaObject::invokeMethod(this, [this, turkish]() {
            emit applyProgress(50, turkish ? "Fabrika ayarlarına sıfırlanıyor..."
                                           : "Resetting to factory defaults...");
        }, Qt::QueuedConnection);
        bool ok = resetFactorySync(&err, turkish);
        busyApplying_.store(false);
        QMetaObject::invokeMethod(this, [this, ok, err, turkish]() {
            emit applyProgress(100, ok ? (turkish ? "Sıfırlandı" : "Reset complete")
                                       : (turkish ? "Hata" : "Error"));
            emit applyFinished(ok, ok ? QString() : err);
        }, Qt::QueuedConnection);
    });
}

} // namespace throne
