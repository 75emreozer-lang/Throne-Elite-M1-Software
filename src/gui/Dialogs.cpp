#include "Dialogs.h"
#include "I18n.h"

#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace throne {

FireKeyDialog::FireKeyDialog(bool tr, const KeyCode& current, QWidget* parent) : QDialog(parent) {
    setWindowTitle(trText(tr, "Ateş Tuşu Ayarları", "Fire Key Settings"));
    setMinimumWidth(340);

    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout();

    intervalSpin_ = new QSpinBox(this);
    intervalSpin_->setRange(5, 255);
    intervalSpin_->setSuffix(" ms");
    intervalSpin_->setValue(current[0] == 0x30 ? std::clamp<int>(current[1], 5, 255) : 50);

    loopSpin_ = new QSpinBox(this);
    loopSpin_->setRange(0, 255);
    loopSpin_->setValue(current[0] == 0x30 ? current[2] : 3);

    form->addRow(trText(tr, "Aralık (5~255 ms):", "Interval (5~255 ms):"), intervalSpin_);
    form->addRow(trText(tr, "Tekrar (0 = Basılıyken sürekli):", "Repeat (0 = Continuous hold):"), loopSpin_);
    layout->addLayout(form);

    auto* tripleBtn = new QPushButton(trText(tr, "Hızlı Ayar: Üçlü Tık (50 ms, 3×)", "Quick Preset: Triple Click (50 ms, 3×)"), this);
    connect(tripleBtn, &QPushButton::clicked, this, [this]() {
        intervalSpin_->setValue(50);
        loopSpin_->setValue(3);
    });
    layout->addWidget(tripleBtn);

    auto* note = new QLabel(trText(tr,
        "Aralık küçüldükçe ateşleme hızlanır. Tekrar = 0 iken tuş basılı tutulduğu sürece ateş eder.",
        "Smaller intervals fire faster. Loop = 0 keeps firing while the button is held."), this);
    note->setWordWrap(true);
    note->setObjectName("SubtleNote");
    layout->addWidget(note);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    localizeButtonBox(buttons, tr);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
}

KeyCode FireKeyDialog::resultCode() const {
    return {0x30, static_cast<uint8_t>(intervalSpin_->value()), static_cast<uint8_t>(loopSpin_->value())};
}

KeyComboDialog::KeyComboDialog(bool tr, const KeyCode& current, QWidget* parent) : QDialog(parent), tr_(tr) {
    setWindowTitle(trText(tr, "Tuş veya Kombinasyon Ata", "Single Key or Key Combination"));
    setMinimumWidth(420);

    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(10);

    auto* helpLbl = new QLabel(trText(tr,
        "Tek bir klavye tuşu, tek başına değiştirici (örn. sadece Win/Super) veya kombinasyon (örn. Ctrl+C) atayabilirsiniz. Değiştirici kutuları isteğe bağlıdır.",
        "Assign a single key, a standalone modifier (e.g. Win/Super only), or a combination (e.g. Ctrl+C). Modifier checkboxes are optional."), this);
    helpLbl->setWordWrap(true);
    helpLbl->setObjectName("SubtleNote");
    layout->addWidget(helpLbl);

    auto* modRow = new QHBoxLayout();
    ctrlBox_  = new QCheckBox("Ctrl", this);
    shiftBox_ = new QCheckBox("Shift", this);
    altBox_   = new QCheckBox("Alt", this);
    winBox_   = new QCheckBox("Win / Super", this);
    modRow->addWidget(ctrlBox_);
    modRow->addWidget(shiftBox_);
    modRow->addWidget(altBox_);
    modRow->addWidget(winBox_);
    layout->addLayout(modRow);

    if (current[0] == 0x70) {
        ctrlBox_->setChecked((current[1] & 0x11) != 0);
        shiftBox_->setChecked((current[1] & 0x22) != 0);
        altBox_->setChecked((current[1] & 0x44) != 0);
        winBox_->setChecked((current[1] & 0x88) != 0);
        hidUsage_ = current[2];
    }

    auto* lbl = new QLabel(trText(tr, "İsteğe bağlı ana tuş (kutuya tıklayıp basın):", "Optional main key (click box and press a key):"), this);
    layout->addWidget(lbl);

    auto* keyRow = new QHBoxLayout();
    keyEdit_ = new QLineEdit(this);
    keyEdit_->setReadOnly(true);
    keyEdit_->setAlignment(Qt::AlignCenter);
    keyEdit_->setPlaceholderText(trText(tr, "İsteğe bağlı — kutuya tıklayıp bir tuşa basın", "Optional — click here and press a key"));
    keyEdit_->installEventFilter(this);

    clearKeyBtn_ = new QPushButton(trText(tr, "Temizle", "Clear"), this);
    connect(clearKeyBtn_, &QPushButton::clicked, this, [this]() {
        hidUsage_ = 0x00;
        updatePreview();
    });
    keyRow->addWidget(keyEdit_, 1);
    keyRow->addWidget(clearKeyBtn_);
    layout->addLayout(keyRow);

    previewLbl_ = new QLabel(this);
    previewLbl_->setAlignment(Qt::AlignCenter);
    previewLbl_->setObjectName("KeyPreviewBox");
    layout->addWidget(previewLbl_);

    for (auto* cb : {ctrlBox_, shiftBox_, altBox_, winBox_}) {
        connect(cb, &QCheckBox::toggled, this, &KeyComboDialog::updatePreview);
    }

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    localizeButtonBox(buttons, tr);
    okBtn_ = buttons->button(QDialogButtonBox::Ok);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);

    updatePreview();
}

