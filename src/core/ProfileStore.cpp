#include "ProfileStore.h"

#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>
#include <QStringConverter>
#include <algorithm>

namespace throne {

namespace {

QString decodeTextAuto(const QByteArray& raw) {
    if (raw.size() >= 2 && static_cast<uint8_t>(raw[0]) == 0xFF && static_cast<uint8_t>(raw[1]) == 0xFE) {
        auto conv = QStringDecoder(QStringDecoder::Utf16LE);
        return conv.decode(raw.mid(2));
    }
    if (raw.size() >= 2 && static_cast<uint8_t>(raw[0]) == 0xFE && static_cast<uint8_t>(raw[1]) == 0xFF) {
        auto conv = QStringDecoder(QStringDecoder::Utf16BE);
        return conv.decode(raw.mid(2));
    }
    return QString::fromUtf8(raw);
}

QByteArray encodeUtf16LeBom(const QString& text) {
    QByteArray out;
    out.append(static_cast<char>(0xFF));
    out.append(static_cast<char>(0xFE));
    auto conv = QStringEncoder(QStringEncoder::Utf16LE);
    out.append(conv.encode(text));
    return out;
}

uint32_t parseHex24(const QString& s, uint32_t fallback = 0) {
    bool ok = false;
    uint32_t v = s.trimmed().toUInt(&ok, 16);
    return ok ? v : fallback;
}

int parseHexByte(const QString& s, int fallback = 0) {
    bool ok = false;
    int v = s.trimmed().toInt(&ok, 16);
    return ok ? v : fallback;
}

KeyCode parseKeyCodeHex(const QString& s, KeyCode fallback) {
    QString t = s.trimmed();
    if (t.size() < 6) return fallback;
    bool ok1 = false, ok2 = false, ok3 = false;
    uint8_t b0 = static_cast<uint8_t>(t.mid(0, 2).toUInt(&ok1, 16));
    uint8_t b1 = static_cast<uint8_t>(t.mid(2, 2).toUInt(&ok2, 16));
    uint8_t b2 = static_cast<uint8_t>(t.mid(4, 2).toUInt(&ok3, 16));
    if (!ok1 || !ok2 || !ok3) return fallback;
    return {b0, b1, b2};
}

std::vector<MacroAction> parseAllActionHex(const QString& hex, int actionNum) {
    std::vector<MacroAction> list;
    QString t = hex.trimmed();
    int maxCount = std::min(actionNum, static_cast<int>(t.size() / 8));
    for (int i = 0; i < maxCount; ++i) {
        QString chunk = t.mid(i * 8, 8);
        bool ok = false;
        uint32_t word = chunk.toUInt(&ok, 16);
        if (!ok) break;
        MacroAction a;
        a.typeOrVk = static_cast<uint8_t>((word >> 24) & 0xFF);
        a.flags    = static_cast<uint8_t>((word >> 16) & 0xFF);
        a.paramHi  = static_cast<uint8_t>((word >> 8) & 0xFF);
        a.paramLo  = static_cast<uint8_t>(word & 0xFF);
        if (a.typeOrVk == 0 && a.flags == 0 && a.paramHi == 0 && a.paramLo == 0) break;
        list.push_back(a);
    }
    return list;
}

QString formatAllActionHex(const std::vector<MacroAction>& actions) {
    QString out;
    out.reserve(kPsfMacroActions * 8);
    for (int i = 0; i < kPsfMacroActions; ++i) {
        if (i < static_cast<int>(actions.size())) {
            const auto& a = actions[i];
            out += QString("%1%2%3%4")
                .arg(a.typeOrVk, 2, 16, QChar('0'))
                .arg(a.flags, 2, 16, QChar('0'))
                .arg(a.paramHi, 2, 16, QChar('0'))
                .arg(a.paramLo, 2, 16, QChar('0'))
                .toUpper();
        } else {
            out += "00000000";
        }
    }
    return out;
}

void parsePipeBytes(const QString& s, std::array<uint8_t, 10>& dst) {
    QStringList parts = s.trimmed().split('|', Qt::SkipEmptyParts);
    for (int i = 0; i < 10 && i < parts.size(); ++i) {
        dst[i] = static_cast<uint8_t>(parseHexByte(parts[i], dst[i]));
    }
}

QString formatPipeBytes(const std::array<uint8_t, 10>& src) {
    QStringList parts;
    for (int i = 0; i < 10; ++i) {
        parts << QString("%1").arg(src[i], 2, 16, QChar('0')).toUpper();
    }
    return parts.join('|');
}

QString hex2(uint8_t v)  { return QString("%1").arg(v, 2, 16, QChar('0')).toUpper(); }
QString hex4(uint16_t v) { return QString("%1").arg(v, 4, 16, QChar('0')).toUpper(); }
QString hex6(uint32_t v) { return QString("%1").arg(v & 0xFFFFFFu, 6, 16, QChar('0')).toUpper(); }

} // namespace

ProfileStore::ProfileStore(const QString& configDir) {
    if (!configDir.isEmpty()) {
        dir_ = configDir;
    } else {
        dir_ = QStandardPaths::writableLocation(QStandardPaths::ConfigLocation) + "/throne-m1";
    }
    QDir().mkpath(dir_);
    for (int i = 0; i < kProfileCount; ++i) {
        profiles_[i] = Profile::makeDefault(i);
    }
}

void ProfileStore::loadAll() {
    QFile sf(dir_ + "/settings.json");
    if (sf.open(QIODevice::ReadOnly)) {
        auto doc = QJsonDocument::fromJson(sf.readAll());
        if (doc.isObject()) {
            auto o = doc.object();
            settings_.activeProfile = std::clamp(o.value("activeProfile").toInt(0), 0, kProfileCount - 1);
            settings_.language = o.value("language").toString("tr");
            QString th = o.value("theme").toString("system");
            settings_.theme = (th == "throne-dark") ? QString("throne-dark") : QString("system");
            settings_.minimizeToTray = o.value("minimizeToTray").toBool(false);
        }
    }

    for (int i = 0; i < kProfileCount; ++i) {
        QString ppath = QString("%1/profile%2.psf").arg(dir_).arg(i);
        if (QFile::exists(ppath)) {
            loadPsf(ppath, profiles_[i]);
        } else {
            profiles_[i] = Profile::makeDefault(i);
            savePsf(ppath, profiles_[i]);
        }
    }

    QFile mf(dir_ + "/macros.json");
    if (mf.open(QIODevice::ReadOnly)) {
        auto doc = QJsonDocument::fromJson(mf.readAll());
        if (doc.isArray()) {
            macros_.clear();
            for (const auto& v : doc.array()) {
                auto o = v.toObject();
                MacroDef m;
                m.id = o.value("id").toInt(nextMacroId());
                m.name = o.value("name").toString("Macro");
                m.loopType = static_cast<uint8_t>(o.value("loopType").toInt(1));
                m.loopCount = static_cast<uint8_t>(o.value("loopCount").toInt(1));
                for (const auto& av : o.value("actions").toArray()) {
                    auto ao = av.toObject();
                    MacroAction a;
                    a.typeOrVk = static_cast<uint8_t>(ao.value("t").toInt());
                    a.flags = static_cast<uint8_t>(ao.value("f").toInt());
                    a.paramHi = static_cast<uint8_t>(ao.value("h").toInt());
                    a.paramLo = static_cast<uint8_t>(ao.value("l").toInt());
                    m.actions.push_back(a);
                }
                macros_.push_back(std::move(m));
            }
        }
    }
}

void ProfileStore::saveAll() const {
    saveSettings();
    for (int i = 0; i < kProfileCount; ++i) {
        saveProfile(i);
    }
    saveMacros();
}

void ProfileStore::saveSettings() const {
    QJsonObject o;
    o["activeProfile"] = settings_.activeProfile;
    o["language"] = settings_.language;
    o["theme"] = settings_.theme;
    o["minimizeToTray"] = settings_.minimizeToTray;
    QFile f(dir_ + "/settings.json");
    if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        f.write(QJsonDocument(o).toJson(QJsonDocument::Indented));
    }
}

