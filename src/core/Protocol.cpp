#include "Protocol.h"

#include <QStringList>
#include <Qt>
#include <algorithm>
#include <cmath>
#include <cstring>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace throne {

namespace {

// Exact 256-byte VK -> HID usage table extracted from GamingMS.exe @ 0x624F20
constexpr std::array<uint8_t, 256> kVkToHidTable = [] {
    std::array<uint8_t, 256> t{};
    t[0x08] = 0x2A; // Backspace
    t[0x09] = 0x2B; // Tab
    t[0x0D] = 0x28; // Enter
    t[0x0E] = 0x58; // Numpad Enter
    t[0x13] = 0x48; // Pause
    t[0x14] = 0x39; // Caps Lock
    t[0x1B] = 0x29; // Escape
    t[0x20] = 0x2C; // Space
    t[0x21] = 0x4B; // Page Up
    t[0x22] = 0x4E; // Page Down
    t[0x23] = 0x4D; // End
    t[0x24] = 0x4A; // Home
    t[0x25] = 0x50; // Left
    t[0x26] = 0x52; // Up
    t[0x27] = 0x4F; // Right
    t[0x28] = 0x51; // Down
    t[0x2C] = 0x46; // PrintScreen
    t[0x2D] = 0x49; // Insert
    t[0x2E] = 0x4C; // Delete
    t[0x30] = 0x27; // 0
    for (int i = 0; i < 9; ++i) t[0x31 + i] = static_cast<uint8_t>(0x1E + i); // 1..9
    t[0x3B] = 0x29; // Esc alias
    for (int i = 0; i < 26; ++i) t[0x41 + i] = static_cast<uint8_t>(0x04 + i); // A..Z
    t[0x5B] = 0xE3; // LGui
    t[0x5C] = 0xE7; // RGui
    t[0x5D] = 0x65; // App/Menu
    t[0x5F] = 0x82; // Sleep
    t[0x60] = 0x62; // KP 0
    for (int i = 0; i < 9; ++i) t[0x61 + i] = static_cast<uint8_t>(0x59 + i); // KP 1..9
    t[0x6A] = 0x55; // KP *
    t[0x6B] = 0x57; // KP +
    t[0x6D] = 0x56; // KP -
    t[0x6E] = 0x63; // KP .
    t[0x6F] = 0x54; // KP /
    for (int i = 0; i < 12; ++i) t[0x70 + i] = static_cast<uint8_t>(0x3A + i); // F1..F12
    t[0x90] = 0x53; // Num Lock
    t[0x91] = 0x47; // Scroll Lock
    t[0xA0] = 0xE1; // LShift
    t[0xA1] = 0xE5; // RShift
    t[0xA2] = 0xE0; // LCtrl
    t[0xA3] = 0xE4; // RCtrl
    t[0xA4] = 0xE2; // LAlt
    t[0xA5] = 0x46; // (vendor table)
    t[0xBA] = 0x33; // ;
    t[0xBB] = 0x2E; // =
    t[0xBC] = 0x36; // ,
    t[0xBD] = 0x2D; // -
    t[0xBE] = 0x37; // .
    t[0xBF] = 0x38; // /
    t[0xC0] = 0x35; // `
    t[0xDB] = 0x2F; // [
    t[0xDC] = 0x31; // backslash
    t[0xDD] = 0x30; // ]
    t[0xDE] = 0x34; // '
    // Mouse & virtual codes used internally by GamingMS
    t[0xE0] = 0xF0; // Mouse Left
    t[0xE1] = 0xF1; // Mouse Right
    t[0xE2] = 0xF2; // Mouse Middle
    t[0xE3] = 0xF3; // Mouse Back
    t[0xE4] = 0xF4; // Mouse Forward
    t[0xE5] = 0xF5; // Cursor X
    t[0xE6] = 0xF6; // Cursor Y
    t[0xE7] = 0xF7; // Wheel
    t[0xF0] = 0x81;
    t[0xF1] = 0x83;
    t[0xF2] = 0x32;
    t[0xF3] = 0x64;
    t[0xF4] = 0x85;
    t[0xF5] = 0x87;
    t[0xF6] = 0x88;
    t[0xF7] = 0x89;
    t[0xF8] = 0x8A;
    t[0xF9] = 0x8B;
    t[0xFA] = 0x90;
    t[0xFB] = 0x91;
    return t;
}();

} // namespace

MacroAction MacroAction::makeDelay(int ms) {
    int clamped = std::clamp(ms, 1, 0xFFFFFF);
    return MacroAction{
        0x03,
        static_cast<uint8_t>((clamped >> 16) & 0xFF),
        static_cast<uint8_t>((clamped >> 8) & 0xFF),
        static_cast<uint8_t>(clamped & 0xFF),
    };
}

MacroAction MacroAction::makeKey(uint8_t vk, bool up) {
    return MacroAction{vk, static_cast<uint8_t>(up ? 0x80 : 0x00), 0x00, 0x00};
}

MacroAction MacroAction::makeMouseButton(uint8_t vkMouse, bool up) {
    return MacroAction{vkMouse, static_cast<uint8_t>(up ? 0x80 : 0x00), 0x00, 0x00};
}

