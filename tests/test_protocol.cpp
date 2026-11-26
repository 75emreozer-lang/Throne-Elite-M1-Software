#include "core/ProfileStore.h"
#include "core/Protocol.h"
#include "core/SingleInstance.h"

#include <QDir>
#include <QFile>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

using namespace throne;

class TestProtocol : public QObject {
    Q_OBJECT
private slots:
    void testChecksumAgainstOpenMouseCaptures() {
        // 500 Hz capture: SET 06 -> 04 01 01 0E 02 00...
        Frame32 f500 = buildPollingPacket(0x01, 500);
        QCOMPARE(f500[0], uint8_t(0x06));
        QCOMPARE(f500[1], uint8_t(0x04));
        QCOMPARE(f500[2], uint8_t(0x01));
        QCOMPARE(f500[3], uint8_t(0x01));
        QCOMPARE(f500[4], uint8_t(0x0E));
        QCOMPARE(f500[5], uint8_t(0x02));
        for (size_t i = 6; i < 32; ++i) QCOMPARE(f500[i], uint8_t(0x00));

        // 1000 Hz capture: SET 06 -> 04 02 01 0E 01 00...
        Frame32 f1000 = buildPollingPacket(0x02, 1000);
        QCOMPARE(f1000[4], uint8_t(0x0E));
        QCOMPARE(f1000[5], uint8_t(0x01));

        // Verify checksum helper matches 0xFF-padded OpenMouse LOD Low/High & AngleSnap/RippleControl frames
        Frame32 lodLowFF{};
        lodLowFF.fill(0xFF);
        lodLowFF[0] = 0x06; lodLowFF[1] = 0x05; lodLowFF[2] = 0x03; lodLowFF[3] = 0x01; lodLowFF[4] = 0x00; lodLowFF[5] = 0x01;
        QCOMPARE(computeChecksum(lodLowFF), uint8_t(0xF6));

        Frame32 lodHighFF = lodLowFF;
        lodHighFF[2] = 0x04; lodHighFF[5] = 0x02;
        QCOMPARE(computeChecksum(lodHighFF), uint8_t(0xF8));

        Frame32 angleFF{};
        angleFF.fill(0xFF);
        angleFF[0] = 0x06; angleFF[1] = 0x08; angleFF[2] = 0x05; angleFF[3] = 0x01;
        angleFF[4] = 0x00; angleFF[5] = 0x01; angleFF[6] = 0x01; angleFF[7] = 0x00;
        QCOMPARE(computeChecksum(angleFF), uint8_t(0xFE));

        Frame32 rippleFF = angleFF;
        rippleFF[2] = 0x06; rippleFF[7] = 0x01;
        QCOMPARE(computeChecksum(rippleFF), uint8_t(0x00));

        // Vendor 0x00-padded LOD packets
        Frame32 lodL = buildLodPacket(0x03, 1);
        QCOMPARE(lodL[5], uint8_t(0x01));
        QCOMPARE(lodL[4], computeChecksum(lodL));
        Frame32 lodH = buildLodPacket(0x04, 2);
        QCOMPARE(lodH[5], uint8_t(0x02));
        QCOMPARE(lodH[4], computeChecksum(lodH));
    }