void ProfileStore::saveProfile(int index) const {
    if (index < 0 || index >= kProfileCount) return;
    savePsf(QString("%1/profile%2.psf").arg(dir_).arg(index), profiles_[index]);
}

void ProfileStore::saveMacros() const {
    QJsonArray arr;
    for (const auto& m : macros_) {
        QJsonObject o;
        o["id"] = m.id;
        o["name"] = m.name;
        o["loopType"] = m.loopType;
        o["loopCount"] = m.loopCount;
        QJsonArray acts;
        for (const auto& a : m.actions) {
            QJsonObject ao;
            ao["t"] = a.typeOrVk;
            ao["f"] = a.flags;
            ao["h"] = a.paramHi;
            ao["l"] = a.paramLo;
            acts.append(ao);
        }
        o["actions"] = acts;
        arr.append(o);
    }
    QFile f(dir_ + "/macros.json");
    if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        f.write(QJsonDocument(arr).toJson(QJsonDocument::Indented));
    }
}

Profile& ProfileStore::profile(int index) {
    return profiles_[std::clamp(index, 0, kProfileCount - 1)];
}

const Profile& ProfileStore::profile(int index) const {
    return profiles_[std::clamp(index, 0, kProfileCount - 1)];
}

const MacroDef* ProfileStore::findMacroById(int id) const {
    for (const auto& m : macros_) {
        if (m.id == id) return &m;
    }
    return nullptr;
}