MacroAction MacroAction::makeCursorMove(uint8_t axisVk, int8_t delta) {
    return MacroAction{axisVk, 0x00, 0x00, static_cast<uint8_t>(delta)};
}

Profile Profile::makeDefault(int index) {
    Profile p;
    p.name = QString("Profile%1").arg(index + 1);
    p.perf.pollingRateHz = 500;
    p.dpi.enableMask = 0x3F;
    p.dpi.activeStage = 2;
    return p;
}

SensorInfo sensorInfoFromByte(uint8_t b) {
    uint16_t id = 0x3220;
    switch (b) {
        case 0x04: id = 0x3104; break;
        case 0x06: id = 0x0205; break;
        case 0x09: id = 0x3809; break;
        case 0x11: id = 0x3311; break;
        case 0x12: id = 0x3212; break;
        case 0x20: id = 0x3220; break;
        case 0x25: id = 0x3325; break;
        case 0x27: id = 0x3327; break;
        case 0x35: id = 0x3335; break;
        case 0x50: id = 0x3950; break;
        case 0x60: id = 0x3360; break;
        case 0x70: id = 0x0070; break;
        case 0x89: id = 0x3389; break;
        case 0x95: id = 0x3395; break;
        case 0x99: id = 0x3399; break;
        default:   id = 0x3220; break;
    }
    return sensorInfoFromId(id);
}

SensorInfo sensorInfoFromId(uint16_t id) {
    switch (id) {
        case 0x3220: return {0x3220, "PAW3220", 100, 8000, 100, 80, 0};
        case 0x3311: return {0x3311, "PAW3311", 100, 12000, 100, 120, 0};
        case 0x3325: return {0x3325, "PMW3325", 100, 10000, 100, 100, 0};
        case 0x3327: return {0x3327, "PAW3327", 200, 12400, 100, 123, 1};
        case 0x3335: return {0x3335, "PMW3335", 100, 16000, 100, 160, 0};
        case 0x3360: return {0x3360, "PMW3360", 100, 12000, 100, 120, 0};
        case 0x3389: return {0x3389, "PMW3389", 100, 16000, 100, 160, 0};
        case 0x3395: return {0x3395, "PAW3395", 50, 26000, 50, 520, 0};
        case 0x3950: return {0x3950, "PAW3950", 50, 30000, 50, 600, 0};
        case 0x3399: return {0x3399, "PAW3399", 50, 20000, 50, 400, 0};
        case 0x0070: return {0x0070, "Sensor 0x70", 50, 30000, 50, 600, 0};
        default:     return {id, QString("Sensor 0x%1").arg(id, 4, 16, QChar('0')).toUpper(), 100, 8000, 100, 80, 0};
    }
}

uint16_t dpiToSensorCode(int dpi, const SensorInfo& sensor) {
    int clamped = std::clamp(dpi, sensor.minDpi, sensor.maxDpi);
    int idx = (clamped - sensor.minDpi) / sensor.stepDpi;
    idx = std::clamp(idx, 0, sensor.stepCount - 1);
    return static_cast<uint16_t>(idx + sensor.indexOffset);
}

int sensorCodeToDpi(uint16_t code, const SensorInfo& sensor) {
    int idx = static_cast<int>(code) - sensor.indexOffset;
    idx = std::clamp(idx, 0, sensor.stepCount - 1);
    return sensor.minDpi + idx * sensor.stepDpi;
}

uint8_t pollingRateToCode(int hz) {
    switch (hz) {
        case 125:  return 0x08;
        case 250:  return 0x04;
        case 500:  return 0x02;
        case 1000: return 0x01;
        case 2000: return 0x11;
        case 4000: return 0x12;
        case 8000: return 0x14;
        default:   return 0x01;
    }
}

int codeToPollingRate(uint8_t code) {
    switch (code) {
        case 0x08: return 125;
        case 0x04: return 250;
        case 0x02: return 500;
        case 0x01: return 1000;
        case 0x11: return 2000;
        case 0x12: return 4000;
        case 0x14: return 8000;
        default:   return 1000;
    }
}

uint8_t lodToCode(int lod) {
    if (lod == 1) return 1;
    if (lod == 2) return 2;
    return 7;
}

uint8_t computeChecksum(const Frame32& frame) {
    uint32_t sum = 0;
    for (size_t i = 0; i < frame.size(); ++i) {
        if (i == 4) continue;
        sum += frame[i];
    }
    return static_cast<uint8_t>(sum & 0xFF);
}

Frame32 makeCommandFrame(uint8_t cmd, uint8_t seq, uint8_t part, const uint8_t* payload, size_t payloadLen) {
    Frame32 f{};
    f[0] = 0x06;
    f[1] = cmd;
    f[2] = seq;
    f[3] = part;
    if (payload && payloadLen > 0) {
        size_t n = std::min(payloadLen, size_t{27});
        std::memcpy(f.data() + 5, payload, n);
    }
    f[4] = computeChecksum(f);
    return f;
}