    void testKeysSwapSlot3And4() {
        Profile p = Profile::makeDefault(0);
        // p.keys[3] = Forward {10, 10, 00}, p.keys[4] = Backward {10, 08, 00}
        Frame32 f = buildKeysPacket(0x07, p.keys);
        QCOMPARE(f[0], uint8_t(0x06));
        QCOMPARE(f[1], uint8_t(0x01));
        QCOMPARE(f[2], uint8_t(0x07));
        QCOMPARE(f[3], uint8_t(0x01));
        QCOMPARE(f[4], computeChecksum(f));
        // Slot 0..2 -> bytes 5..13
        QCOMPARE(f[5],  uint8_t(0x10)); QCOMPARE(f[6],  uint8_t(0x01));
        QCOMPARE(f[8],  uint8_t(0x10)); QCOMPARE(f[9],  uint8_t(0x02));
        QCOMPARE(f[11], uint8_t(0x10)); QCOMPARE(f[12], uint8_t(0x04));
        // Wire slot 3 (bytes 14..16) MUST be profile.keys[4] (Backward 10 08 00)
        QCOMPARE(f[14], uint8_t(0x10)); QCOMPARE(f[15], uint8_t(0x08)); QCOMPARE(f[16], uint8_t(0x00));
        // Wire slot 4 (bytes 17..19) MUST be profile.keys[3] (Forward 10 10 00)
        QCOMPARE(f[17], uint8_t(0x10)); QCOMPARE(f[18], uint8_t(0x10)); QCOMPARE(f[19], uint8_t(0x00));
        // Wire slot 5 (bytes 20..22) -> Display Desktop 60 08 00
        QCOMPARE(f[20], uint8_t(0x60)); QCOMPARE(f[21], uint8_t(0x08)); QCOMPARE(f[22], uint8_t(0x00));
        // Wire slot 6 (bytes 23..25) -> DPI Loop 40 01 00
        QCOMPARE(f[23], uint8_t(0x40)); QCOMPARE(f[24], uint8_t(0x01)); QCOMPARE(f[25], uint8_t(0x00));
        // Wire slot 7 (bytes 26..28) -> Tilt Left 60 06 00
        QCOMPARE(f[26], uint8_t(0x60)); QCOMPARE(f[27], uint8_t(0x06)); QCOMPARE(f[28], uint8_t(0x00));
        // Wire slot 8 (bytes 29..31) -> Tilt Right 60 07 00
        QCOMPARE(f[29], uint8_t(0x60)); QCOMPARE(f[30], uint8_t(0x07)); QCOMPARE(f[31], uint8_t(0x00));
    }

    void testDpiTwoPartPackets() {
        DpiConfig dpi;
        dpi.activeStage = 3;
        dpi.enableMask = 0x7F;
        dpi.xySync = true;
        dpi.dpiX = {400, 800, 1600, 2400, 3200, 6400, 8000, 8000};
        SensorInfo paw3220 = sensorInfoFromId(0x3220);

        auto [fx, fy] = buildDpiPackets(0x0A, 0x0B, dpi, paw3220);
        QCOMPARE(fx[1], uint8_t(0x02));
        QCOMPARE(fx[3], uint8_t(0x02));
        QCOMPARE(fy[1], uint8_t(0x02));
        QCOMPARE(fy[3], uint8_t(0x12));

        QCOMPARE(fx[5], uint8_t(0x03)); // activeStage
        QCOMPARE(fx[6], uint8_t(0x7F)); // enableMask
        const uint16_t expectedCodes[7] = {3, 7, 15, 23, 31, 63, 79};
        for (int i = 0; i < 7; ++i) {
            uint16_t gotX = static_cast<uint16_t>(fx[7 + i * 2]) | (static_cast<uint16_t>(fx[8 + i * 2]) << 8);
            uint16_t gotY = static_cast<uint16_t>(fy[7 + i * 2]) | (static_cast<uint16_t>(fy[8 + i * 2]) << 8);
            QCOMPARE(gotX, expectedCodes[i]);
            QCOMPARE(gotY, expectedCodes[i]);
        }
        QCOMPARE(fx[4], computeChecksum(fx));
        QCOMPARE(fy[4], computeChecksum(fy));
    }

