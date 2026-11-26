#include "DpiPage.h"
#include "I18n.h"

#include <QButtonGroup>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QStyle>
#include <QVBoxLayout>
#include <algorithm>

namespace throne {

DpiPage::DpiPage(QWidget* parent) : QWidget(parent) {
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    outer->addWidget(scroll);

    auto* container = new QWidget(scroll);
    scroll->setWidget(container);

    auto* root = new QVBoxLayout(container);
    root->setContentsMargins(14, 14, 14, 14);
    root->setSpacing(10);

    auto* headerCard = new QFrame(container);
    headerCard->setObjectName("Card");
    auto* headerLay = new QHBoxLayout(headerCard);
    headerLay->setContentsMargins(12, 8, 12, 8);
    headerLay->setSpacing(8);

    auto* titleCol = new QVBoxLayout();
    titleCol->setSpacing(2);
    titleLbl_ = new QLabel(headerCard);
    titleLbl_->setObjectName("SectionTitle");
    sensorLbl_ = new QLabel(headerCard);
    sensorLbl_->setObjectName("SubtleNote");
    titleCol->addWidget(titleLbl_);
    titleCol->addWidget(sensorLbl_);

    xySeparateCheck_ = new QCheckBox(headerCard);
    connect(xySeparateCheck_, &QCheckBox::toggled, this, [this](bool separate) {
        if (updating_) return;
        profile_.dpi.xySync = !separate;
        for (int i = 0; i < kDpiStageCount; ++i) {
            rows_[i].yLbl->setVisible(separate);
            rows_[i].spinY->setVisible(separate);
            if (!separate) {
                profile_.dpi.dpiY[i] = profile_.dpi.dpiX[i];
                rows_[i].spinY->setValue(profile_.dpi.dpiX[i]);
            }
        }
        emit profileModified(profile_);
    });

    headerLay->addLayout(titleCol);
    headerLay->addStretch();
    headerLay->addWidget(xySeparateCheck_);
    root->addWidget(headerCard);

    auto* radioGroup = new QButtonGroup(this);

    for (int i = 0; i < kDpiStageCount; ++i) {
        auto* card = new QFrame(container);
        card->setObjectName("Card");
        auto* lay = new QHBoxLayout(card);
        lay->setContentsMargins(10, 6, 10, 6);
        lay->setSpacing(8);

        auto* radio = new QRadioButton(card);
        radioGroup->addButton(radio, i);
        connect(radio, &QRadioButton::toggled, this, [this, i](bool checked) {
            if (updating_ || !checked) return;
            profile_.dpi.activeStage = i;
            emit profileModified(profile_);
        });

        auto* enable = new QCheckBox(card);
        connect(enable, &QCheckBox::toggled, this, [this, i](bool on) {
            if (updating_) return;
            if (on) {
                profile_.dpi.enableMask |= static_cast<uint8_t>(1u << i);
            } else {
                ensureOneStageEnabled(i);
            }
            rebuildUi();
            emit profileModified(profile_);
        });

        auto* stageLbl = new QLabel(card);
        stageLbl->setMinimumWidth(74);

        auto* sliderX = new QSlider(Qt::Horizontal, card);
        sliderX->setMinimumWidth(50);
        auto* spinX = new QSpinBox(card);
        spinX->setSuffix(" DPI");
        spinX->setMinimumWidth(106);
        spinX->setKeyboardTracking(false);

        auto* yLbl = new QLabel("Y:", card);
        auto* spinY = new QSpinBox(card);
        spinY->setSuffix(" DPI");
        spinY->setMinimumWidth(106);
        spinY->setKeyboardTracking(false);

        connect(sliderX, &QSlider::valueChanged, this, [this, i, spinX, spinY](int stepVal) {
            if (updating_) return;
            int dpi = sensor_.minDpi + stepVal * sensor_.stepDpi;
            updating_ = true;
            spinX->setValue(dpi);
            profile_.dpi.dpiX[i] = dpi;
            if (profile_.dpi.xySync) {
                profile_.dpi.dpiY[i] = dpi;
                spinY->setValue(dpi);
            }
            updating_ = false;
            emit profileModified(profile_);
        });

        connect(spinX, &QSpinBox::valueChanged, this, [this, i, sliderX, spinY](int val) {
            if (updating_) return;
            int snapped = sensor_.minDpi + ((val - sensor_.minDpi + sensor_.stepDpi / 2) / sensor_.stepDpi) * sensor_.stepDpi;
            snapped = std::clamp(snapped, sensor_.minDpi, sensor_.maxDpi);
            updating_ = true;
            sliderX->setValue((snapped - sensor_.minDpi) / sensor_.stepDpi);
            profile_.dpi.dpiX[i] = snapped;
            if (profile_.dpi.xySync) {
                profile_.dpi.dpiY[i] = snapped;
                spinY->setValue(snapped);
            }
            updating_ = false;
            emit profileModified(profile_);
        });

        connect(spinY, &QSpinBox::valueChanged, this, [this, i](int val) {
            if (updating_) return;
            int snapped = std::clamp(val, sensor_.minDpi, sensor_.maxDpi);
            profile_.dpi.dpiY[i] = snapped;
            emit profileModified(profile_);
        });

        lay->addWidget(enable);
        lay->addWidget(radio);
        lay->addWidget(stageLbl);
        lay->addWidget(sliderX, 1);
        lay->addWidget(spinX);
        lay->addWidget(yLbl);
        lay->addWidget(spinY);

        rows_[i] = {card, radio, enable, stageLbl, sliderX, spinX, yLbl, spinY};
        root->addWidget(card);
    }

    root->addStretch();
    sensor_ = sensorInfoFromId(0x3220);
    setLanguage(true);
}

void DpiPage::loadProfile(const Profile& profile, const SensorInfo& sensor, bool turkish) {
    profile_ = profile;
    sensor_ = sensor;
    tr_ = turkish;
    rebuildUi();
    setLanguage(turkish);
}

void DpiPage::setLiveActiveStage(int stage) {
    liveStage_ = stage;
    for (int i = 0; i < kDpiStageCount; ++i) {
        if (!rows_[i].frame) continue;
        rows_[i].frame->setProperty("activeLive", i == liveStage_);
        rows_[i].frame->style()->unpolish(rows_[i].frame);
        rows_[i].frame->style()->polish(rows_[i].frame);
    }
}

void DpiPage::setLanguage(bool turkish) {
    tr_ = turkish;
    titleLbl_->setText(trText(tr_, "DPI Kademeleri", "DPI Stages"));
    sensorLbl_->setText(QString("%1 – %2 DPI (%3 %4)")
        .arg(sensor_.minDpi)
        .arg(sensor_.maxDpi)
        .arg(sensor_.stepDpi)
        .arg(trText(tr_, "adım", "step")));
    xySeparateCheck_->setText(trText(tr_, "X / Y Bağımsız", "Independent X / Y"));
    for (int i = 0; i < kDpiStageCount; ++i) {
        rows_[i].stageLbl->setText(trText(tr_, "Kademe", "Stage") + QString(" %1").arg(i + 1));
        rows_[i].activeRadio->setToolTip(trText(tr_, "Aktif DPI kademesi", "Active DPI stage"));
        rows_[i].enableCheck->setToolTip(trText(tr_, "Kademeyi etkinleştir", "Enable stage"));
    }
}

void DpiPage::ensureOneStageEnabled(int changedStage) {
    uint8_t nextMask = profile_.dpi.enableMask & static_cast<uint8_t>(~(1u << changedStage));
    if ((nextMask & 0x7F) != 0) {
        profile_.dpi.enableMask = nextMask;
        if (profile_.dpi.activeStage == changedStage) {
            for (int k = 0; k < kDpiStageCount; ++k) {
                if (nextMask & (1u << k)) {
                    profile_.dpi.activeStage = k;
                    break;
                }
            }
        }
    }
}

void DpiPage::rebuildUi() {
    updating_ = true;
    xySeparateCheck_->setChecked(!profile_.dpi.xySync);
    int maxSteps = std::max(1, sensor_.stepCount - 1);

    for (int i = 0; i < kDpiStageCount; ++i) {
        bool en = (profile_.dpi.enableMask & (1u << i)) != 0;
        rows_[i].enableCheck->setChecked(en);
        rows_[i].activeRadio->setChecked(profile_.dpi.activeStage == i);
        rows_[i].activeRadio->setEnabled(en);

        rows_[i].sliderX->setRange(0, maxSteps);
        rows_[i].spinX->setRange(sensor_.minDpi, sensor_.maxDpi);
        rows_[i].spinX->setSingleStep(sensor_.stepDpi);
        rows_[i].spinY->setRange(sensor_.minDpi, sensor_.maxDpi);
        rows_[i].spinY->setSingleStep(sensor_.stepDpi);

        int dx = std::clamp(profile_.dpi.dpiX[i], sensor_.minDpi, sensor_.maxDpi);
        int dy = std::clamp(profile_.dpi.dpiY[i], sensor_.minDpi, sensor_.maxDpi);
        rows_[i].sliderX->setValue((dx - sensor_.minDpi) / sensor_.stepDpi);
        rows_[i].spinX->setValue(dx);
        rows_[i].spinY->setValue(dy);

        rows_[i].sliderX->setEnabled(en);
        rows_[i].spinX->setEnabled(en);
        rows_[i].spinY->setEnabled(en);
        rows_[i].yLbl->setVisible(!profile_.dpi.xySync);
        rows_[i].spinY->setVisible(!profile_.dpi.xySync);
    }
    setLiveActiveStage(liveStage_);
    updating_ = false;
}

} // namespace throne