Frame32 buildKeysPacket(uint8_t seq, const std::array<KeyCode, kButtonCount>& keys) {
    std::array<uint8_t, 27> payload{};
    // Wire order swaps slot 3 and slot 4 compared to profile order
    constexpr std::array<int, 9> wireOrder = {0, 1, 2, 4, 3, 5, 6, 7, 8};
    for (size_t i = 0; i < 9; ++i) {
        const auto& kc = keys[wireOrder[i]];
        payload[i * 3 + 0] = kc[0];
        payload[i * 3 + 1] = kc[1];
        payload[i * 3 + 2] = kc[2];
    }
    return makeCommandFrame(0x01, seq, 0x01, payload.data(), payload.size());
}

std::pair<Frame32, Frame32> buildDpiPackets(uint8_t seqX, uint8_t seqY, const DpiConfig& dpi, const SensorInfo& sensor) {
    std::array<uint8_t, 27> px{};
    std::array<uint8_t, 27> py{};
    uint8_t active = static_cast<uint8_t>(std::clamp(dpi.activeStage, 0, 6));
    uint8_t mask = dpi.enableMask & 0x7F;
    if (mask == 0) mask = 0x01;
    px[0] = active;
    px[1] = mask;
    py[0] = active;
    py[1] = mask;
    for (int i = 0; i < 7; ++i) {
        uint16_t cx = dpiToSensorCode(dpi.dpiX[i], sensor);
        uint16_t cy = dpiToSensorCode(dpi.xySync ? dpi.dpiX[i] : dpi.dpiY[i], sensor);
        px[2 + i * 2] = static_cast<uint8_t>(cx & 0xFF);
        px[3 + i * 2] = static_cast<uint8_t>((cx >> 8) & 0xFF);
        py[2 + i * 2] = static_cast<uint8_t>(cy & 0xFF);
        py[3 + i * 2] = static_cast<uint8_t>((cy >> 8) & 0xFF);
    }
    return {
        makeCommandFrame(0x02, seqX, 0x02, px.data(), px.size()),
        makeCommandFrame(0x02, seqY, 0x12, py.data(), py.size())
    };
}

Frame32 buildDpiColorsPacket(uint8_t seq, const std::array<uint32_t, 8>& colors) {
    std::array<uint8_t, 24> payload{};
    for (int i = 0; i < 8; ++i) {
        uint32_t c = colors[i];
        payload[i * 3 + 0] = static_cast<uint8_t>((c >> 16) & 0xFF); // R
        payload[i * 3 + 1] = static_cast<uint8_t>((c >> 8) & 0xFF);  // G
        payload[i * 3 + 2] = static_cast<uint8_t>(c & 0xFF);         // B
    }
    return makeCommandFrame(0x03, seq, 0x01, payload.data(), payload.size());
}

Frame32 buildPollingPacket(uint8_t seq, int hz) {
    uint8_t code = pollingRateToCode(hz);
    return makeCommandFrame(0x04, seq, 0x01, &code, 1);
}

Frame32 buildLodPacket(uint8_t seq, int lod) {
    uint8_t code = lodToCode(lod);
    return makeCommandFrame(0x05, seq, 0x01, &code, 1);
}

Frame32 buildLightingPacket(uint8_t seq, const LightingConfig& lighting) {
    std::array<uint8_t, 25> payload{};
    uint8_t m = lighting.effectiveMode();
    uint8_t brightIdx = lighting.brightness[m <= 9 ? m : 0];
    uint8_t speedIdx = lighting.speed[m <= 9 ? m : 0];
    brightIdx = std::min<uint8_t>(brightIdx, 3);
    speedIdx = std::min<uint8_t>(speedIdx, 2);
    payload[0] = 0x00;
    payload[1] = m;
    payload[2] = static_cast<uint8_t>(((brightIdx + 1) << 4) | ((speedIdx + 1) & 0x0F));
    payload[3] = lighting.direction[1] ? 1 : 0;
    return makeCommandFrame(0x06, seq, 0x01, payload.data(), payload.size());
}

Frame32 buildPowerPacket(uint8_t seq, const PerformanceConfig& perf) {
    std::array<uint8_t, 3> payload = {
        static_cast<uint8_t>(std::clamp(perf.powerDownMinutes, 1, 60)),
        static_cast<uint8_t>(perf.motionWakeup ? 1 : 0),
        static_cast<uint8_t>(perf.moveLightingOff ? 1 : 0),
    };
    return makeCommandFrame(0x07, seq, 0x01, payload.data(), payload.size());
}

Frame32 buildSensorAdvancedPacket(uint8_t seq, const PerformanceConfig& perf) {
    std::array<uint8_t, 3> payload = {
        static_cast<uint8_t>(perf.angleSnap ? 1 : 0),
        static_cast<uint8_t>(perf.motionSync ? 1 : 0),
        static_cast<uint8_t>(perf.rippleControl ? 1 : 0),
    };
    return makeCommandFrame(0x08, seq, 0x01, payload.data(), payload.size());
}

Frame32 buildDebouncePacket(uint8_t seq, int debounceMs) {
    uint8_t v = static_cast<uint8_t>(std::clamp(debounceMs, 0, 30));
    return makeCommandFrame(0x09, seq, 0x01, &v, 1);
}

