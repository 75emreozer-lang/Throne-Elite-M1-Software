#include "PerformancePage.h"
#include "I18n.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QShowEvent>
#include <QVBoxLayout>
#include <algorithm>

namespace throne {

PerformancePage::PerformancePage(QWidget* parent) : QWidget(parent) {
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

    // Card 1: Polling rate, LOD, Debounce
    auto* hwCard = new QFrame(container);
    hwCard->setObjectName("Card");
    auto* hwLay = new QVBoxLayout(hwCard);
    hwLay->setSpacing(12);

    hwTitle_ = new QLabel(hwCard);
    hwTitle_->setObjectName("SectionTitle");
    hwLay->addWidget(hwTitle_);

    // Polling rate buttons
    pollingLbl_ = new QLabel(hwCard);
    hwLay->addWidget(pollingLbl_);
    auto* pollRow = new QHBoxLayout();
    pollRow->setSpacing(6);
    auto* pollGrp = new QButtonGroup(this);
    static const int kRates[] = {125, 250, 500, 1000, 2000, 4000, 8000};
    for (int hz : kRates) {
        auto* btn = new QPushButton(QString("%1 Hz").arg(hz), hwCard);
        btn->setCheckable(true);
        btn->setObjectName("SegmentedBtn");
        btn->setProperty("hz", hz);
        pollGrp->addButton(btn, hz);
        connect(btn, &QPushButton::clicked, this, [this, hz]() {
            if (updating_ || (bluetoothMode_ && hz > btMaxPollingHz_)) return;
            profile_.perf.pollingRateHz = hz;
            emit profileModified(profile_);
        });
        pollingBtns_.push_back(btn);
        pollRow->addWidget(btn);
    }
    hwLay->addLayout(pollRow);

    btPollingNote_ = new QLabel(hwCard);
    btPollingNote_->setObjectName("SubtleNote");
    btPollingNote_->setWordWrap(true);
    btPollingNote_->setVisible(false);
    hwLay->addWidget(btPollingNote_);

    // LOD
    lodLbl_ = new QLabel(hwCard);
    hwLay->addWidget(lodLbl_);
    lodRow_ = new QBoxLayout(QBoxLayout::LeftToRight);
    lodRow_->setSpacing(10);
    auto* lodGrp = new QButtonGroup(this);
    lodUltraLow_ = new QRadioButton("0.7 mm", hwCard);
    lodLow_      = new QRadioButton("1 mm (Low)", hwCard);
    lodHigh_     = new QRadioButton("2 mm (High)", hwCard);
    lodGrp->addButton(lodUltraLow_, 7);
    lodGrp->addButton(lodLow_, 1);
    lodGrp->addButton(lodHigh_, 2);
    for (auto* r : {lodUltraLow_, lodLow_, lodHigh_}) {
        lodRow_->addWidget(r);
        connect(r, &QRadioButton::toggled, this, [this, lodGrp](bool checked) {
            if (updating_ || !checked) return;
            profile_.perf.lod = lodGrp->checkedId();
            emit profileModified(profile_);
        });
    }
    lodRow_->addStretch();
    hwLay->addLayout(lodRow_);

    // Debounce
    debounceLbl_ = new QLabel(hwCard);
    hwLay->addWidget(debounceLbl_);
    auto* debRow = new QHBoxLayout();
    debounceSlider_ = new QSlider(Qt::Horizontal, hwCard);
    debounceSlider_->setRange(0, 30);
    debounceSpin_ = new QSpinBox(hwCard);
    debounceSpin_->setRange(0, 30);
    debounceSpin_->setMinimumWidth(78);
    debounceSpin_->setSuffix(" ms");
    connect(debounceSlider_, &QSlider::valueChanged, this, [this](int v) {
        if (updating_) return;
        updating_ = true;
        debounceSpin_->setValue(v);
        profile_.perf.debounceMs = v;
        updating_ = false;
        emit profileModified(profile_);
    });
    connect(debounceSpin_, &QSpinBox::valueChanged, this, [this](int v) {
        if (updating_) return;
        updating_ = true;
        debounceSlider_->setValue(v);
        profile_.perf.debounceMs = v;
        updating_ = false;
        emit profileModified(profile_);
    });
    debRow->addWidget(debounceSlider_, 1);
    debRow->addWidget(debounceSpin_);
    hwLay->addLayout(debRow);

    root->addWidget(hwCard);

    // Card 2: Power Management & Advanced Sensor Settings
    auto* advCard = new QFrame(container);
    advCard->setObjectName("Card");
    auto* advLay = new QVBoxLayout(advCard);
    advLay->setSpacing(12);

    powerTitle_ = new QLabel(advCard);
    powerTitle_->setObjectName("SectionTitle");
    advLay->addWidget(powerTitle_);

    powerRow_ = new QBoxLayout(QBoxLayout::LeftToRight);
    powerRow_->setSpacing(10);
    auto* sleepRow = new QHBoxLayout();
    sleepLbl_ = new QLabel(advCard);
    sleepSpin_ = new QSpinBox(advCard);
    sleepSpin_->setRange(1, 60);
    sleepSpin_->setMinimumWidth(78);
    connect(sleepSpin_, &QSpinBox::valueChanged, this, [this](int v) {
        if (updating_) return;
        profile_.perf.powerDownMinutes = v;
        emit profileModified(profile_);
    });
    sleepRow->addWidget(sleepLbl_);
    sleepRow->addWidget(sleepSpin_);
    sleepRow->addStretch();

    motionWakeCheck_ = new QCheckBox(advCard);
    connect(motionWakeCheck_, &QCheckBox::toggled, this, [this](bool on) {
        if (updating_) return;
        profile_.perf.motionWakeup = on;
        emit profileModified(profile_);
    });
    powerRow_->addLayout(sleepRow);
    powerRow_->addWidget(motionWakeCheck_);
    powerRow_->addStretch();
    advLay->addLayout(powerRow_);

    sensorAdvLbl_ = new QLabel(advCard);
    sensorAdvLbl_->setObjectName("SubSectionTitle");
    advLay->addWidget(sensorAdvLbl_);

    advCheckRow_ = new QBoxLayout(QBoxLayout::LeftToRight);
    advCheckRow_->setSpacing(14);
    angleSnapCheck_  = new QCheckBox("Angle Snap", advCard);
    motionSyncCheck_ = new QCheckBox("Motion Sync", advCard);
    rippleCheck_     = new QCheckBox("Ripple Control", advCard);
    for (auto* cb : {angleSnapCheck_, motionSyncCheck_, rippleCheck_}) {
        advCheckRow_->addWidget(cb);
    }
    advCheckRow_->addStretch();
    advLay->addLayout(advCheckRow_);

    connect(angleSnapCheck_, &QCheckBox::toggled, this, [this](bool on) {
        if (updating_) return;
        profile_.perf.angleSnap = on;
        emit profileModified(profile_);
    });
    connect(motionSyncCheck_, &QCheckBox::toggled, this, [this](bool on) {
        if (updating_) return;
        profile_.perf.motionSync = on;
        emit profileModified(profile_);
    });
    connect(rippleCheck_, &QCheckBox::toggled, this, [this](bool on) {
        if (updating_) return;
        profile_.perf.rippleControl = on;
        emit profileModified(profile_);
    });

    root->addWidget(advCard);
    root->addStretch();

    setLanguage(true);
}

void PerformancePage::loadProfile(const Profile& profile, int maxPollingTier, bool turkish) {
    profile_ = profile;
    maxPollingTier_ = std::max(1, maxPollingTier);
    setLanguage(turkish);
}

void PerformancePage::setBluetoothMode(bool bluetooth, int btMaxPollingHz) {
    btMaxPollingHz = (btMaxPollingHz >= 250) ? 250 : 125;
    if (bluetoothMode_ == bluetooth && btMaxPollingHz_ == btMaxPollingHz) return;
    bluetoothMode_ = bluetooth;
    btMaxPollingHz_ = btMaxPollingHz;
    setLanguage(tr_);
}

void PerformancePage::setLanguage(bool turkish) {
    tr_ = turkish;
    hwTitle_->setText(trText(tr_, "Donanım Performans Ayarları", "Hardware Performance Settings"));
    pollingLbl_->setText(trText(tr_, "Raporlama Hızı:", "Polling Rate:"));
    btPollingNote_->setText((btMaxPollingHz_ >= 250)
        ? trText(tr_,
            "Bluetooth modunda yalnızca 125 Hz ve 250 Hz desteklenir; 500 Hz ve üzeri yalnızca 2.4G veya USB kablolu bağlantıda yazılabilir.",
            "Only 125 Hz and 250 Hz are supported over Bluetooth; 500 Hz and above require 2.4G or USB wired mode.")
        : trText(tr_,
            "Bluetooth modunda raporlama hızı 125 Hz ile sınırlıdır; daha yüksek hızlar yalnızca 2.4G veya USB kablolu bağlantıda yazılabilir.",
            "Polling rate is limited to 125 Hz over Bluetooth; higher rates require 2.4G or USB wired mode."));
    lodLbl_->setText(trText(tr_, "Kalkış Mesafesi:", "Lift-Off Distance:"));
    lodUltraLow_->setText(trText(tr_, "0.7 mm · Çok Düşük", "0.7 mm · Ultra Low"));
    lodLow_->setText(trText(tr_, "1 mm · Düşük", "1 mm · Low"));
    lodHigh_->setText(trText(tr_, "2 mm · Yüksek", "2 mm · High"));
    debounceLbl_->setText(trText(tr_, "Tuş Tepki Süresi:", "Debounce Time:"));
    powerTitle_->setText(trText(tr_, "Güç Yönetimi ve Sensör Özellikleri", "Power & Sensor Settings"));
    sleepLbl_->setText(trText(tr_, "Uyku Süresi:", "Sleep Timeout:"));
    sleepSpin_->setSuffix(trText(tr_, " dk", " min"));
    motionWakeCheck_->setText(trText(tr_, "Hareketle Uyandır", "Motion Wake-up"));
    sensorAdvLbl_->setText(trText(tr_, "Gelişmiş Sensör Özellikleri", "Advanced Sensor Settings"));
    angleSnapCheck_->setText(trText(tr_, "Açı Düzeltme", "Angle Snapping"));
    angleSnapCheck_->setToolTip(trText(tr_,
        "Neredeyse düz yatay ve dikey imleç hareketlerini hizalar",
        "Snaps near-straight horizontal and vertical cursor movements"));
    motionSyncCheck_->setText(trText(tr_, "Hareket Senkronizasyonu", "Motion Sync"));
    motionSyncCheck_->setToolTip(trText(tr_,
        "Sensör okumalarını USB raporlama aralıklarıyla senkronize eder",
        "Synchronizes sensor frames with USB polling intervals"));
    rippleCheck_->setText(trText(tr_, "Titreşim Azaltma", "Ripple Control"));
    rippleCheck_->setToolTip(trText(tr_,
        "Yüksek DPI değerlerinde imleç titremesini yumuşatır",
        "Smooths high-frequency cursor jitter at high DPI"));
    syncHardwareUi();
}

void PerformancePage::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    updateResponsiveLayout();
}

