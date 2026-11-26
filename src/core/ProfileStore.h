#pragma once

#include "Protocol.h"

#include <QString>
#include <array>
#include <vector>

namespace throne {

struct AppSettings {
    int activeProfile = 0;
    QString language = "tr"; // "tr" or "en"
    QString theme = "system"; // "system" or "throne-dark"
    bool minimizeToTray = false;
};

class ProfileStore {
public:
    explicit ProfileStore(const QString& configDir = {});

    QString configDir() const { return dir_; }

    void loadAll();
    void saveAll() const;
    void saveSettings() const;
    void saveProfile(int index) const;
    void saveMacros() const;

    AppSettings& settings() { return settings_; }
    const AppSettings& settings() const { return settings_; }

    Profile& profile(int index);
    const Profile& profile(int index) const;

    std::vector<MacroDef>& macros() { return macros_; }
    const std::vector<MacroDef>& macros() const { return macros_; }
    const MacroDef* findMacroById(int id) const;
    int nextMacroId() const;

    // Vendor .psf UTF-16LE BOM import/export
    static bool loadPsf(const QString& path, Profile& out, const SensorInfo& sensor = sensorInfoFromId(0x3220));
    static bool savePsf(const QString& path, const Profile& profile, const SensorInfo& sensor = sensorInfoFromId(0x3220));

    // Vendor .mlf (MacroLibraryFile) import/export
    static bool loadMlf(const QString& path, std::vector<MacroDef>& out);
    static bool saveMlf(const QString& path, const std::vector<MacroDef>& macros);

private:
    QString dir_;
    AppSettings settings_;
    std::array<Profile, kProfileCount> profiles_;
    std::vector<MacroDef> macros_;
};

} // namespace throne