bool KeyComboDialog::eventFilter(QObject* watched, QEvent* event) {
    if (watched == keyEdit_ && event->type() == QEvent::KeyPress) {
        auto* ke = static_cast<QKeyEvent*>(event);
        int k = ke->key();
        if (k == Qt::Key_Control || k == Qt::Key_Shift || k == Qt::Key_Alt || k == Qt::Key_Meta ||
            k == Qt::Key_Super_L || k == Qt::Key_Super_R) {
            return true;
        }
        uint8_t vk = qtKeyToVk(k, ke->nativeScanCode(), ke->nativeVirtualKey());
        uint8_t hid = vkToHidUsage(vk);
        if (hid != 0) {
            hidUsage_ = hid;
            updatePreview();
        }
        return true;
    }
    return QDialog::eventFilter(watched, event);
}

void KeyComboDialog::updatePreview() {
    keyEdit_->setText(hidUsage_ != 0 ? hidUsageToName(hidUsage_) : QString());
    clearKeyBtn_->setEnabled(hidUsage_ != 0);

    KeyCode kc = resultCode();
    bool valid = (kc[1] != 0 || kc[2] != 0);
    if (valid) {
        previewLbl_->setText(QString("%1 %2")
            .arg(trText(tr_, "Atanacak:", "Will assign:"))
            .arg(describeKeyCode(kc, tr_)));
    } else {
        previewLbl_->setText(trText(tr_, "Henüz bir tuş seçilmedi", "No key selected yet"));
    }
    if (okBtn_) okBtn_->setEnabled(valid);
}

KeyCode KeyComboDialog::resultCode() const {
    uint8_t mod = 0;
    if (ctrlBox_->isChecked())  mod |= 0x01;
    if (shiftBox_->isChecked()) mod |= 0x02;
    if (altBox_->isChecked())   mod |= 0x04;
    if (winBox_->isChecked())   mod |= 0x08;
    return {0x70, mod, hidUsage_};
}

DpiLockDialog::DpiLockDialog(bool tr, const DpiConfig& dpi, const KeyCode& current, QWidget* parent) : QDialog(parent) {
    setWindowTitle(trText(tr, "DPI Kilidi Seç", "Select DPI Lock Value"));
    setMinimumWidth(320);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel(trText(tr, "Bu tuş basılıyken geçilecek DPI kademesi:", "Target DPI stage while held:"), this));

    stageCombo_ = new QComboBox(this);
    for (int i = 0; i < kDpiStageCount; ++i) {
        stageCombo_->addItem(QString("%1 %2 — %3 DPI").arg(trText(tr, "Kademe", "Stage")).arg(i + 1).arg(dpi.dpiX[i]), i);
    }
    if (current[0] == 0x50 && current[1] < kDpiStageCount) {
        stageCombo_->setCurrentIndex(current[1]);
    }
    layout->addWidget(stageCombo_);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    localizeButtonBox(buttons, tr);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
}

KeyCode DpiLockDialog::resultCode() const {
    return {0x50, static_cast<uint8_t>(stageCombo_->currentData().toInt()), 0x00};
}