void PerformancePage::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    updateResponsiveLayout();
}

void PerformancePage::updateResponsiveLayout() {
    auto dir = (width() < 580) ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight;
    if (lodRow_) lodRow_->setDirection(dir);
    if (powerRow_) powerRow_->setDirection(dir);
    if (advCheckRow_) advCheckRow_->setDirection(dir);
}

void PerformancePage::syncHardwareUi() {
    updating_ = true;
    int maxHz = 1000 * maxPollingTier_;
    const QString btTip = trText(tr_,
        "Bluetooth modunda yazılamaz (2.4G veya USB gerekir)",
        "Cannot be written over Bluetooth (requires 2.4G or USB)");
    const int btEffectiveHz = (profile_.perf.pollingRateHz <= btMaxPollingHz_)
        ? profile_.perf.pollingRateHz
        : btMaxPollingHz_;
    for (auto* btn : pollingBtns_) {
        int hz = btn->property("hz").toInt();
        btn->setVisible(hz <= maxHz || hz == profile_.perf.pollingRateHz || (bluetoothMode_ && hz <= btMaxPollingHz_));
        if (bluetoothMode_) {
            const bool supported = (hz <= btMaxPollingHz_);
            btn->setEnabled(supported);
            btn->setChecked(hz == btEffectiveHz);
            btn->setToolTip(supported ? QString() : btTip);
        } else {
            btn->setEnabled(true);
            btn->setChecked(hz == profile_.perf.pollingRateHz);
            btn->setToolTip(QString());
        }
    }
    if (btPollingNote_) btPollingNote_->setVisible(bluetoothMode_);

    if (profile_.perf.lod == 1) lodLow_->setChecked(true);
    else if (profile_.perf.lod == 2) lodHigh_->setChecked(true);
    else lodUltraLow_->setChecked(true);

    debounceSlider_->setValue(profile_.perf.debounceMs);
    debounceSpin_->setValue(profile_.perf.debounceMs);
    sleepSpin_->setValue(profile_.perf.powerDownMinutes);
    motionWakeCheck_->setChecked(profile_.perf.motionWakeup);
    angleSnapCheck_->setChecked(profile_.perf.angleSnap);
    motionSyncCheck_->setChecked(profile_.perf.motionSync);
    rippleCheck_->setChecked(profile_.perf.rippleControl);
    updating_ = false;
}

} // namespace throne
