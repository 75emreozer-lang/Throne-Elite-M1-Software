#pragma once

#include <QString>
#include <array>
#include <cstdint>
#include <vector>

namespace throne {

inline constexpr uint16_t kVendorId = 0x04F3;
// Priority: Wired USB (0x026E) > Secondary/BT receiver (0x026D) > 2.4G receiver (0x026F)
inline constexpr std::array<uint16_t, 3> kProductIds = {0x026E, 0x026D, 0x026F};
inline constexpr uint16_t kControlUsagePage = 0x000A;
inline constexpr int kControlInterfaceFallback = 1;
inline constexpr size_t kFeatureReportSize = 32;
inline constexpr int kMaxMacroActions = 125;
inline constexpr int kPsfMacroActions = 250;
inline constexpr int kProfileCount = 5;
inline constexpr int kButtonCount = 9;
inline constexpr int kDpiStageCount = 7;

using Frame32 = std::array<uint8_t, kFeatureReportSize>;
using KeyCode = std::array<uint8_t, 3>;

struct SensorInfo {
    uint16_t id = 0x3220;
    QString name = "PAW3220";
    int minDpi = 100;
    int maxDpi = 8000;
    int stepDpi = 100;
    int stepCount = 80;
    int indexOffset = 0; // Some sensors (e.g., 3327) add +1 to table index
};

struct DeviceStatus {
    bool connected = false;
    uint16_t productId = 0;
    QString connectionType = "Disconnected";
    bool online = false;
    int activeDpiStage = 0;
    int pollingRateHz = 1000;
    int batteryPercent = 0;
    int chargingState = 0; // 0=discharging, 1=charging, 2=full
    int lightingMode = 0;
    int runAppTrigger = 0; // 0=none, 1..9=button idx+1
    int maxPollingTier = 1; // 1=1000, 2=2000, 4=4000, 8=8000
    int btMaxPollingHz = 250; // 125 or 250 when Report 0x04 byte 8 == '1'
    uint16_t sensorId = 0x3220;
    uint8_t fwHi = 0;
    uint8_t fwLo = 0;
    bool report05Valid = false;
    bool hasReport04 = false;
    bool hasBattery = false;
};

struct MacroAction {
    // Matches .psf 4-byte action: [typeOrVk, flags, paramHi, paramLo]
    // Delay: typeOrVk == 0x03, delayMs = (b1 << 16) | (b2 << 8) | b3
    // Key/Mouse: typeOrVk == VK (or 0xE0..0xE7 for mouse), isUp = (b1 & 0x80) != 0, delta = int8_t(b3) for X/Y/Wheel
    uint8_t typeOrVk = 0;
    uint8_t flags = 0;
    uint8_t paramHi = 0;
    uint8_t paramLo = 0;

    bool isDelay() const { return typeOrVk == 0x03; }
    bool isKeyUp() const { return (flags & 0x80) != 0; }
    int delayMs() const {
        return (static_cast<int>(flags) << 16) | (static_cast<int>(paramHi) << 8) | static_cast<int>(paramLo);
    }
    int8_t signedDelta() const { return static_cast<int8_t>(paramLo); }

    static MacroAction makeDelay(int ms);
    static MacroAction makeKey(uint8_t vk, bool up);
    static MacroAction makeMouseButton(uint8_t vkMouse, bool up); // 0xE0..0xE4
    static MacroAction makeCursorMove(uint8_t axisVk, int8_t delta); // 0xE5=X, 0xE6=Y, 0xE7=Wheel
};

struct MacroDef {
    int id = 1; // 1-based unique ID
    QString name = "Macro 1";
    uint8_t loopType = 1;  // 1=while held, 4=toggle, 2=repeat loopCount times
    uint8_t loopCount = 1; // 1..255
    std::vector<MacroAction> actions;
};

struct DpiConfig {
    int activeStage = 2;      // 0..6 (default 1600 DPI stage)
    uint8_t enableMask = 0x7F; // bits 0..6
    bool xySync = true;
    std::array<int, 8> dpiX = {400, 800, 1600, 2400, 3200, 6400, 8000, 8000};
    std::array<int, 8> dpiY = {400, 800, 1600, 2400, 3200, 6400, 8000, 8000};
    std::array<uint32_t, 8> colors = {
        0xFF0000, 0x00FF00, 0x0000FF, 0x00FFFF,
        0xFFFF00, 0xFF00FF, 0xFFFFFF, 0xFFFFFF
    };
};

struct LightingConfig {
    bool enabled = true;
    uint8_t mode = 1; // 0=Off, 1=Colorful Streaming, 2=Breathing, 3=Steady, 4=Neon, ... 9
    std::array<uint8_t, 10> speed = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1};       // 0..2
    std::array<uint8_t, 10> brightness = {3, 3, 3, 3, 3, 3, 3, 3, 3, 3};  // 0..3 (25/50/75/100%)
    std::array<uint8_t, 10> direction = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};   // 0..1

    uint8_t effectiveMode() const { return enabled ? mode : 0; }
};

struct PerformanceConfig {
    int pollingRateHz = 1000;
    int lod = 2;              // 1=Low(1mm), 2=High(2mm), 7=UltraLow(0.7mm)
    int debounceMs = 2;       // 0..30
    int powerDownMinutes = 1; // 1..60
    bool motionWakeup = true;
    bool moveLightingOff = false;
    bool angleSnap = false;
    bool motionSync = true;
    bool rippleControl = false;
};