Frame32 buildFactoryResetPacket(uint8_t seq) {
    uint8_t v = 0xFF;
    return makeCommandFrame(0x0F, seq, 0x01, &v, 1);
}

Frame32 buildMacroClearPacket(uint8_t seq) {
    uint8_t v = 0xFF;
    return makeCommandFrame(0x11, seq, 0x01, &v, 1);
}

std::vector<uint8_t> encodeMacroWireBytes(const std::vector<MacroAction>& actions) {
    std::vector<uint8_t> out;
    size_t n = std::min(actions.size(), static_cast<size_t>(kPsfMacroActions));
    for (size_t i = 0; i < n; ++i) {
        const auto& a = actions[i];
        if (a.isDelay()) continue;
        if (out.size() / 3 >= static_cast<size_t>(kMaxMacroActions)) break;

        uint8_t hid = vkToHidUsage(a.typeOrVk);
        if (hid == 0) continue;

        int delay = 0;
        if (i + 1 < n && actions[i + 1].isDelay()) {
            delay = std::min(actions[i + 1].delayMs(), 0xFFF);
        }

        uint8_t w0 = static_cast<uint8_t>((a.isKeyUp() ? 0x80 : 0x00) | ((delay >> 8) & 0x0F));
        uint8_t w1 = static_cast<uint8_t>(delay & 0xFF);
        uint8_t w2 = 0;

        if (hid < 0x91) {
            w0 |= 0x30;
            w2 = hid;
        } else if (hid < 0xE8) {
            w0 |= 0x20;
            w2 = static_cast<uint8_t>(1u << (hid & 7));
        } else if (hid >= 0xF0 && hid <= 0xF4) {
            w0 |= 0x10;
            w2 = static_cast<uint8_t>(1u << (hid & 7));
        } else if (hid == 0xF5) {
            w0 |= 0x40;
            w2 = a.paramLo;
        } else if (hid == 0xF6) {
            w0 |= 0x50;
            w2 = a.paramLo;
        } else if (hid == 0xF7) {
            w0 |= 0x60;
            w2 = a.paramLo;
        } else {
            continue;
        }
        out.push_back(w0);
        out.push_back(w1);
        out.push_back(w2);
    }
    return out;
}

std::vector<Frame32> buildMacroPackets(uint8_t& seq, int slot1Based, const std::vector<MacroAction>& actions) {
    std::vector<uint8_t> wire = encodeMacroWireBytes(actions);
    size_t totalBytes = wire.size();
    size_t totalChunks = std::max<size_t>(1, (totalBytes + 24) / 25);
    totalChunks = std::min<size_t>(totalChunks, 15);

    std::vector<Frame32> frames;
    frames.reserve(totalChunks);
    for (size_t idx = 0; idx < totalChunks; ++idx) {
        size_t off = idx * 25;
        size_t chunkLen = (off < totalBytes) ? std::min<size_t>(25, totalBytes - off) : 0;
        std::array<uint8_t, 27> payload{};
        payload[0] = static_cast<uint8_t>(chunkLen + 1);
        payload[1] = static_cast<uint8_t>(slot1Based & 0x0F);
        if (chunkLen > 0) {
            std::memcpy(payload.data() + 2, wire.data() + off, chunkLen);
        }
        uint8_t part = static_cast<uint8_t>(((idx & 0x0F) << 4) | (totalChunks & 0x0F));
        frames.push_back(makeCommandFrame(0x10, seq++, part, payload.data(), payload.size()));
    }
    return frames;
}

bool parseReport05(const uint8_t* data, size_t len, DeviceStatus& out) {
    if (!data || len < 10 || data[0] != 0x05) return false;
    if (data[1] != '1' || data[2] != '0' || data[3] != '1' || data[4] != '0') return false;
    out.report05Valid = true;
    out.online = (out.productId == 0x026E || out.productId == 0x026D) || (data[5] != 0);
    if (!out.online) {
        out.hasReport04 = false;
        out.hasBattery = false;
    }
    out.fwHi = data[8];
    out.fwLo = data[9];
    return true;
}

bool parseReport04(const uint8_t* data, size_t len, DeviceStatus& out) {
    if (!data || len < 10 || data[0] != 0x04) return false;
    out.online = (out.productId == 0x026E || out.productId == 0x026D) || (data[1] != 0);
    if (!out.online) {
        out.hasReport04 = false;
        out.hasBattery = false;
        return true;
    }
    out.hasReport04 = true;
    out.hasBattery = true;
    out.activeDpiStage = std::clamp<int>(data[2], 0, 6);
    out.pollingRateHz = codeToPollingRate(data[3]);
    out.batteryPercent = std::clamp<int>(data[4], 0, 100);
    out.chargingState = data[5];
    if (out.chargingState == 2) out.batteryPercent = 100;
    out.lightingMode = data[6];
    out.runAppTrigger = data[7];
    if (out.productId == 0x026D) {
        out.btMaxPollingHz = (data[8] == '1') ? 250 : 125;
    } else if (data[8] == 1 || data[8] == 2 || data[8] == 4 || data[8] == 8) {
        out.maxPollingTier = data[8];
    }
    if (data[9] != 0) {
        out.sensorId = sensorInfoFromByte(data[9]).id;
    }
    return true;
}

