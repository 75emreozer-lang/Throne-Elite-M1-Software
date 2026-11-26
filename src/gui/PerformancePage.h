#pragma once

#include "core/Protocol.h"

#include <QBoxLayout>
#include <QButtonGroup>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QSlider>
#include <QSpinBox>
#include <QWidget>
#include <vector>

namespace throne {

class PerformancePage : public QWidget {
    Q_OBJECT
public:
    explicit PerformancePage(QWidget* parent = nullptr);

    void loadProfile(const Profile& profile, int maxPollingTier, bool turkish);
    void setLanguage(bool turkish);
    void setBluetoothMode(bool bluetooth, int btMaxPollingHz = 250);

signals:
    void profileModified(const throne::Profile& updated);

protected:
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;

private:
    void syncHardwareUi();
    void updateResponsiveLayout();

    bool tr_ = true;
    bool updating_ = false;
    bool bluetoothMode_ = false;
    int btMaxPollingHz_ = 250;
    Profile profile_;
    int maxPollingTier_ = 1;

    QBoxLayout* lodRow_ = nullptr;
    QBoxLayout* powerRow_ = nullptr;
    QBoxLayout* advCheckRow_ = nullptr;

    QLabel* hwTitle_ = nullptr;
    QLabel* pollingLbl_ = nullptr;
    QLabel* btPollingNote_ = nullptr;
    QLabel* lodLbl_ = nullptr;
    QLabel* debounceLbl_ = nullptr;
    QLabel* powerTitle_ = nullptr;
    QLabel* sleepLbl_ = nullptr;
    QLabel* sensorAdvLbl_ = nullptr;

    std::vector<QPushButton*> pollingBtns_;
    QRadioButton* lodUltraLow_ = nullptr;
    QRadioButton* lodLow_ = nullptr;
    QRadioButton* lodHigh_ = nullptr;
    QSlider* debounceSlider_ = nullptr;
    QSpinBox* debounceSpin_ = nullptr;
    QSpinBox* sleepSpin_ = nullptr;
    QCheckBox* motionWakeCheck_ = nullptr;
    QCheckBox* angleSnapCheck_ = nullptr;
    QCheckBox* motionSyncCheck_ = nullptr;
    QCheckBox* rippleCheck_ = nullptr;
};

} // namespace throne