    void testColorsLightingPowerDebounceReset() {
        DpiConfig dpi;
        Frame32 fc = buildDpiColorsPacket(0x10, dpi.colors);
        QCOMPARE(fc[1], uint8_t(0x03));
        QCOMPARE(fc[5], uint8_t(0xFF)); QCOMPARE(fc[6], uint8_t(0x00)); QCOMPARE(fc[7], uint8_t(0x00));   // Red
        QCOMPARE(fc[8], uint8_t(0x00)); QCOMPARE(fc[9], uint8_t(0xFF)); QCOMPARE(fc[10], uint8_t(0x00));  // Green
        QCOMPARE(fc[4], computeChecksum(fc));

        LightingConfig l;
        l.enabled = true;
        l.mode = 2;
        l.brightness[2] = 3; // 100% -> 4
        l.speed[2] = 1;      // Med  -> 2
        l.direction[1] = 1;
        Frame32 fl = buildLightingPacket(0x11, l);
        QCOMPARE(fl[1], uint8_t(0x06));
        QCOMPARE(fl[5], uint8_t(0x00));
        QCOMPARE(fl[6], uint8_t(0x02));
        QCOMPARE(fl[7], uint8_t(0x42));
        QCOMPARE(fl[8], uint8_t(0x01));
        QCOMPARE(fl[4], computeChecksum(fl));

        PerformanceConfig perf;
        perf.powerDownMinutes = 5;
        perf.motionWakeup = true;
        perf.moveLightingOff = true;
        perf.debounceMs = 8;
        Frame32 fp = buildPowerPacket(0x12, perf);
        QCOMPARE(fp[1], uint8_t(0x07));
        QCOMPARE(fp[5], uint8_t(5));
        QCOMPARE(fp[6], uint8_t(1));
        QCOMPARE(fp[7], uint8_t(1));

        Frame32 fd = buildDebouncePacket(0x13, perf.debounceMs);
        QCOMPARE(fd[1], uint8_t(0x09));
        QCOMPARE(fd[5], uint8_t(8));

        Frame32 fr = buildFactoryResetPacket(0x14);
        QCOMPARE(fr[1], uint8_t(0x0F));
        QCOMPARE(fr[5], uint8_t(0xFF));
    }

    void testMacroEncodingAndMultiChunk() {
        QCOMPARE(vkToHidUsage(0x41), uint8_t(0x04)); // 'A'
        QCOMPARE(vkToHidUsage(0xA2), uint8_t(0xE0)); // LCtrl
        QCOMPARE(vkToHidUsage(0xE0), uint8_t(0xF0)); // Mouse Left

        std::vector<MacroAction> acts;
        // Modifier LCtrl down + 20ms delay, Key 'A' down + 500ms (0x1F4), Key 'A' up, Mouse Left down, Cursor X +10, Wheel -2
        acts.push_back(MacroAction::makeKey(0xA2, false));
        acts.push_back(MacroAction::makeDelay(20));
        acts.push_back(MacroAction::makeKey(0x41, false));
        acts.push_back(MacroAction::makeDelay(500));
        acts.push_back(MacroAction::makeKey(0x41, true));
        acts.push_back(MacroAction::makeMouseButton(0xE0, false));
        acts.push_back(MacroAction::makeCursorMove(0xE5, 10));
        acts.push_back(MacroAction::makeCursorMove(0xE7, -2));

        std::vector<uint8_t> wire = encodeMacroWireBytes(acts);
        QCOMPARE(wire.size(), size_t(18));
        // Event 0: LCtrl down + 20ms -> 0x20, 0x14, 0x01
        QCOMPARE(wire[0], uint8_t(0x20)); QCOMPARE(wire[1], uint8_t(0x14)); QCOMPARE(wire[2], uint8_t(0x01));
        // Event 1: 'A' down + 500ms (0x1F4) -> 0x31, 0xF4, 0x04
        QCOMPARE(wire[3], uint8_t(0x31)); QCOMPARE(wire[4], uint8_t(0xF4)); QCOMPARE(wire[5], uint8_t(0x04));
        // Event 2: 'A' up + 0ms -> 0xB0, 0x00, 0x04
        QCOMPARE(wire[6], uint8_t(0xB0)); QCOMPARE(wire[7], uint8_t(0x00)); QCOMPARE(wire[8], uint8_t(0x04));
        // Event 3: Mouse Left down -> 0x10, 0x00, 0x01
        QCOMPARE(wire[9], uint8_t(0x10)); QCOMPARE(wire[10], uint8_t(0x00)); QCOMPARE(wire[11], uint8_t(0x01));
        // Event 4: Cursor X +10 -> 0x40, 0x00, 0x0A
        QCOMPARE(wire[12], uint8_t(0x40)); QCOMPARE(wire[13], uint8_t(0x00)); QCOMPARE(wire[14], uint8_t(0x0A));
        // Event 5: Wheel -2 -> 0x60, 0x00, 0xFE
        QCOMPARE(wire[15], uint8_t(0x60)); QCOMPARE(wire[16], uint8_t(0x00)); QCOMPARE(wire[17], uint8_t(0xFE));

        // Multi-chunk test: 10 events = 30 wire bytes -> 2 packets (25 + 5 bytes)
        std::vector<MacroAction> many;
        for (int i = 0; i < 10; ++i) many.push_back(MacroAction::makeKey(0x41, false));
        uint8_t seq = 1;
        auto frames = buildMacroPackets(seq, 3, many);
        QCOMPARE(frames.size(), size_t(2));
        QCOMPARE(frames[0][1], uint8_t(0x10));
        QCOMPARE(frames[0][3], uint8_t(0x02)); // part 0 of 2
        QCOMPARE(frames[0][5], uint8_t(26));   // chunkLen(25) + 1
        QCOMPARE(frames[0][6], uint8_t(3));    // slot 3
        QCOMPARE(frames[1][3], uint8_t(0x12)); // part 1 of 2
        QCOMPARE(frames[1][5], uint8_t(6));    // chunkLen(5) + 1
        QCOMPARE(frames[1][6], uint8_t(3));

        Frame32 clr = buildMacroClearPacket(seq);
        QCOMPARE(clr[1], uint8_t(0x11));
        QCOMPARE(clr[5], uint8_t(0xFF));
    }