uint8_t vkToHidUsage(uint8_t vk) {
    return kVkToHidTable[vk];
}

uint8_t hidUsageToVk(uint8_t hid) {
    if (hid == 0) return 0;
    for (int vk = 0; vk < 256; ++vk) {
        if (kVkToHidTable[vk] == hid) {
            // Prefer canonical keys (e.g., 0x1B over 0x3B for Escape)
            return static_cast<uint8_t>(vk);
        }
    }
    return 0;
}

uint8_t qtKeyToVk(int qtKey, quint32 nativeScanCode, quint32 nativeVirtualKey) {
    if (qtKey >= Qt::Key_A && qtKey <= Qt::Key_Z) {
        return static_cast<uint8_t>(0x41 + (qtKey - Qt::Key_A));
    }
    if (qtKey >= Qt::Key_0 && qtKey <= Qt::Key_9) {
        return static_cast<uint8_t>(0x30 + (qtKey - Qt::Key_0));
    }
    if (qtKey >= Qt::Key_F1 && qtKey <= Qt::Key_F12) {
        return static_cast<uint8_t>(0x70 + (qtKey - Qt::Key_F1));
    }
    switch (qtKey) {
        case Qt::Key_Backspace: return 0x08;
        case Qt::Key_Tab:       return 0x09;
        case Qt::Key_Return:    return 0x0D;
        case Qt::Key_Enter:     return 0x0E;
        case Qt::Key_Pause:     return 0x13;
        case Qt::Key_CapsLock:  return 0x14;
        case Qt::Key_Escape:    return 0x1B;
        case Qt::Key_Space:     return 0x20;
        case Qt::Key_PageUp:    return 0x21;
        case Qt::Key_PageDown:  return 0x22;
        case Qt::Key_End:       return 0x23;
        case Qt::Key_Home:      return 0x24;
        case Qt::Key_Left:      return 0x25;
        case Qt::Key_Up:        return 0x26;
        case Qt::Key_Right:     return 0x27;
        case Qt::Key_Down:      return 0x28;
        case Qt::Key_Print:     return 0x2C;
        case Qt::Key_Insert:    return 0x2D;
        case Qt::Key_Delete:    return 0x2E;
        case Qt::Key_Super_L:   return 0x5B;
        case Qt::Key_Super_R:   return 0x5C;
        case Qt::Key_Menu:      return 0x5D;
        case Qt::Key_NumLock:   return 0x90;
        case Qt::Key_ScrollLock:return 0x91;
#ifdef Q_OS_WIN
        case Qt::Key_Shift: {
            const bool right = (nativeScanCode == 0x36 || nativeScanCode == 0x136) ||
                               (GetKeyState(VK_RSHIFT) & 0x8000);
            return right ? 0xA1 : 0xA0;
        }
        case Qt::Key_Control: {
            const bool right = (nativeScanCode == 0x11D) ||
                               (GetKeyState(VK_RCONTROL) & 0x8000);
            return right ? 0xA3 : 0xA2;
        }
        case Qt::Key_Alt: {
            const bool right = (nativeScanCode == 0x138) ||
                               (GetKeyState(VK_RMENU) & 0x8000);
            return right ? 0xA5 : 0xA4;
        }
#else
        case Qt::Key_Shift:     return (nativeScanCode == 54 || nativeScanCode == 62) ? 0xA1 : 0xA0;
        case Qt::Key_Control:   return (nativeScanCode == 97 || nativeScanCode == 105) ? 0xA3 : 0xA2;
        case Qt::Key_Alt:       return 0xA4;
#endif
        case Qt::Key_Semicolon: return 0xBA;
        case Qt::Key_Equal:     return 0xBB;
        case Qt::Key_Comma:     return 0xBC;
        case Qt::Key_Minus:     return 0xBD;
        case Qt::Key_Period:    return 0xBE;
        case Qt::Key_Slash:     return 0xBF;
        case Qt::Key_QuoteLeft: return 0xC0;
        case Qt::Key_BracketLeft:  return 0xDB;
        case Qt::Key_Backslash:    return 0xDC;
        case Qt::Key_BracketRight: return 0xDD;
        case Qt::Key_Apostrophe:   return 0xDE;
        case Qt::Key_Asterisk:  return 0x6A;
        case Qt::Key_Plus:      return 0x6B;
        default: break;
    }

#ifdef Q_OS_WIN
    // Windows already delivers the VK code the protocol expects. Use it for
    // layout-specific/non-Latin keys that the Qt key switch cannot identify.
    if (nativeVirtualKey > 0 && nativeVirtualKey <= 0xFF &&
        nativeVirtualKey != VK_PROCESSKEY) {
        return static_cast<uint8_t>(nativeVirtualKey);
    }
#else
    // Fallback via Linux XKB scancode (evdev + 8) for non-Latin/Turkish Q layouts
    if (nativeScanCode >= 9) {
        quint32 ev = nativeScanCode - 8;
        switch (ev) {
            case 1:   return 0x1B; // Esc
            case 2:   return '1';
            case 3:   return '2';
            case 4:   return '3';
            case 5:   return '4';
            case 6:   return '5';
            case 7:   return '6';
            case 8:   return '7';
            case 9:   return '8';
            case 10:  return '9';
            case 11:  return '0';
            case 12:  return 0xBD; // -
            case 13:  return 0xBB; // =
            case 14:  return 0x08; // Backspace
            case 15:  return 0x09; // Tab
            case 16:  return 'Q';
            case 17:  return 'W';
            case 18:  return 'E';
            case 19:  return 'R';
            case 20:  return 'T';
            case 21:  return 'Y';
            case 22:  return 'U';
            case 23:  return 'I';
            case 24:  return 'O';
            case 25:  return 'P';
            case 26:  return 0xDB; // [ (TR: ğ)
            case 27:  return 0xDD; // ] (TR: ü)
            case 28:  return 0x0D; // Enter
            case 29:  return 0xA2; // LCtrl
            case 30:  return 'A';
            case 31:  return 'S';
            case 32:  return 'D';
            case 33:  return 'F';
            case 34:  return 'G';
            case 35:  return 'H';
            case 36:  return 'J';
            case 37:  return 'K';
            case 38:  return 'L';
            case 39:  return 0xBA; // ; (TR: ş)
            case 40:  return 0xDE; // ' (TR: i)
            case 41:  return 0xC0; // ` (TR: ")
            case 42:  return 0xA0; // LShift
            case 43:  return 0xDC; // \ (TR: ,)
            case 44:  return 'Z';
            case 45:  return 'X';
            case 46:  return 'C';
            case 47:  return 'V';
            case 48:  return 'B';
            case 49:  return 'N';
            case 50:  return 'M';
            case 51:  return 0xBC; // , (TR: ö)
            case 52:  return 0xBE; // . (TR: ç)
            case 53:  return 0xBF; // / (TR: .)
            case 54:  return 0xA1; // RShift
            case 55:  return 0x6A; // KP *
            case 56:  return 0xA4; // LAlt
            case 57:  return 0x20; // Space
            case 58:  return 0x14; // CapsLock
            case 59:  return 0x70; // F1
            case 60:  return 0x71; // F2
            case 61:  return 0x72; // F3
            case 62:  return 0x73; // F4
            case 63:  return 0x74; // F5
            case 64:  return 0x75; // F6
            case 65:  return 0x76; // F7
            case 66:  return 0x77; // F8
            case 67:  return 0x78; // F9
            case 68:  return 0x79; // F10
            case 69:  return 0x90; // NumLock
            case 70:  return 0x91; // ScrollLock
            case 87:  return 0x7A; // F11
            case 88:  return 0x7B; // F12
            case 96:  return 0x0E; // KP Enter
            case 97:  return 0xA3; // RCtrl
            case 98:  return 0x6F; // KP /
            case 99:  return 0x2C; // PrintScreen
            case 100: return 0xA5; // RAlt
            case 102: return 0x24; // Home
            case 103: return 0x26; // Up
            case 104: return 0x21; // PageUp
            case 105: return 0x25; // Left
            case 106: return 0x27; // Right
            case 107: return 0x23; // End
            case 108: return 0x28; // Down
            case 109: return 0x22; // PageDown
            case 110: return 0x2D; // Insert
            case 111: return 0x2E; // Delete
            case 119: return 0x13; // Pause
            case 125: return 0x5B; // LSuper
            case 126: return 0x5C; // RSuper
            case 127: return 0x5D; // Menu
            default:  break;
        }
    }
#endif
    return 0;
}