int ProfileStore::nextMacroId() const {
    int mx = 0;
    for (const auto& m : macros_) mx = std::max(mx, m.id);
    return mx + 1;
}

bool ProfileStore::loadPsf(const QString& path, Profile& out, const SensorInfo& sensor) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return false;
    QString text = decodeTextAuto(f.readAll());
    if (text.isEmpty()) return false;

    Profile p = Profile::makeDefault(0);
    int currentKeyIdx = -1;
    int pendingActionNum = 0;

    const QStringList lines = text.split('\n');
    for (QString rawLine : lines) {
        QString line = rawLine.trimmed();
        if (line.isEmpty() || line.startsWith('[')) continue;
        int eq = line.indexOf('=');
        if (eq < 0) continue;
        QString k = line.left(eq).trimmed();
        QString v = line.mid(eq + 1).trimmed();

        if (k == "ProfileName") p.name = v;
        else if (k == "GameFile0") p.gameFiles[0] = v;
        else if (k == "GameFile1") p.gameFiles[1] = v;
        else if (k == "GameFile2") p.gameFiles[2] = v;
        else if (k == "DoubleClickSpeed") p.doubleClickSpeed = v.toInt();
        else if (k == "PointerSpeed") p.pointerSpeed = v.toInt();
        else if (k == "AccelerationEnable") p.accelerationEnable = v.toInt();
        else if (k == "ScrollWheelSpeed") p.scrollWheelSpeed = v.toInt();
        else if (k == "ScrollWheelPageEnable") p.scrollWheelPageEnable = v.toInt();
        else if (k == "TiltSpeed") p.tiltSpeed = v.toInt();
        else if (k == "Sensitivity_X") p.sensitivityX = v.toInt();
        else if (k == "Sensitivity_Y") p.sensitivityY = v.toInt();
        else if (k == "XYSynchronous") p.dpi.xySync = (v.toInt() != 0);
        else if (k == "RightLeftHandMode") p.rightLeftHandMode = v.toInt();
        else if (k == "MoveLightingOnOffMode") p.perf.moveLightingOff = (v.toInt() != 0);
        else if (k == "PowerDownTime") p.perf.powerDownMinutes = std::clamp(v.toInt(), 1, 60);
        else if (k == "LiftDetectionHeight" || k == "LiftDetectionValue") {
            int val = (k == "LiftDetectionValue") ? parseHexByte(v, 2) : v.toInt();
            p.perf.lod = val;
        }
        else if (k == "KeyDebounce") p.perf.debounceMs = std::clamp(v.toInt(), 0, 30);
        else if (k == "MotionWakeup") p.perf.motionWakeup = (v.toInt() != 0);
        else if (k == "AngleSnap" || k == "AngleSnapValue") {
            p.perf.angleSnap = (k == "AngleSnapValue") ? (parseHexByte(v, 0) != 0) : (v.toInt() != 0);
        }
        else if (k == "MotionSync") p.perf.motionSync = (v.toInt() != 0);
        else if (k == "RippleControl") p.perf.rippleControl = (v.toInt() != 0);
        else if (k == "DPIOffOnFlagValue") p.dpi.enableMask = static_cast<uint8_t>(parseHexByte(v, 0x3F));
        else if (k == "CurrentDPILevelValue") p.dpi.activeStage = std::clamp(parseHexByte(v, 2), 0, 6);
        else if (k == "PollingRateValue") {
            uint8_t code = static_cast<uint8_t>(parseHexByte(v.left(2), 2));
            // Note: in .psf, PollingRateValue stores profile index 0..6 OR hardware code depending on version:
            // default0.psf has PollingRateName=500HZ and PollingRateValue=020000 (index 2 -> 500Hz).
            static const int idxToHz[] = {125, 250, 500, 1000, 2000, 4000, 8000};
            if (code <= 6) p.perf.pollingRateHz = idxToHz[code];
        } else if (k == "PollingRateName") {
            QString u = v.toUpper();
            if (u.startsWith("125")) p.perf.pollingRateHz = 125;
            else if (u.startsWith("250")) p.perf.pollingRateHz = 250;
            else if (u.startsWith("500")) p.perf.pollingRateHz = 500;
            else if (u.startsWith("1000")) p.perf.pollingRateHz = 1000;
            else if (u.startsWith("2000")) p.perf.pollingRateHz = 2000;
            else if (u.startsWith("4000")) p.perf.pollingRateHz = 4000;
            else if (u.startsWith("8000")) p.perf.pollingRateHz = 8000;
        }
        else if (k == "Lighting1ModeValue") p.lighting.mode = static_cast<uint8_t>(parseHexByte(v.left(2), 1));
        else if (k == "Lighting1OffOn") p.lighting.enabled = (parseHexByte(v, 1) != 0);
        else if (k == "Lighting1Speed") parsePipeBytes(v, p.lighting.speed);
        else if (k == "Lighting1Brightness") parsePipeBytes(v, p.lighting.brightness);
        else if (k == "Lighting1Direction") parsePipeBytes(v, p.lighting.direction);
        else if (k == "Lighting2OffOn") p.lighting2OffOn = parseHexByte(v, 0);
        else if (k == "Lighting2ModeValue") p.lighting2Mode = parseHex24(v, 0x010000);
        else if (k == "Lighting2Speed") p.lighting2Speed = parseHexByte(v, 0);
        else if (k == "Lighting2Brightness") p.lighting2Brightness = parseHexByte(v, 0);
        else if (k == "Lighting2FixedColor") p.lighting2FixedColor = parseHex24(v, 0);
        else if (k.startsWith("XYSetting") && k.endsWith("Value")) {
            int stage = k.mid(9, k.size() - 14).toInt() - 1;
            if (stage >= 0 && stage < 8) {
                uint16_t code = static_cast<uint16_t>(parseHexByte(v, 0));
                int dpi = sensorCodeToDpi(code, sensor);
                p.dpi.dpiX[stage] = dpi;
                p.dpi.dpiY[stage] = dpi;
            }
        } else if (k.startsWith("XYSetting") && k.endsWith("ValueX")) {
            int stage = k.mid(9, k.size() - 15).toInt() - 1;
            if (stage >= 0 && stage < 8) {
                uint16_t code = static_cast<uint16_t>(v.toUInt(nullptr, 16));
                p.dpi.dpiX[stage] = sensorCodeToDpi(code, sensor);
            }
        } else if (k.startsWith("XYSetting") && k.endsWith("ValueY")) {
            int stage = k.mid(9, k.size() - 15).toInt() - 1;
            if (stage >= 0 && stage < 8) {
                uint16_t code = static_cast<uint16_t>(v.toUInt(nullptr, 16));
                p.dpi.dpiY[stage] = sensorCodeToDpi(code, sensor);
            }
        } else if (k.startsWith("DPILevelIndication") && k.endsWith("Valuer")) {
            int stage = k.mid(18, k.size() - 24).toInt();
            if (stage >= 0 && stage < 8) {
                p.dpi.colors[stage] = parseHex24(v, p.dpi.colors[stage]);
            }
        } else if (k.startsWith("Key") && k.endsWith("Name") && k.size() == 8) {
            int idx = k.mid(3, 1).toInt();
            if (idx >= 0 && idx < kButtonCount) {
                currentKeyIdx = idx;
                p.keyNames[idx] = v;
            }
        } else if (k.startsWith("Key") && k.endsWith("URL") && k.size() == 7) {
            int idx = k.mid(3, 1).toInt();
            if (idx >= 0 && idx < kButtonCount) p.keyUrls[idx] = v;
        } else if (k.startsWith("Key") && k.endsWith("Value") && k.size() == 9) {
            int idx = k.mid(3, 1).toInt();
            if (idx >= 0 && idx < kButtonCount) {
                currentKeyIdx = idx;
                p.keys[idx] = parseKeyCodeHex(v, p.keys[idx]);
            }
        } else if (k == "MacroKeyIndex" && currentKeyIdx >= 0 && currentKeyIdx < kButtonCount) {
            p.keyMacroIds[currentKeyIdx] = v.toInt();
        } else if (k.startsWith("MacroKey") && k.endsWith("Name") && k.size() == 13) {
            int idx = k.mid(8, 1).toInt();
            if (idx >= 0 && idx < kButtonCount) {
                currentKeyIdx = idx;
                p.keyMacros[idx].name = v;
            }
        } else if (k == "MacroActionNum" && currentKeyIdx >= 0 && currentKeyIdx < kButtonCount) {
            pendingActionNum = v.toInt();
        } else if (k == "AllAction" && currentKeyIdx >= 0 && currentKeyIdx < kButtonCount) {
            p.keyMacros[currentKeyIdx].actions = parseAllActionHex(v, pendingActionNum);
            p.keyMacros[currentKeyIdx].loopType = static_cast<uint8_t>((p.keys[currentKeyIdx][1] >> 4) & 0x0F);
            if (p.keyMacros[currentKeyIdx].loopType == 0) p.keyMacros[currentKeyIdx].loopType = 1;
            p.keyMacros[currentKeyIdx].loopCount = std::max<uint8_t>(1, p.keys[currentKeyIdx][2]);
        }
    }

    out = std::move(p);
    return true;
}