    void testReport04And05Parsing() {
        const uint8_t r05[32] = {0x05, '1', '0', '1', '0', 0x01, 0x01, 0x00, 0x02, 0x01};
        DeviceStatus st;
        st.productId = 0x026F;
        QVERIFY(parseReport05(r05, sizeof(r05), st));
        QVERIFY(st.report05Valid);
        QVERIFY(st.online);
        QVERIFY(!st.hasReport04);
        QVERIFY(!st.hasBattery);

        // Live captured Input Report 0x04 (wireless): 04 01 04 01 64 00 00 00 01 20 ...
        const uint8_t r04[32] = {0x04, 0x01, 0x04, 0x01, 0x64, 0x00, 0x00, 0x00, 0x01, 0x20};
        QVERIFY(parseReport04(r04, sizeof(r04), st));
        QVERIFY(st.online);
        QVERIFY(st.hasReport04);
        QVERIFY(st.hasBattery);
        QCOMPARE(st.activeDpiStage, 4);
        QCOMPARE(st.pollingRateHz, 1000);
        QCOMPARE(st.batteryPercent, 100);
        QCOMPARE(st.chargingState, 0);
        QCOMPARE(st.lightingMode, 0);
        QCOMPARE(st.maxPollingTier, 1);
        QCOMPARE(st.sensorId, uint16_t(0x3220));

        // Offline wireless Report 0x04 resets online, hasReport04, and hasBattery
        const uint8_t r04Sleep[32] = {0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
        QVERIFY(parseReport04(r04Sleep, sizeof(r04Sleep), st));
        QVERIFY(!st.online);
        QVERIFY(!st.hasReport04);
        QVERIFY(!st.hasBattery);

        // Full charge (chargingState == 2) forces batteryPercent == 100
        const uint8_t r04Full[32] = {0x04, 0x01, 0x02, 0x01, 0x15, 0x02, 0x00, 0x00, 0x01, 0x20};
        DeviceStatus stFull;
        stFull.productId = 0x026E;
        QVERIFY(parseReport04(r04Full, sizeof(r04Full), stFull));
        QVERIFY(stFull.online);
        QVERIFY(stFull.hasReport04);
        QVERIFY(stFull.hasBattery);
        QCOMPARE(stFull.chargingState, 2);
        QCOMPARE(stFull.batteryPercent, 100);

        // Wired priority & live captured wired Input Report 0x04: 04 01 02 01 00 01 01 00 01 20
        QCOMPARE(kProductIds[0], uint16_t(0x026E));
        const uint8_t r04Wired[32] = {0x04, 0x01, 0x02, 0x01, 0x00, 0x01, 0x01, 0x00, 0x01, 0x20};
        DeviceStatus stWired;
        stWired.productId = 0x026E;
        QVERIFY(parseReport04(r04Wired, sizeof(r04Wired), stWired));
        QVERIFY(stWired.online);
        QVERIFY(stWired.hasReport04);
        QVERIFY(stWired.hasBattery);
        QCOMPARE(stWired.activeDpiStage, 2);
        QCOMPARE(stWired.pollingRateHz, 1000);
        QCOMPARE(stWired.batteryPercent, 0);
        QCOMPARE(stWired.chargingState, 1);
        QCOMPARE(stWired.lightingMode, 1);
        QCOMPARE(stWired.maxPollingTier, 1);
        QCOMPARE(stWired.sensorId, uint16_t(0x3220));

        // Wired USB remains online and hasReport04 == true even when data[1] == 0
        const uint8_t r04WiredByte1Zero[32] = {0x04, 0x00, 0x02, 0x01, 0x15, 0x01, 0x00, 0x00, 0x01, 0x20};
        DeviceStatus stWiredZero;
        stWiredZero.productId = 0x026E;
        QVERIFY(parseReport04(r04WiredByte1Zero, sizeof(r04WiredByte1Zero), stWiredZero));
        QVERIFY(stWiredZero.online);
        QVERIFY(stWiredZero.hasReport04);
        QVERIFY(stWiredZero.hasBattery);
        QCOMPARE(stWiredZero.chargingState, 1);
        QCOMPARE(stWiredZero.batteryPercent, 21);

        // Bluetooth (0x026D) remains online and parses dual-rate BT (data[8] == '1' -> 250 Hz max)
        const uint8_t r04Bt[32] = {0x04, 0x00, 0x02, 0x04, 0x64, 0x00, 0x00, 0x00, 0x31, 0x20};
        DeviceStatus stBt;
        stBt.productId = 0x026D;
        QVERIFY(parseReport04(r04Bt, sizeof(r04Bt), stBt));
        QVERIFY(stBt.online);
        QVERIFY(stBt.hasReport04);
        QVERIFY(stBt.hasBattery);
        QCOMPARE(stBt.activeDpiStage, 2);
        QCOMPARE(stBt.pollingRateHz, 250);
        QCOMPARE(stBt.btMaxPollingHz, 250);
        QCOMPARE(stBt.batteryPercent, 100);
        QCOMPARE(stBt.chargingState, 0);
        QCOMPARE(stBt.sensorId, uint16_t(0x3220));

        // Legacy single-rate Bluetooth (data[8] != '1' -> 125 Hz max)
        const uint8_t r04BtLegacy[32] = {0x04, 0x00, 0x01, 0x08, 0x5A, 0x00, 0x00, 0x00, 0x01, 0x20};
        DeviceStatus stBtLegacy;
        stBtLegacy.productId = 0x026D;
        QVERIFY(parseReport04(r04BtLegacy, sizeof(r04BtLegacy), stBtLegacy));
        QCOMPARE(stBtLegacy.pollingRateHz, 125);
        QCOMPARE(stBtLegacy.btMaxPollingHz, 125);
        QCOMPARE(stBtLegacy.batteryPercent, 90);
    }

    void testPsfRoundTripWithVendorFile() {
        const QString vendorPsf = QStringLiteral(THRONE_SOURCE_DIR "/extracted/app/config/default0.psf");
        if (!QFile::exists(vendorPsf)) {
            QSKIP("Vendor default0.psf fixture is not present in this checkout");
        }

        Profile p1;
        QVERIFY(ProfileStore::loadPsf(vendorPsf, p1));
        QCOMPARE(p1.name, QString("Profile1"));
        QCOMPARE(p1.perf.pollingRateHz, 500);
        QCOMPARE(p1.perf.lod, 2);
        QCOMPARE(p1.dpi.activeStage, 2);
        QCOMPARE(p1.dpi.enableMask, uint8_t(0x3F));
        QCOMPARE(p1.keys[0], (KeyCode{0x10, 0x01, 0x00}));
        QCOMPARE(p1.keys[3], (KeyCode{0x10, 0x10, 0x00}));
        QCOMPARE(p1.keys[4], (KeyCode{0x10, 0x08, 0x00}));
        QCOMPARE(p1.keys[5], (KeyCode{0x40, 0x01, 0x00}));

        QTemporaryDir tmp;
        QString outPath = tmp.filePath("roundtrip.psf");
        QVERIFY(ProfileStore::savePsf(outPath, p1));

        // Verify UTF-16LE BOM
        QFile rf(outPath);
        QVERIFY(rf.open(QIODevice::ReadOnly));
        QByteArray raw = rf.read(4);
        QCOMPARE(static_cast<uint8_t>(raw[0]), uint8_t(0xFF));
        QCOMPARE(static_cast<uint8_t>(raw[1]), uint8_t(0xFE));

        Profile p2;
        QVERIFY(ProfileStore::loadPsf(outPath, p2));
        QCOMPARE(p2.name, p1.name);
        QCOMPARE(p2.perf.pollingRateHz, p1.perf.pollingRateHz);
        QCOMPARE(p2.perf.lod, p1.perf.lod);
        QCOMPARE(p2.dpi.dpiX, p1.dpi.dpiX);
        QCOMPARE(p2.dpi.dpiY, p1.dpi.dpiY);
        QCOMPARE(p2.dpi.colors, p1.dpi.colors);
        QCOMPARE(p2.keys, p1.keys);
    }

    void testKeyDescriptionsAndTurkishScancodeFallback() {
        QCOMPARE(describeKeyCode({0x70, 0x08, 0x00}, true), QString("Win"));
        QCOMPARE(describeKeyCode({0x70, 0x01, 0x00}, true), QString("Ctrl"));
        QCOMPARE(describeKeyCode({0x70, 0x00, 0x2C}, true), QString("Space"));
        QCOMPARE(describeKeyCode({0x70, 0x03, 0x16}, true), QString("Ctrl+Shift+S"));
        QCOMPARE(describeKeyCode({0x60, 0x04, 0x00}, true), QString("Işık Efekti Değiştir"));

#ifdef Q_OS_WIN
        // Windows reports the final virtual-key code directly, including
        // layout-specific Turkish characters and numpad Enter.
        QCOMPARE(qtKeyToVk(0x0131, 0, 0x49), uint8_t(0x49));
        QCOMPARE(qtKeyToVk(0x011E, 0, 0xDB), uint8_t(0xDB));
        QCOMPARE(vkToHidUsage(qtKeyToVk(0x011E, 0, 0xDB)), uint8_t(0x2F));
        QCOMPARE(qtKeyToVk(Qt::Key_Ccedilla, 0, 0xBE), uint8_t(0xBE));
        QCOMPARE(vkToHidUsage(qtKeyToVk(Qt::Key_Ccedilla, 0, 0xBE)), uint8_t(0x37));
        QCOMPARE(qtKeyToVk(Qt::Key_Return, 0x1C, 0x0D), uint8_t(0x0D));
        QCOMPARE(qtKeyToVk(Qt::Key_Enter, 0x11C, 0x0D), uint8_t(0x0E));
#else
        QCOMPARE(qtKeyToVk(0x0131, 23 + 8), uint8_t(0x49));
        QCOMPARE(qtKeyToVk(0x011E, 26 + 8), uint8_t(0xDB));
        QCOMPARE(vkToHidUsage(qtKeyToVk(0x011E, 26 + 8)), uint8_t(0x2F));
        QCOMPARE(qtKeyToVk(Qt::Key_Ccedilla, 52 + 8), uint8_t(0xBE));
        QCOMPARE(vkToHidUsage(qtKeyToVk(Qt::Key_Ccedilla, 52 + 8)), uint8_t(0x37));
#endif

        for (const auto& preset : allKeyPresets()) {
            QVERIFY(preset.id != "switch_effect");
        }
    }

    void testSectionScopedProfileMergeAndPsfSixDigitHex() {
        Profile base = Profile::makeDefault(0);
        Profile buttonsCopy = base;
        Profile dpiCopy = base;
        Profile perfCopy = base;

        // 1. Edit button 3 on ButtonsPage copy and merge
        buttonsCopy.keys[3] = {0x70, 0x08, 0x00};
        buttonsCopy.keyNames[3] = "Win";
        base.mergeButtonsFrom(buttonsCopy);

        // 2. Edit DPI on stale DpiPage copy and merge -> button 3 MUST survive!
        dpiCopy.dpi.dpiX[0] = 600;
        dpiCopy.dpi.dpiY[0] = 600;
        dpiCopy.dpi.enableMask = 0x1E;
        base.mergeDpiFrom(dpiCopy);

        // 3. Edit Performance on stale PerformancePage copy and merge -> buttons & DPI MUST survive!
        perfCopy.perf.pollingRateHz = 1000;
        perfCopy.perf.lod = 1;
        base.mergePerformanceFrom(perfCopy);

        QCOMPARE(base.keys[3], (KeyCode{0x70, 0x08, 0x00}));
        QCOMPARE(base.dpi.dpiX[0], 600);
        QCOMPARE(base.dpi.enableMask, uint8_t(0x1E));
        QCOMPARE(base.perf.pollingRateHz, 1000);
        QCOMPARE(base.perf.lod, 1);

        QTemporaryDir tmp;
        QString outPath = tmp.filePath("merged.psf");
        QVERIFY(ProfileStore::savePsf(outPath, base));

        QFile rf(outPath);
        QVERIFY(rf.open(QIODevice::ReadOnly));
        QByteArray raw = rf.readAll();
        QVERIFY(raw.size() > 2);
        QString decoded = QString::fromUtf16(reinterpret_cast<const char16_t*>(raw.constData() + 2), (raw.size() - 2) / 2);
        QVERIFY(decoded.contains("PollingRateValue=030000"));
        QVERIFY(decoded.contains("Lighting1ModeValue=010000"));

        Profile reloaded;
        QVERIFY(ProfileStore::loadPsf(outPath, reloaded));
        QCOMPARE(reloaded.keys[3], (KeyCode{0x70, 0x08, 0x00}));
        QCOMPARE(reloaded.dpi.dpiX[0], 600);
        QCOMPARE(reloaded.dpi.enableMask, uint8_t(0x1E));
        QCOMPARE(reloaded.perf.pollingRateHz, 1000);
        QCOMPARE(reloaded.perf.lod, 1);
    }

    void testSingleInstanceNotifyAndAcquire() {
        QString sockName = QString("throne-m1-test-%1").arg(QCoreApplication::applicationPid());
        SingleInstance s1(sockName);
        QVERIFY(!s1.tryNotifyExisting());
        QVERIFY(s1.startListening());

        QSignalSpy spy(&s1, &SingleInstance::activateRequested);
        SingleInstance s2(sockName);
        QVERIFY(s2.tryNotifyExisting());
        QTRY_COMPARE(spy.count(), 1);
    }

    void testThemeSettingPersistence() {
        QTemporaryDir tmp;
        {
            ProfileStore store(tmp.path());
            store.loadAll();
            QCOMPARE(store.settings().theme, QString("system"));
            store.settings().theme = "throne-dark";
            store.saveSettings();
        }
        {
            ProfileStore reloaded(tmp.path());
            reloaded.loadAll();
            QCOMPARE(reloaded.settings().theme, QString("throne-dark"));
        }
    }
};

QTEST_MAIN(TestProtocol)
#include "test_protocol.moc"