QString hidUsageToName(uint8_t hid) {
    if (hid >= 0x04 && hid <= 0x1D) {
        return QString(QChar('A' + (hid - 0x04)));
    }
    if (hid >= 0x1E && hid <= 0x26) {
        return QString::number(hid - 0x1D);
    }
    if (hid == 0x27) return "0";
    if (hid >= 0x3A && hid <= 0x45) {
        return QString("F%1").arg(hid - 0x39);
    }
    if (hid >= 0x59 && hid <= 0x61) {
        return QString("Num%1").arg(hid - 0x58);
    }
    switch (hid) {
        case 0x28: return "Enter";
        case 0x29: return "Esc";
        case 0x2A: return "Backspace";
        case 0x2B: return "Tab";
        case 0x2C: return "Space";
        case 0x2D: return "-";
        case 0x2E: return "=";
        case 0x2F: return "[";
        case 0x30: return "]";
        case 0x31: return "\\";
        case 0x33: return ";";
        case 0x34: return "'";
        case 0x35: return "`";
        case 0x36: return ",";
        case 0x37: return ".";
        case 0x38: return "/";
        case 0x39: return "CapsLock";
        case 0x46: return "PrintScreen";
        case 0x47: return "ScrollLock";
        case 0x48: return "Pause";
        case 0x49: return "Insert";
        case 0x4A: return "Home";
        case 0x4B: return "PageUp";
        case 0x4C: return "Delete";
        case 0x4D: return "End";
        case 0x4E: return "PageDown";
        case 0x4F: return "Right";
        case 0x50: return "Left";
        case 0x51: return "Down";
        case 0x52: return "Up";
        case 0x53: return "NumLock";
        case 0x54: return "Num/";
        case 0x55: return "Num*";
        case 0x56: return "Num-";
        case 0x57: return "Num+";
        case 0x58: return "NumEnter";
        case 0x62: return "Num0";
        case 0x63: return "Num.";
        case 0x65: return "Menu";
        case 0xE0: return "LCtrl";
        case 0xE1: return "LShift";
        case 0xE2: return "LAlt";
        case 0xE3: return "LWin";
        case 0xE4: return "RCtrl";
        case 0xE5: return "RShift";
        case 0xE6: return "RAlt";
        case 0xE7: return "RWin";
        default:   return QString("HID 0x%1").arg(hid, 2, 16, QChar('0')).toUpper();
    }
}