struct Profile {
    QString name = "Profile 1";
    std::array<KeyCode, kButtonCount> keys = {{
        {0x10, 0x01, 0x00}, // 0: Left Button
        {0x10, 0x02, 0x00}, // 1: Right Button
        {0x10, 0x04, 0x00}, // 2: Middle Button
        {0x10, 0x10, 0x00}, // 3: Forward (upper thumb)
        {0x10, 0x08, 0x00}, // 4: Backward (lower thumb)
        {0x60, 0x08, 0x00}, // 5: Upper Center (Display Desktop)
        {0x40, 0x01, 0x00}, // 6: Lower Center (DPI Loop)
        {0x60, 0x06, 0x00}, // 7: Thumb Wheel Up (Tilt Left)
        {0x60, 0x07, 0x00}, // 8: Thumb Wheel Down (Tilt Right)
    }};
    std::array<QString, kButtonCount> keyNames;
    std::array<QString, kButtonCount> keyUrls;
    std::array<int, kButtonCount> keyMacroIds = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    // Per-button inline macro snapshots (for .psf round-trip compatibility)
    std::array<MacroDef, kButtonCount> keyMacros;

    DpiConfig dpi;
    LightingConfig lighting;
    PerformanceConfig perf;

    // Preserved .psf metadata for lossless round-trip
    std::array<QString, 3> gameFiles;
    int doubleClickSpeed = 6;
    int pointerSpeed = 5;
    int accelerationEnable = 1;
    int scrollWheelSpeed = 2;
    int scrollWheelPageEnable = 0;
    int tiltSpeed = 2;
    int sensitivityX = 4;
    int sensitivityY = 4;
    int rightLeftHandMode = 0;
    int lighting2OffOn = 0;
    uint32_t lighting2Mode = 0x010000;
    int lighting2Speed = 0;
    int lighting2Brightness = 0;
    uint32_t lighting2FixedColor = 0;

    void mergeButtonsFrom(const Profile& other) {
        keys = other.keys;
        keyNames = other.keyNames;
        keyUrls = other.keyUrls;
        keyMacroIds = other.keyMacroIds;
        keyMacros = other.keyMacros;
    }
    void mergeDpiFrom(const Profile& other) {
        dpi = other.dpi;
    }
    void mergePerformanceFrom(const Profile& other) {
        perf = other.perf;
    }

    static Profile makeDefault(int index = 0);
};

// Sensor & DPI conversions
SensorInfo sensorInfoFromByte(uint8_t sensorByte);
SensorInfo sensorInfoFromId(uint16_t sensorId);
uint16_t dpiToSensorCode(int dpi, const SensorInfo& sensor);
int sensorCodeToDpi(uint16_t code, const SensorInfo& sensor);

// Polling rate & LOD helpers
uint8_t pollingRateToCode(int hz);
int codeToPollingRate(uint8_t code);
uint8_t lodToCode(int lod);

// Frame helpers & pure builders
uint8_t computeChecksum(const Frame32& frame);
Frame32 makeCommandFrame(uint8_t cmd, uint8_t seq, uint8_t part, const uint8_t* payload, size_t payloadLen);

Frame32 buildKeysPacket(uint8_t seq, const std::array<KeyCode, kButtonCount>& keys);
std::pair<Frame32, Frame32> buildDpiPackets(uint8_t seqX, uint8_t seqY, const DpiConfig& dpi, const SensorInfo& sensor);
Frame32 buildDpiColorsPacket(uint8_t seq, const std::array<uint32_t, 8>& colors);
Frame32 buildPollingPacket(uint8_t seq, int hz);
Frame32 buildLodPacket(uint8_t seq, int lod);
Frame32 buildLightingPacket(uint8_t seq, const LightingConfig& lighting);
Frame32 buildPowerPacket(uint8_t seq, const PerformanceConfig& perf);
Frame32 buildSensorAdvancedPacket(uint8_t seq, const PerformanceConfig& perf);
Frame32 buildDebouncePacket(uint8_t seq, int debounceMs);
Frame32 buildFactoryResetPacket(uint8_t seq);
Frame32 buildMacroClearPacket(uint8_t seq);

std::vector<uint8_t> encodeMacroWireBytes(const std::vector<MacroAction>& actions);
std::vector<Frame32> buildMacroPackets(uint8_t& seq, int slot1Based, const std::vector<MacroAction>& actions);

// Report parsers
bool parseReport05(const uint8_t* data, size_t len, DeviceStatus& out);
bool parseReport04(const uint8_t* data, size_t len, DeviceStatus& out);

// Key code, VK <-> HID tables & descriptions
uint8_t vkToHidUsage(uint8_t vk);
uint8_t hidUsageToVk(uint8_t hid);
uint8_t qtKeyToVk(int qtKey, quint32 nativeScanCode = 0, quint32 nativeVirtualKey = 0);
QString hidUsageToName(uint8_t hid);
QString describeKeyCode(const KeyCode& code, bool turkish, const QString& macroName = {}, const QString& appUrl = {});
QString describeMacroAction(const MacroAction& act, bool turkish);

struct KeyPreset {
    QString id;
    QString category; // "mouse", "dpi", "multimedia", "office", "window", "special"
    QString labelTr;
    QString labelEn;
    KeyCode code;
};
const std::vector<KeyPreset>& allKeyPresets();

} // namespace throne
