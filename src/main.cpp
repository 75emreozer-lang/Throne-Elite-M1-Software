#include "core/Device.h"
#include "core/Protocol.h"
#include "core/SingleInstance.h"
#include "gui/MainWindow.h"

#include <QApplication>
#include <QTextStream>
#include <cstdio>
#include <cstring>
#include <memory>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

int main(int argc, char* argv[]) {
    bool probeMode = false;
    bool minimized = false;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--probe") == 0) probeMode = true;
        else if (std::strcmp(argv[i], "--minimized") == 0) minimized = true;
    }

    if (probeMode) {
#ifdef Q_OS_WIN
        // The GUI subsystem executable has no console of its own. Attach to the
        // invoking shell so --probe diagnostics are visible.
        if (AttachConsole(ATTACH_PARENT_PROCESS)) {
#if defined(_MSC_VER)
            FILE* f = nullptr;
            freopen_s(&f, "CONOUT$", "w", stdout);
            freopen_s(&f, "CONOUT$", "w", stderr);
#else
            freopen("CONOUT$", "w", stdout);
            freopen("CONOUT$", "w", stderr);
#endif
            SetConsoleOutputCP(CP_UTF8);
            SetConsoleCP(CP_UTF8);
        }
#endif
        QCoreApplication app(argc, argv);
        throne::DeviceStatus st;
        QString path, err;
        QTextStream out(stdout);
        if (!throne::Device::probeOnce(st, path, err)) {
            QTextStream eout(stderr);
            eout << "PROBE FAILED: " << err << "\n";
            eout.flush();
            return 1;
        }
        auto sensor = throne::sensorInfoFromId(st.sensorId);
        out << "Device Path      : " << path << "\n"
            << "Product ID       : 0x" << QString::number(st.productId, 16).toUpper().rightJustified(4, '0')
            << " (" << st.connectionType << ")\n"
            << "Report 0x05 Valid: " << (st.report05Valid ? "yes" : "no") << "\n"
            << "Mouse Online     : " << (st.online ? "yes" : "no") << "\n"
            << "Sensor           : " << sensor.name << " (0x" << QString::number(st.sensorId, 16).toUpper() << ")\n"
            << "Active DPI Stage : " << (st.activeDpiStage + 1) << "\n"
            << "Polling Rate     : " << ((st.pollingRateHz > 0)
                ? QString("%1 Hz (max tier=%2x)").arg(st.pollingRateHz).arg(st.maxPollingTier)
                : QString("Bluetooth (max %1 Hz)").arg(st.btMaxPollingHz)) << "\n"
            << "Battery          : " << ((st.hasReport04 || st.hasBattery)
                ? QString("%1% (charging=%2)").arg(st.batteryPercent).arg(st.chargingState)
                : QString("unknown")) << "\n"
            << "Lighting Mode    : " << st.lightingMode << "\n";
        out.flush();
        return 0;
    }

    QApplication app(argc, argv);
    app.setApplicationName("Throne Elite M1");
#ifdef Q_OS_LINUX
    app.setDesktopFileName("throne-m1");
#endif
    app.setQuitOnLastWindowClosed(false);

    std::unique_ptr<throne::SingleInstance> singleInstance;
    if (qEnvironmentVariable("QT_QPA_PLATFORM") != "offscreen") {
        singleInstance = std::make_unique<throne::SingleInstance>("throne-m1");
        if (singleInstance->tryNotifyExisting()) {
            return 0;
        }
        singleInstance->startListening();
    }

    throne::MainWindow win(minimized);
    if (singleInstance) {
        QObject::connect(singleInstance.get(), &throne::SingleInstance::activateRequested,
                         &win, &throne::MainWindow::bringToFront);
    }
    return app.exec();
}