const std::vector<KeyPreset>& allKeyPresets() {
    static const std::vector<KeyPreset> presets = {
        // Mouse
        {"left", "mouse", "Sol Tık", "Left Click", {0x10, 0x01, 0x00}},
        {"right", "mouse", "Sağ Tık", "Right Click", {0x10, 0x02, 0x00}},
        {"middle", "mouse", "Orta Tık", "Middle Click", {0x10, 0x04, 0x00}},
        {"forward", "mouse", "İleri", "Forward", {0x10, 0x10, 0x00}},
        {"backward", "mouse", "Geri", "Backward", {0x10, 0x08, 0x00}},
        {"wheel_up", "mouse", "Tekerlek Yukarı", "Wheel Up", {0x10, 0x20, 0x00}},
        {"wheel_down", "mouse", "Tekerlek Aşağı", "Wheel Down", {0x10, 0x40, 0x00}},
        {"triple", "mouse", "Üçlü Tık", "Triple Click", {0x30, 0x32, 0x03}},
        {"tilt_left", "mouse", "Yatay Kaydırma Sol", "Tilt Left", {0x60, 0x06, 0x00}},
        {"tilt_right", "mouse", "Yatay Kaydırma Sağ", "Tilt Right", {0x60, 0x07, 0x00}},
        {"disable", "mouse", "Devre Dışı", "Disable", {0x00, 0x00, 0x00}},
        // DPI & Special
        {"dpi_loop", "dpi", "DPI Döngüsü", "DPI Loop", {0x40, 0x01, 0x00}},
        {"dpi_plus", "dpi", "DPI Artır (+)", "DPI+", {0x40, 0x02, 0x00}},
        {"dpi_minus", "dpi", "DPI Azalt (-)", "DPI-", {0x40, 0x03, 0x00}},
        {"switch_polling", "special", "Raporlama Hızını Değiştir", "Switch Polling Rate", {0x50, 0x00, 0x00}},
        // Multimedia
        {"media_sel", "multimedia", "Medya Oynatıcı", "Media Select", {0x80, 0x83, 0x01}},
        {"prev_track", "multimedia", "Önceki Parça", "Previous Track", {0x80, 0xB6, 0x00}},
        {"next_track", "multimedia", "Sonraki Parça", "Next Track", {0x80, 0xB5, 0x00}},
        {"stop", "multimedia", "Durdur", "Stop", {0x80, 0xB7, 0x00}},
        {"play_pause", "multimedia", "Oynat / Duraklat", "Play / Pause", {0x80, 0xCD, 0x00}},
        {"mute", "multimedia", "Sesi Kapat", "Mute", {0x80, 0xE2, 0x00}},
        {"vol_up", "multimedia", "Ses Artır", "Volume+", {0x80, 0xE9, 0x00}},
        {"vol_down", "multimedia", "Ses Azalt", "Volume-", {0x80, 0xEA, 0x00}},
        {"mail", "multimedia", "E-posta", "Mail", {0x80, 0x8A, 0x01}},
        {"calc", "multimedia", "Hesap Makinesi", "Calculator", {0x80, 0x92, 0x01}},
        // Office
        {"copy", "office", "Kopyala (Ctrl+C)", "Copy (Ctrl+C)", {0x70, 0x01, 0x06}},
        {"paste", "office", "Yapıştır (Ctrl+V)", "Paste (Ctrl+V)", {0x70, 0x01, 0x19}},
        {"cut", "office", "Kes (Ctrl+X)", "Cut (Ctrl+X)", {0x70, 0x01, 0x1B}},
        {"select_all", "office", "Tümünü Seç (Ctrl+A)", "Select All (Ctrl+A)", {0x70, 0x01, 0x04}},
        {"new", "office", "Yeni (Ctrl+N)", "New (Ctrl+N)", {0x70, 0x01, 0x11}},
        {"save", "office", "Kaydet (Ctrl+S)", "Save (Ctrl+S)", {0x70, 0x01, 0x16}},
        {"print", "office", "Yazdır (Ctrl+P)", "Print (Ctrl+P)", {0x70, 0x01, 0x13}},
        {"open", "office", "Aç (Win+E)", "Open (Win+E)", {0x70, 0x08, 0x08}},
        {"undo", "office", "Geri Al (Ctrl+Z)", "Undo (Ctrl+Z)", {0x70, 0x01, 0x1D}},
        // Window management
        {"my_computer", "window", "Bilgisayarım", "My Computer", {0x80, 0x94, 0x01}},
        {"close_win", "window", "Pencereyi Kapat (Alt+F4)", "Close Window (Alt+F4)", {0x70, 0x04, 0x3D}},
        {"show_desktop", "window", "Masaüstünü Göster", "Display Desktop", {0x60, 0x08, 0x00}},
        {"run", "window", "Çalıştır (Win+R)", "Run (Win+R)", {0x70, 0x08, 0x15}},
        {"minimize", "window", "Küçült (Win+Down)", "Minimize (Win+Down)", {0x70, 0x08, 0x51}},
        {"maximize", "window", "Büyüt (Win+Up)", "Maximize (Win+Up)", {0x70, 0x08, 0x52}},
    };
    return presets;
}