MacroAssignDialog::MacroAssignDialog(bool tr, const std::vector<MacroDef>& macros, const KeyCode& current, int currentMacroId, QWidget* parent)
    : QDialog(parent) {
    setWindowTitle(trText(tr, "Makro Ata", "Assign Macro"));
    setMinimumWidth(360);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel(trText(tr, "Kütüphaneden Makro Seçin:", "Select Macro from Library:"), this));

    macroCombo_ = new QComboBox(this);
    int selectIdx = 0;
    for (int i = 0; i < static_cast<int>(macros.size()); ++i) {
        const auto& m = macros[i];
        macroCombo_->addItem(QString("%1 (%2)").arg(m.name).arg(m.actions.size()), m.id);
        if (m.id == currentMacroId) selectIdx = i;
    }
    if (!macros.empty()) macroCombo_->setCurrentIndex(selectIdx);
    layout->addWidget(macroCombo_);

    loopHold_   = new QRadioButton(trText(tr, "Tuş bırakılana kadar döngü", "Cycle until key release"), this);
    loopToggle_ = new QRadioButton(trText(tr, "Tekrar basılana kadar döngü", "Cycle until pressed again"), this);
    loopFixed_  = new QRadioButton(trText(tr, "Belirtilen tekrar sayısı:", "Specified cycle count:"), this);

    uint8_t lt = (current[0] == 0x90) ? static_cast<uint8_t>((current[1] >> 4) & 0x0F) : 1;
    uint8_t lc = (current[0] == 0x90 && current[2] > 0) ? current[2] : 1;
    if (lt == 4) loopToggle_->setChecked(true);
    else if (lt == 2) loopFixed_->setChecked(true);
    else loopHold_->setChecked(true);

    auto* countRow = new QHBoxLayout();
    loopCountSpin_ = new QSpinBox(this);
    loopCountSpin_->setRange(1, 255);
    loopCountSpin_->setValue(lc);
    countRow->addWidget(loopFixed_);
    countRow->addWidget(loopCountSpin_);

    layout->addWidget(loopHold_);
    layout->addWidget(loopToggle_);
    layout->addLayout(countRow);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    localizeButtonBox(buttons, tr);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
}

int MacroAssignDialog::selectedMacroId() const {
    return macroCombo_->currentData().toInt();
}

uint8_t MacroAssignDialog::loopType() const {
    if (loopToggle_->isChecked()) return 4;
    if (loopFixed_->isChecked()) return 2;
    return 1;
}

uint8_t MacroAssignDialog::loopCount() const {
    return static_cast<uint8_t>(loopCountSpin_->value());
}

RunAppDialog::RunAppDialog(bool tr, const QString& currentUrl, QWidget* parent) : QDialog(parent) {
    setWindowTitle(trText(tr, "Uygulama Çalıştır", "Run Application"));
    setMinimumWidth(440);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel(trText(tr, "Çalıştırılacak program veya komut yolu:", "Executable path or shell command:"), this));

    auto* row = new QHBoxLayout();
    pathEdit_ = new QLineEdit(currentUrl, this);
#ifdef Q_OS_WIN
    pathEdit_->setPlaceholderText("C:\\Program Files\\App\\app.exe");
#else
    pathEdit_->setPlaceholderText("/usr/bin/firefox");
#endif
    auto* browseBtn = new QPushButton(trText(tr, "Gözat...", "Browse..."), this);
    connect(browseBtn, &QPushButton::clicked, this, [this, tr]() {
#ifdef Q_OS_WIN
        const QString startDir = qEnvironmentVariable("ProgramFiles", QStringLiteral("C:/Program Files"));
        const QString filter = trText(tr, "Uygulamalar (*.exe);;Tüm Dosyalar (*)", "Applications (*.exe);;All Files (*)");
#else
        const QString startDir = QStringLiteral("/usr/bin");
        const QString filter = trText(tr, "Tüm Dosyalar (*)", "All Files (*)");
#endif
        QString file = QFileDialog::getOpenFileName(this, trText(tr, "Uygulama Seç", "Select Executable"),
                                                    startDir, filter);
        if (!file.isEmpty()) pathEdit_->setText(file);
    });
    row->addWidget(pathEdit_, 1);
    row->addWidget(browseBtn);
    layout->addLayout(row);

    auto* note = new QLabel(trText(tr,
        "Not: Bu özellik fare yazılımı arka planda (veya sistem tepsisinde) açıkken tuşa basıldığında çalışır.",
        "Note: Launches when the button is pressed while Throne M1 is running (including in system tray)."), this);
    note->setWordWrap(true);
    note->setObjectName("SubtleNote");
    layout->addWidget(note);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    localizeButtonBox(buttons, tr);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);
}

QString RunAppDialog::url() const {
    return pathEdit_->text().trimmed();
}

} // namespace throne