bool ProfileStore::savePsf(const QString& path, const Profile& p, const SensorInfo& sensor) {
    QString s;
    s += "[Setting]\n";
    s += QString("ProfileName=%1\n").arg(p.name);
    s += QString("GameFile0=%1\n").arg(p.gameFiles[0]);
    s += QString("GameFile1=%1\n").arg(p.gameFiles[1]);
    s += QString("GameFile2=%1\n").arg(p.gameFiles[2]);
    s += QString("DoubleClickSpeed=%1\n").arg(p.doubleClickSpeed);
    s += QString("PointerSpeed=%1\n").arg(p.pointerSpeed);
    s += QString("AccelerationEnable=%1\n").arg(p.accelerationEnable);
    s += QString("ScrollWheelSpeed=%1\n").arg(p.scrollWheelSpeed);
    s += QString("ScrollWheelPageEnable=%1\n").arg(p.scrollWheelPageEnable);
    s += QString("TiltSpeed=%1\n").arg(p.tiltSpeed);
    s += QString("Sensitivity_X=%1\n").arg(p.sensitivityX);
    s += QString("Sensitivity_Y=%1\n").arg(p.sensitivityY);
    s += QString("XYSynchronous=%1\n").arg(p.dpi.xySync ? 1 : 0);
    s += QString("X_DPI=1\n");
    s += QString("Y_DPI=1\n");
    s += QString("RightLeftHandMode=%1\n").arg(p.rightLeftHandMode);
    s += QString("MoveLightingOnOffMode=%1\n").arg(p.perf.moveLightingOff ? 1 : 0);
    s += QString("PowerDownTime=%1\n").arg(p.perf.powerDownMinutes);
    s += QString("LiftDetectionHeight=%1\n").arg(p.perf.lod);
    s += QString("KeyDebounce=%1\n").arg(p.perf.debounceMs);
    s += QString("MotionWakeup=%1\n").arg(p.perf.motionWakeup ? 1 : 0);
    s += QString("AngleSnap=%1\n").arg(p.perf.angleSnap ? 1 : 0);
    s += QString("MotionSync=%1\n").arg(p.perf.motionSync ? 1 : 0);
    s += QString("RippleControl=%1\n").arg(p.perf.rippleControl ? 1 : 0);
    s += QString("DPIOffOnFlagValue=%1\n").arg(hex2(p.dpi.enableMask));

    for (int i = 0; i < 8; ++i) {
        uint16_t cx = dpiToSensorCode(p.dpi.dpiX[i], sensor);
        uint16_t cy = dpiToSensorCode(p.dpi.dpiY[i], sensor);
        s += QString("\tXYSetting%1ValueX=%2\n").arg(i + 1).arg(hex4(cx));
        s += QString("\tXYSetting%1ValueY=%2\n").arg(i + 1).arg(hex4(cy));
    }
    s += QString("\tCurrentDPILevelValue=%1\n").arg(hex2(static_cast<uint8_t>(p.dpi.activeStage)));
    for (int i = 0; i < 8; ++i) {
        s += QString("\tDPILevelIndication%1Valuer=%2\n").arg(i).arg(hex6(p.dpi.colors[i]));
    }
    s += QString("\tAngleSnapValue=%1\n").arg(hex2(p.perf.angleSnap ? 1 : 0));
    s += QString("\tLiftDetectionValue=%1\n").arg(hex2(static_cast<uint8_t>(p.perf.lod)));

    int prIdx = 3;
    switch (p.perf.pollingRateHz) {
        case 125: prIdx = 0; break;
        case 250: prIdx = 1; break;
        case 500: prIdx = 2; break;
        case 1000: prIdx = 3; break;
        case 2000: prIdx = 4; break;
        case 4000: prIdx = 5; break;
        case 8000: prIdx = 6; break;
    }
    s += QString("PollingRateName=%1HZ\n").arg(p.perf.pollingRateHz);
    s += QString("\tPollingRateValue=%1").arg(hex2(static_cast<uint8_t>(prIdx))) + "0000\n";

    s += QString("Lighting1Name=Effect\n");
    s += QString("\tLighting1ModeValue=%1").arg(hex2(p.lighting.mode)) + "0000\n";
    s += QString("\tLighting1OffOn=%1\n").arg(hex2(p.lighting.enabled ? 1 : 0));
    s += QString("\tLighting1Speed=%1\n").arg(formatPipeBytes(p.lighting.speed));
    s += QString("\tLighting1Brightness=%1\n").arg(formatPipeBytes(p.lighting.brightness));
    s += QString("\tLighting1Direction=%1\n").arg(formatPipeBytes(p.lighting.direction));

    s += QString("Lighting2Name=Effect\n");
    s += QString("\tLighting2ModeValue=%1\n").arg(hex6(p.lighting2Mode));
    s += QString("\tLighting2OffOn=%1\n").arg(hex2(static_cast<uint8_t>(p.lighting2OffOn)));
    s += QString("\tLighting2Speed=%1\n").arg(hex2(static_cast<uint8_t>(p.lighting2Speed)));
    s += QString("\tLighting2Brightness=%1\n").arg(hex2(static_cast<uint8_t>(p.lighting2Brightness)));
    s += QString("\tLighting2FixedColor=%1\n").arg(hex6(p.lighting2FixedColor));

    for (int i = 0; i < kButtonCount; ++i) {
        QString kname = p.keyNames[i].isEmpty() ? describeKeyCode(p.keys[i], false) : p.keyNames[i];
        s += QString("Key%1Name=%2\n").arg(i).arg(kname);
        s += QString("\tKey%1URL=%2\n").arg(i).arg(p.keyUrls[i]);
        s += QString("\tKey%1Value=%2%3%4\n")
            .arg(i)
            .arg(hex2(p.keys[i][0]))
            .arg(hex2(p.keys[i][1]))
            .arg(hex2(p.keys[i][2]));
        s += QString("\tMacroKeyIndex=%1\n").arg(p.keyMacroIds[i]);
        s += QString("\tMacroKey%1Name=%2\n").arg(i).arg(p.keyMacros[i].name);
        s += QString("\t\tMacroActionNum=%1\n").arg(p.keyMacros[i].actions.size());
        s += QString("\t\tAllAction=%1\n").arg(formatAllActionHex(p.keyMacros[i].actions));
    }

    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
    f.write(encodeUtf16LeBom(s));
    return true;
}