QString describeKeyCode(const KeyCode& code, bool turkish, const QString& macroName, const QString& appUrl) {
    if (code[0] == 0x60 && code[1] == 0x05) {
        QString base = turkish ? "Uygulama Çalıştır" : "Run APP";
        return appUrl.isEmpty() ? base : QString("%1: %2").arg(base, appUrl);
    }
    if (code[0] == 0x60 && code[1] == 0x04) {
        return turkish ? "Işık Efekti Değiştir" : "Switch Lighting Effect";
    }
    for (const auto& p : allKeyPresets()) {
        if (p.code == code) {
            return turkish ? p.labelTr : p.labelEn;
        }
    }
    if (code[0] == 0x30) {
        return turkish
            ? QString("Ateş Tuşu (%1 ms, %2×)").arg(code[1]).arg(code[2] == 0 ? "Basılı" : QString::number(code[2]))
            : QString("Fire Key (%1 ms, %2×)").arg(code[1]).arg(code[2] == 0 ? "Hold" : QString::number(code[2]));
    }
    if (code[0] == 0x50) {
        return turkish
            ? QString("DPI Kilidi (Kademe %1)").arg(code[1] + 1)
            : QString("DPI Lock (Stage %1)").arg(code[1] + 1);
    }
    if (code[0] == 0x70) {
        QStringList parts;
        uint8_t mod = code[1];
        if (mod & 0x11) parts << "Ctrl";
        if (mod & 0x22) parts << "Shift";
        if (mod & 0x44) parts << "Alt";
        if (mod & 0x88) parts << "Win";
        if (code[2] != 0) parts << hidUsageToName(code[2]);
        return parts.isEmpty() ? (turkish ? "Tuş Kombinasyonu" : "Key Combo") : parts.join("+");
    }
    if (code[0] == 0x90) {
        const int idx = code[1] & 0x0F;
        const QString m = macroName.isEmpty()
            ? (turkish ? QString("Makro #%1").arg(idx) : QString("Macro #%1").arg(idx))
            : macroName;
        return turkish ? QString("Makro: %1").arg(m) : QString("Macro: %1").arg(m);
    }
    return QString("%1 %2 %3")
        .arg(code[0], 2, 16, QChar('0'))
        .arg(code[1], 2, 16, QChar('0'))
        .arg(code[2], 2, 16, QChar('0'))
        .toUpper();
}

QString describeMacroAction(const MacroAction& act, bool turkish) {
    if (act.isDelay()) {
        return turkish
            ? QString("Bekleme: %1 ms").arg(act.delayMs())
            : QString("Delay: %1 ms").arg(act.delayMs());
    }
    if (act.typeOrVk >= 0xE0 && act.typeOrVk <= 0xE4) {
        static const char* trNames[] = {"Sol Tık", "Sağ Tık", "Orta Tık", "Geri", "İleri"};
        static const char* enNames[] = {"Left Click", "Right Click", "Middle Click", "Back", "Forward"};
        int idx = act.typeOrVk - 0xE0;
        QString dir = act.isKeyUp() ? (turkish ? "Bırak" : "Up") : (turkish ? "Bas" : "Down");
        return QString("%1 (%2)").arg(turkish ? trNames[idx] : enNames[idx], dir);
    }
    if (act.typeOrVk == 0xE5) {
        return turkish ? QString("İmleç X: %1").arg(act.signedDelta()) : QString("Cursor X: %1").arg(act.signedDelta());
    }
    if (act.typeOrVk == 0xE6) {
        return turkish ? QString("İmleç Y: %1").arg(act.signedDelta()) : QString("Cursor Y: %1").arg(act.signedDelta());
    }
    if (act.typeOrVk == 0xE7) {
        return turkish ? QString("Tekerlek: %1").arg(act.signedDelta()) : QString("Scroll: %1").arg(act.signedDelta());
    }
    uint8_t hid = vkToHidUsage(act.typeOrVk);
    QString kname = hid ? hidUsageToName(hid) : QString("VK 0x%1").arg(act.typeOrVk, 2, 16, QChar('0')).toUpper();
    QString dir = act.isKeyUp() ? (turkish ? "Bırak" : "Up") : (turkish ? "Bas" : "Down");
    return QString("%1 (%2)").arg(kname, dir);
}

} // namespace throne
