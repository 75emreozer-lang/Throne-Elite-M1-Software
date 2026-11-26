#pragma once

#include "core/Protocol.h"

#include <QCheckBox>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QSlider>
#include <QSpinBox>
#include <QWidget>
#include <array>

namespace throne {

class DpiPage : public QWidget {
    Q_OBJECT
public:
    explicit DpiPage(QWidget* parent = nullptr);

    void loadProfile(const Profile& profile, const SensorInfo& sensor, bool turkish);
    void setLiveActiveStage(int stage);
    void setLanguage(bool turkish);

signals:
    void profileModified(const throne::Profile& updated);

private:
    void rebuildUi();
    void ensureOneStageEnabled(int changedStage);

    bool tr_ = true;
    bool updating_ = false;
    Profile profile_;
    SensorInfo sensor_;
    int liveStage_ = -1;

    QLabel* titleLbl_ = nullptr;
    QLabel* sensorLbl_ = nullptr;
    QCheckBox* xySeparateCheck_ = nullptr;

    struct StageRow {
        QFrame* frame = nullptr;
        QRadioButton* activeRadio = nullptr;
        QCheckBox* enableCheck = nullptr;
        QLabel* stageLbl = nullptr;
        QSlider* sliderX = nullptr;
        QSpinBox* spinX = nullptr;
        QLabel* yLbl = nullptr;
        QSpinBox* spinY = nullptr;
    };
    std::array<StageRow, kDpiStageCount> rows_{};
};

} // namespace throne