bool ProfileStore::loadMlf(const QString& path, std::vector<MacroDef>& out) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return false;
    QString text = decodeTextAuto(f.readAll());
    if (text.isEmpty()) return false;

    std::vector<MacroDef> loaded;
    MacroDef cur;
    bool inItem = false;
    bool isFolder = false;
    int pendingActions = 0;

    for (QString raw : text.split('\n')) {
        QString line = raw.trimmed();
        int eq = line.indexOf('=');
        if (eq < 0) continue;
        QString k = line.left(eq).trimmed();
        QString v = line.mid(eq + 1).trimmed();

        if (k == "MacroItemName") {
            if (inItem && !isFolder) loaded.push_back(cur);
            cur = MacroDef{};
            cur.name = v;
            inItem = true;
            isFolder = false;
            pendingActions = 0;
        } else if (k == "MacroItemIsFolder") {
            isFolder = (v.toInt() != 0);
        } else if (k == "MacroKeyIndex") {
            cur.id = v.toInt();
        } else if (k == "MacroKeyLoopType") {
            cur.loopType = static_cast<uint8_t>(std::max(1L, v.toLong()));
        } else if (k == "MacroKeyLoopNum") {
            cur.loopCount = static_cast<uint8_t>(std::clamp(v.toInt(), 1, 255));
        } else if (k == "MacroActionNum" || k == "MacroCommandActionNum") {
            pendingActions = v.toInt();
        } else if (k == "AllAction") {
            cur.actions = parseAllActionHex(v, pendingActions);
        }
    }
    if (inItem && !isFolder) loaded.push_back(cur);

    for (const auto& m : loaded) {
        out.push_back(m);
    }
    return true;
}

bool ProfileStore::saveMlf(const QString& path, const std::vector<MacroDef>& macros) {
    QString s;
    s += "[MacroLibrary]\n";
    s += QString("MacroKeyIndex=%1\n").arg(static_cast<int>(macros.size()) + 1);
    int idx = 0;
    for (const auto& m : macros) {
        s += QString("MacroItemLocation:stage=0;stage0Index=%1;stage1Index=-1;stage2Index=-1;\n").arg(idx++);
        s += QString("\tMacroItemName=%1\n").arg(m.name);
        s += QString("\tMacroItemIsFolder=0\n");
        s += QString("\tMacroItemFolderIsOpen=0\n");
        s += QString("\tMacroKeyIndex=%1\n").arg(m.id);
        s += QString("\tMacroKeyLoopType=%1\n").arg(m.loopType);
        s += QString("\tMacroKeyLoopNum=%1\n").arg(m.loopCount);
        s += QString("\tMacroActionNum=%1\n").arg(m.actions.size());
        s += QString("\tAllAction=%1\n").arg(formatAllActionHex(m.actions));
    }
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
    f.write(encodeUtf16LeBom(s));
    return true;
}

} // namespace throne
