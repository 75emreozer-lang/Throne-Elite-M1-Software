#include "MacroPage.h"
#include "Dialogs.h"
#include "I18n.h"
#include "core/ProfileStore.h"

#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QScrollArea>
#include <QShowEvent>
#include <QVBoxLayout>
#include <algorithm>

namespace throne {

MacroPage::MacroPage(QWidget* parent) : QWidget(parent) {
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    outer->addWidget(scroll);

    auto* container = new QWidget(scroll);
    scroll->setWidget(container);

    mainSplit_ = new QBoxLayout(QBoxLayout::LeftToRight, container);
    mainSplit_->setContentsMargins(14, 14, 14, 14);
    mainSplit_->setSpacing(12);

    // Left panel: Macro library
    leftCard_ = new QFrame(container);
    leftCard_->setObjectName("Card");
    leftCard_->setMinimumWidth(240);
    leftCard_->setMaximumWidth(285);
    auto* leftLay = new QVBoxLayout(leftCard_);

    listTitle_ = new QLabel(leftCard_);
    listTitle_->setObjectName("SectionTitle");
    leftLay->addWidget(listTitle_);

    macroList_ = new QListWidget(leftCard_);
    macroList_->setMinimumHeight(88);
    connect(macroList_, &QListWidget::currentRowChanged, this, [this](int row) {
        if (updating_) return;
        stopRecording();
        currentMacroIdx_ = row;
        refreshActionTable();
    });
    leftLay->addWidget(macroList_, 1);

    auto* libBtns1 = new QHBoxLayout();
    libBtns1->setSpacing(6);
    newBtn_    = new QPushButton(leftCard_);
    renameBtn_ = new QPushButton(leftCard_);
    delBtn_    = new QPushButton(leftCard_);
    for (auto* b : {newBtn_, renameBtn_, delBtn_}) b->setObjectName("SmallButton");
    libBtns1->addWidget(newBtn_);
    libBtns1->addWidget(renameBtn_);
    libBtns1->addWidget(delBtn_);
    leftLay->addLayout(libBtns1);

    auto* libBtns2 = new QHBoxLayout();
    libBtns2->setSpacing(6);
    importBtn_ = new QPushButton(leftCard_);
    exportBtn_ = new QPushButton(leftCard_);
    for (auto* b : {importBtn_, exportBtn_}) b->setObjectName("SmallButton");
    libBtns2->addWidget(importBtn_);
    libBtns2->addWidget(exportBtn_);
    leftLay->addLayout(libBtns2);

    mainSplit_->addWidget(leftCard_);

    // Right panel: Action editor
    auto* rightCard = new QFrame(container);
    rightCard->setObjectName("Card");
    auto* rightLay = new QVBoxLayout(rightCard);
    rightLay->setSpacing(8);

    auto* hdr = new QHBoxLayout();
    editorTitle_ = new QLabel(rightCard);
    editorTitle_->setObjectName("SectionTitle");
    countLbl_ = new QLabel(rightCard);
    countLbl_->setObjectName("SubtleNote");
    hdr->addWidget(editorTitle_);
    hdr->addStretch();
    hdr->addWidget(countLbl_);
    rightLay->addLayout(hdr);

    // Record bar
    recBar_ = new QBoxLayout(QBoxLayout::LeftToRight);
    recBar_->setSpacing(8);
    recordBtn_ = new QPushButton(rightCard);
    recordBtn_->setObjectName("PrimaryButton");
    recordBtn_->setCheckable(true);
    auto* delayWrap = new QHBoxLayout();
    autoDelayCheck_ = new QCheckBox(rightCard);
    autoDelayCheck_->setChecked(true);
    fixedDelaySpin_ = new QSpinBox(rightCard);
    fixedDelaySpin_->setRange(5, 4095);
    fixedDelaySpin_->setMinimumWidth(86);
    fixedDelaySpin_->setValue(50);
    fixedDelaySpin_->setSuffix(" ms");
    fixedDelaySpin_->setEnabled(false);
    connect(autoDelayCheck_, &QCheckBox::toggled, this, [this](bool autoOn) {
        fixedDelaySpin_->setEnabled(!autoOn);
    });
    connect(recordBtn_, &QPushButton::clicked, this, &MacroPage::toggleRecording);
    delayWrap->addWidget(autoDelayCheck_);
    delayWrap->addWidget(fixedDelaySpin_);
    delayWrap->addStretch();

    recBar_->addWidget(recordBtn_);
    recBar_->addLayout(delayWrap, 1);
    rightLay->addLayout(recBar_);

    // Table + reorder column
    auto* midLay = new QHBoxLayout();
    midLay->setSpacing(8);
    actionTable_ = new QTableWidget(0, 4, rightCard);
    actionTable_->setMinimumHeight(140);
    actionTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    actionTable_->setSelectionMode(QAbstractItemView::SingleSelection);
    actionTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    actionTable_->verticalHeader()->setVisible(false);
    actionTable_->horizontalHeader()->setMinimumSectionSize(28);
    actionTable_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    actionTable_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    actionTable_->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    actionTable_->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    midLay->addWidget(actionTable_, 1);

    auto* moveCol = new QVBoxLayout();
    moveCol->setSpacing(4);
    topBtn_    = new QPushButton(rightCard);
    upBtn_     = new QPushButton(rightCard);
    downBtn_   = new QPushButton(rightCard);
    bottomBtn_ = new QPushButton(rightCard);
    editActBtn_ = new QPushButton(rightCard);
    delActBtn_  = new QPushButton(rightCard);
    for (auto* b : {topBtn_, upBtn_, downBtn_, bottomBtn_, editActBtn_, delActBtn_}) {
        b->setObjectName("SmallButton");
        b->setMinimumWidth(78);
        moveCol->addWidget(b);
    }
    moveCol->addStretch();
    midLay->addLayout(moveCol);
    rightLay->addLayout(midLay, 1);

    // Insert event bar (2x2 grid fits narrow 50% windows cleanly)
    auto* insGrid = new QGridLayout();
    insGrid->setSpacing(6);
    addKeyBtn_   = new QPushButton(rightCard);
    addMouseBtn_ = new QPushButton(rightCard);
    addDelayBtn_ = new QPushButton(rightCard);
    addMoveBtn_  = new QPushButton(rightCard);
    for (auto* b : {addKeyBtn_, addMouseBtn_, addDelayBtn_, addMoveBtn_}) b->setObjectName("SmallButton");
    insGrid->addWidget(addKeyBtn_,   0, 0);
    insGrid->addWidget(addMouseBtn_, 0, 1);
    insGrid->addWidget(addDelayBtn_, 1, 0);
    insGrid->addWidget(addMoveBtn_,  1, 1);
    rightLay->addLayout(insGrid);

    // Loop mode bar (adapts to 1 row, 2 rows, or 3 rows based on rightCard width)
    loopBar_ = new QBoxLayout(QBoxLayout::LeftToRight);
    loopBar_->setSpacing(8);
    loopTopRow_ = new QBoxLayout(QBoxLayout::LeftToRight);
    loopTopRow_->setSpacing(10);
    loopTopRow_->setAlignment(Qt::AlignLeft);
    loopHold_   = new QRadioButton(rightCard);
    loopToggle_ = new QRadioButton(rightCard);
    loopHold_->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    loopToggle_->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    loopTopRow_->addWidget(loopHold_);
    loopTopRow_->addWidget(loopToggle_);

    auto* fixedWrap = new QHBoxLayout();
    fixedWrap->setSpacing(6);
    loopFixed_  = new QRadioButton(rightCard);
    loopCountSpin_ = new QSpinBox(rightCard);
    loopCountSpin_->setRange(1, 255);
    loopCountSpin_->setMinimumWidth(68);
    fixedWrap->addWidget(loopFixed_);
    fixedWrap->addWidget(loopCountSpin_);
    fixedWrap->addStretch();

    loopBar_->addLayout(loopTopRow_);
    loopBar_->addLayout(fixedWrap);
    rightLay->addLayout(loopBar_);

    mainSplit_->addWidget(rightCard, 1);

    // Wire up buttons
    connect(newBtn_, &QPushButton::clicked, this, [this]() {
        stopRecording();
        bool ok = false;
        QString name = askTextInput(this, tr_,
                                    trText(tr_, "Yeni Makro", "New Macro"),
                                    trText(tr_, "Makro adı:", "Macro name:"),
                                    trText(tr_, "Makro %1", "Macro %1").arg(macros_.size() + 1), &ok);
        if (!ok || name.trimmed().isEmpty()) return;
        int maxId = 0;
        for (const auto& m : macros_) maxId = std::max(maxId, m.id);
        MacroDef m;
        m.id = maxId + 1;
        m.name = name.trimmed();
        macros_.push_back(m);
        currentMacroIdx_ = static_cast<int>(macros_.size()) - 1;
        refreshMacroList();
        refreshActionTable();
        emit macrosModified(macros_);
    });

    connect(renameBtn_, &QPushButton::clicked, this, [this]() {
        auto* m = currentMacro();
        if (!m) return;
        bool ok = false;
        QString name = askTextInput(this, tr_,
                                    trText(tr_, "Makroyu Yeniden Adlandır", "Rename Macro"),
                                    trText(tr_, "Yeni ad:", "New name:"),
                                    m->name, &ok);
        if (ok && !name.trimmed().isEmpty()) {
            m->name = name.trimmed();
            refreshMacroList();
            emit macrosModified(macros_);
        }
    });

    connect(delBtn_, &QPushButton::clicked, this, [this]() {
        if (currentMacroIdx_ < 0 || currentMacroIdx_ >= static_cast<int>(macros_.size())) return;
        stopRecording();
        macros_.erase(macros_.begin() + currentMacroIdx_);
        if (currentMacroIdx_ >= static_cast<int>(macros_.size())) {
            currentMacroIdx_ = static_cast<int>(macros_.size()) - 1;
        }
        refreshMacroList();
        refreshActionTable();
        emit macrosModified(macros_);
    });

    connect(importBtn_, &QPushButton::clicked, this, [this]() {
        QString path = QFileDialog::getOpenFileName(this, trText(tr_, "Makro İçe Aktar", "Import Macros"),
                                                    QString(), "Macro Library (*.mlf)");
        if (path.isEmpty()) return;
        std::vector<MacroDef> imported;
        if (ProfileStore::loadMlf(path, imported)) {
            int maxId = 0;
            for (const auto& m : macros_) maxId = std::max(maxId, m.id);
            for (auto& m : imported) {
                m.id = ++maxId;
                macros_.push_back(m);
            }
            if (currentMacroIdx_ < 0 && !macros_.empty()) currentMacroIdx_ = 0;
            refreshMacroList();
            refreshActionTable();
            emit macrosModified(macros_);
            emit statusMessage(trText(tr_, "Makrolar içe aktarıldı.", "Macros imported."));
        }
    });

    connect(exportBtn_, &QPushButton::clicked, this, [this]() {
        QString path = QFileDialog::getSaveFileName(this, trText(tr_, "Makro Dışa Aktar", "Export Macros"),
                                                    "MacroLibrary.mlf", "Macro Library (*.mlf)");
        if (path.isEmpty()) return;
        if (ProfileStore::saveMlf(path, macros_)) {
            emit statusMessage(trText(tr_, "Makro kütüphanesi dışa aktarıldı.", "Macro library exported."));
        }
    });

    // Action insertion
    connect(addKeyBtn_, &QPushButton::clicked, this, [this]() {
        auto* m = currentMacro();
        if (!m) return;
        KeyComboDialog dlg(tr_, {0x00, 0x00, 0x00}, this);
        if (dlg.exec() == QDialog::Accepted) {
            KeyCode kc = dlg.resultCode();
            std::vector<uint8_t> modVks;
            if (kc[1] & 0x11) modVks.push_back(0xA2); // LCtrl
            if (kc[1] & 0x22) modVks.push_back(0xA0); // LShift
            if (kc[1] & 0x44) modVks.push_back(0xA4); // LAlt
            if (kc[1] & 0x88) modVks.push_back(0x5B); // LWin
            uint8_t mainVk = hidUsageToVk(kc[2]);
            if (!modVks.empty() || mainVk != 0) {
                for (uint8_t mvk : modVks) {
                    m->actions.push_back(MacroAction::makeKey(mvk, false));
                }
                if (mainVk != 0) {
                    m->actions.push_back(MacroAction::makeKey(mainVk, false));
                }
                m->actions.push_back(MacroAction::makeDelay(fixedDelaySpin_->value()));
                if (mainVk != 0) {
                    m->actions.push_back(MacroAction::makeKey(mainVk, true));
                }
                for (auto it = modVks.rbegin(); it != modVks.rend(); ++it) {
                    m->actions.push_back(MacroAction::makeKey(*it, true));
                }
                refreshActionTable();
                emit macrosModified(macros_);
            }
        }
    });

    connect(addMouseBtn_, &QPushButton::clicked, this, [this]() {
        auto* m = currentMacro();
        if (!m) return;
        QStringList opts = {
            trText(tr_, "Sol Tık", "Left Click"),
            trText(tr_, "Sağ Tık", "Right Click"),
            trText(tr_, "Orta Tık", "Middle Click"),
            trText(tr_, "Geri", "Back"),
            trText(tr_, "İleri", "Forward")
        };
        bool ok = false;
        QString pick = askItemInput(this, tr_,
                                    trText(tr_, "Fare Tuşu Ekle", "Insert Mouse Click"),
                                    trText(tr_, "Tuş:", "Button:"), opts, 0, false, &ok);
        if (!ok) return;
        int idx = opts.indexOf(pick);
        if (idx >= 0) {
            uint8_t vkMouse = static_cast<uint8_t>(0xE0 + idx);
            m->actions.push_back(MacroAction::makeMouseButton(vkMouse, false));
            m->actions.push_back(MacroAction::makeDelay(fixedDelaySpin_->value()));
            m->actions.push_back(MacroAction::makeMouseButton(vkMouse, true));
            refreshActionTable();
            emit macrosModified(macros_);
        }
    });

    connect(addDelayBtn_, &QPushButton::clicked, this, [this]() {
        auto* m = currentMacro();
        if (!m) return;
        bool ok = false;
        int ms = askIntInput(this, tr_,
                             trText(tr_, "Bekleme Ekle", "Insert Delay"),
                             trText(tr_, "Süre:", "Duration:"),
                             50, 1, 4095, 10, &ok);
        if (ok) {
            m->actions.push_back(MacroAction::makeDelay(ms));
            refreshActionTable();
            emit macrosModified(macros_);
        }
    });

    connect(addMoveBtn_, &QPushButton::clicked, this, [this]() {
        auto* m = currentMacro();
        if (!m) return;
        QDialog dlg(this);
        dlg.setWindowTitle(trText(tr_, "İmleç / Tekerlek Ekle", "Insert Cursor / Scroll"));
        auto* fl = new QFormLayout(&dlg);
        auto* axisCombo = new QComboBox(&dlg);
        axisCombo->addItem(trText(tr_, "İmleç X · Sol / Sağ", "Cursor X"), 0xE5);
        axisCombo->addItem(trText(tr_, "İmleç Y · Yukarı / Aşağı", "Cursor Y"), 0xE6);
        axisCombo->addItem(trText(tr_, "Tekerlek", "Wheel"), 0xE7);
        auto* valSpin = new QSpinBox(&dlg);
        valSpin->setRange(-127, 127);
        valSpin->setValue(10);
        connect(axisCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), &dlg, [axisCombo, valSpin]() {
            if (axisCombo->currentData().toInt() == 0xE7) valSpin->setRange(-7, 7);
            else valSpin->setRange(-127, 127);
        });
        fl->addRow(trText(tr_, "Tür:", "Type:"), axisCombo);
        fl->addRow(trText(tr_, "Miktar:", "Delta:"), valSpin);
        auto* bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
        localizeButtonBox(bb, tr_);
        connect(bb, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
        connect(bb, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
        fl->addRow(bb);
        if (dlg.exec() == QDialog::Accepted) {
            m->actions.push_back(MacroAction::makeCursorMove(static_cast<uint8_t>(axisCombo->currentData().toInt()),
                                                             static_cast<int8_t>(valSpin->value())));
            refreshActionTable();
            emit macrosModified(macros_);
        }
    });

    connect(editActBtn_, &QPushButton::clicked, this, [this]() {
        auto* m = currentMacro();
        int r = actionTable_->currentRow();
        if (!m || r < 0 || r >= static_cast<int>(m->actions.size())) return;
        auto& act = m->actions[r];
        if (act.isDelay()) {
            bool ok = false;
            int ms = askIntInput(this, tr_,
                                 trText(tr_, "Beklemeyi Düzenle", "Edit Delay"),
                                 trText(tr_, "Süre (ms):", "Delay (ms):"),
                                 act.delayMs(), 1, 4095, 5, &ok);
            if (ok) act = MacroAction::makeDelay(ms);
        } else if (act.typeOrVk >= 0xE5 && act.typeOrVk <= 0xE7) {
            bool ok = false;
            int lim = (act.typeOrVk == 0xE7) ? 7 : 127;
            int dv = askIntInput(this, tr_,
                                 trText(tr_, "Değeri Düzenle", "Edit Delta"),
                                 trText(tr_, "Miktar:", "Delta:"),
                                 act.signedDelta(), -lim, lim, 1, &ok);
            if (ok) act = MacroAction::makeCursorMove(act.typeOrVk, static_cast<int8_t>(dv));
        } else {
            act.flags ^= 0x80; // Toggle Press / Release
        }
        refreshActionTable();
        actionTable_->selectRow(r);
        emit macrosModified(macros_);
    });

    connect(delActBtn_, &QPushButton::clicked, this, [this]() {
        auto* m = currentMacro();
        int r = actionTable_->currentRow();
        if (!m || r < 0 || r >= static_cast<int>(m->actions.size())) return;
        m->actions.erase(m->actions.begin() + r);
        refreshActionTable();
        if (r < static_cast<int>(m->actions.size())) actionTable_->selectRow(r);
        emit macrosModified(macros_);
    });

    auto moveRow = [this](int mode) {
        auto* m = currentMacro();
        int r = actionTable_->currentRow();
        if (!m || r < 0 || r >= static_cast<int>(m->actions.size())) return;
        int n = static_cast<int>(m->actions.size());
        int dst = r;
        if (mode == 0) dst = 0;
        else if (mode == 1) dst = std::max(0, r - 1);
        else if (mode == 2) dst = std::min(n - 1, r + 1);
        else if (mode == 3) dst = n - 1;
        if (dst == r) return;
        auto item = m->actions[r];
        m->actions.erase(m->actions.begin() + r);
        m->actions.insert(m->actions.begin() + dst, item);
        refreshActionTable();
        actionTable_->selectRow(dst);
        emit macrosModified(macros_);
    };
    connect(topBtn_,    &QPushButton::clicked, this, [moveRow]() { moveRow(0); });
    connect(upBtn_,     &QPushButton::clicked, this, [moveRow]() { moveRow(1); });
    connect(downBtn_,   &QPushButton::clicked, this, [moveRow]() { moveRow(2); });
    connect(bottomBtn_, &QPushButton::clicked, this, [moveRow]() { moveRow(3); });

    auto updateLoop = [this]() {
        if (updating_) return;
        auto* m = currentMacro();
        if (!m) return;
        if (loopToggle_->isChecked()) m->loopType = 4;
        else if (loopFixed_->isChecked()) m->loopType = 2;
        else m->loopType = 1;
        m->loopCount = static_cast<uint8_t>(loopCountSpin_->value());
        emit macrosModified(macros_);
    };
    connect(loopHold_,      &QRadioButton::toggled, this, updateLoop);
    connect(loopToggle_,    &QRadioButton::toggled, this, updateLoop);
    connect(loopFixed_,     &QRadioButton::toggled, this, updateLoop);
    connect(loopCountSpin_, QOverload<int>::of(&QSpinBox::valueChanged), this, updateLoop);

    setLanguage(true);
}

MacroPage::~MacroPage() {
    stopRecording();
}

void MacroPage::loadMacros(const std::vector<MacroDef>& macros, bool turkish) {
    stopRecording();
    macros_ = macros;
    if (macros_.empty()) {
        currentMacroIdx_ = -1;
    } else if (currentMacroIdx_ < 0 || currentMacroIdx_ >= static_cast<int>(macros_.size())) {
        currentMacroIdx_ = 0;
    }
    tr_ = turkish;
    refreshMacroList();
    refreshActionTable();
    setLanguage(turkish);
}

void MacroPage::setLanguage(bool turkish) {
    tr_ = turkish;
    listTitle_->setText(trText(tr_, "Makro Kütüphanesi", "Macro Library"));
    newBtn_->setText(trText(tr_, "Yeni", "New"));
    renameBtn_->setText(trText(tr_, "Adlandır", "Rename"));
    delBtn_->setText(trText(tr_, "Sil", "Delete"));
    importBtn_->setText(trText(tr_, "İçe Aktar", "Import"));
    exportBtn_->setText(trText(tr_, "Dışa Aktar", "Export"));

    editorTitle_->setText(trText(tr_, "Makro Düzenleyici", "Macro Editor"));
    recordBtn_->setText(recording_ ? trText(tr_, "Kaydı Durdur", "Stop Record") : trText(tr_, "Kaydı Başlat", "Start Record"));
    autoDelayCheck_->setText(trText(tr_, "Otomatik Gecikme", "Automatic Delay"));
    autoDelayCheck_->setToolTip(trText(tr_,
        "İşaretsizse her olay arasında sabit gecikme (ms) kullanılır",
        "When unchecked, uses the fixed delay value (ms)"));

    actionTable_->setHorizontalHeaderLabels({
        "#",
        trText(tr_, "Olay / Tuş", "Event / Key"),
        trText(tr_, "Tür", "Type"),
        trText(tr_, "Ham Kod", "Raw")
    });

    addKeyBtn_->setText(trText(tr_, "+ Klavye Tuşu", "+ Key"));
    addMouseBtn_->setText(trText(tr_, "+ Fare Tıkı", "+ Mouse Click"));
    addDelayBtn_->setText(trText(tr_, "+ Bekleme", "+ Delay"));
    addMoveBtn_->setText(trText(tr_, "+ İmleç / Tekerlek", "+ Cursor / Scroll"));

    topBtn_->setText(trText(tr_, "En Üst", "Top"));
    upBtn_->setText(trText(tr_, "Yukarı", "Up"));
    downBtn_->setText(trText(tr_, "Aşağı", "Down"));
    bottomBtn_->setText(trText(tr_, "En Alt", "Bottom"));
    editActBtn_->setText(trText(tr_, "Düzenle", "Modify"));
    delActBtn_->setText(trText(tr_, "Sil", "Delete"));

    loopHold_->setText(trText(tr_, "Basılı tutulduğu sürece", "Cycle until release"));
    loopToggle_->setText(trText(tr_, "Tekrar basılana kadar", "Toggle until pressed"));
    loopFixed_->setText(trText(tr_, "Tekrar sayısı:", "Specified cycles:"));

    refreshActionTable();
    updateResponsiveLayout();
}

void MacroPage::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    updateResponsiveLayout();
}

void MacroPage::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    updateResponsiveLayout();
}

void MacroPage::updateResponsiveLayout() {
    const int w = width();
    if (w <= 0) return;
    const bool narrow = w < 710;
    if (mainSplit_ && leftCard_) {
        if (narrow) {
            mainSplit_->setDirection(QBoxLayout::TopToBottom);
            leftCard_->setMinimumWidth(0);
            leftCard_->setMaximumWidth(QWIDGETSIZE_MAX);
            leftCard_->setMaximumHeight(230);
        } else {
            mainSplit_->setDirection(QBoxLayout::LeftToRight);
            leftCard_->setMinimumWidth(240);
            leftCard_->setMaximumWidth(285);
            leftCard_->setMaximumHeight(QWIDGETSIZE_MAX);
        }
    }
    const int rightAvail = narrow ? (w - 28) : (w - 240 - 12 - 28);
    if (recBar_) {
        recBar_->setDirection(rightAvail < 430 ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
    }
    if (loopBar_) {
        loopBar_->setDirection(rightAvail < 640 ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
    }
    if (loopTopRow_) {
        loopTopRow_->setDirection(rightAvail < 420 ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
    }
}

MacroDef* MacroPage::currentMacro() {
    if (currentMacroIdx_ < 0 || currentMacroIdx_ >= static_cast<int>(macros_.size())) return nullptr;
    return &macros_[currentMacroIdx_];
}

void MacroPage::refreshMacroList() {
    updating_ = true;
    macroList_->clear();
    for (const auto& m : macros_) {
        macroList_->addItem(QString("%1  (%2)").arg(m.name).arg(m.actions.size()));
    }
    if (currentMacroIdx_ >= 0 && currentMacroIdx_ < macroList_->count()) {
        macroList_->setCurrentRow(currentMacroIdx_);
    }
    updating_ = false;
}

void MacroPage::refreshActionTable() {
    updating_ = true;
    actionTable_->setRowCount(0);
    auto* m = currentMacro();
    if (!m) {
        countLbl_->setText("0 / 125");
        updating_ = false;
        return;
    }

    int wireEvents = static_cast<int>(encodeMacroWireBytes(m->actions).size() / 3);
    countLbl_->setText(QString("%1: %2 / %3")
        .arg(trText(tr_, "Donanım Olayı", "Device Events"))
        .arg(wireEvents)
        .arg(kMaxMacroActions));

    actionTable_->setRowCount(static_cast<int>(m->actions.size()));
    for (int i = 0; i < static_cast<int>(m->actions.size()); ++i) {
        const auto& a = m->actions[i];
        actionTable_->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        actionTable_->setItem(i, 1, new QTableWidgetItem(describeMacroAction(a, tr_)));
        QString kind = a.isDelay()
            ? trText(tr_, "Bekleme", "Delay")
            : (a.isKeyUp() ? trText(tr_, "Bırakma", "Release") : trText(tr_, "Basma", "Press"));
        actionTable_->setItem(i, 2, new QTableWidgetItem(kind));
        QString raw = QString("%1 %2 %3 %4")
            .arg(a.typeOrVk, 2, 16, QChar('0'))
            .arg(a.flags, 2, 16, QChar('0'))
            .arg(a.paramHi, 2, 16, QChar('0'))
            .arg(a.paramLo, 2, 16, QChar('0'))
            .toUpper();
        actionTable_->setItem(i, 3, new QTableWidgetItem(raw));
    }

    if (m->loopType == 4) loopToggle_->setChecked(true);
    else if (m->loopType == 2) loopFixed_->setChecked(true);
    else loopHold_->setChecked(true);
    loopCountSpin_->setValue(std::clamp<int>(m->loopCount, 1, 255));
    updating_ = false;
}

void MacroPage::toggleRecording() {
    if (recording_) {
        stopRecording();
        return;
    }
    if (!currentMacro()) {
        emit warningMessage(trText(tr_, "Önce bir makro seçin veya oluşturun.", "Select or create a macro first."));
        recordBtn_->setChecked(false);
        return;
    }
    recording_ = true;
    recordTimer_.start();
    qApp->installEventFilter(this);
    recordBtn_->setChecked(true);
    recordBtn_->setText(trText(tr_, "Kaydı Durdur", "Stop Record"));
}

void MacroPage::stopRecording() {
    if (!recording_) return;
    recording_ = false;
    qApp->removeEventFilter(this);
    recordBtn_->setChecked(false);
    recordBtn_->setText(trText(tr_, "Kaydı Başlat", "Start Record"));
    refreshMacroList();
    emit macrosModified(macros_);
}

void MacroPage::appendRecordedAction(const MacroAction& act) {
    auto* m = currentMacro();
    if (!m) return;

    int wireCount = static_cast<int>(encodeMacroWireBytes(m->actions).size() / 3);
    if (wireCount >= kMaxMacroActions) {
        stopRecording();
        emit warningMessage(trText(tr_, "Maksimum makro kapasitesine ulaşıldı.", "Maximum macro capacity (125 events) reached."));
        return;
    }

    if (!m->actions.empty()) {
        int delay = autoDelayCheck_->isChecked()
            ? std::clamp<int>(static_cast<int>(recordTimer_.restart()), 5, 4095)
            : fixedDelaySpin_->value();
        m->actions.push_back(MacroAction::makeDelay(delay));
    } else {
        recordTimer_.restart();
    }
    m->actions.push_back(act);
    refreshActionTable();
}

bool MacroPage::eventFilter(QObject* watched, QEvent* event) {
    if (!recording_) return QWidget::eventFilter(watched, event);

    // Do not record clicks on the Stop Record button itself
    if (watched == recordBtn_) return false;

    if (event->type() == QEvent::KeyPress || event->type() == QEvent::KeyRelease) {
        auto* ke = static_cast<QKeyEvent*>(event);
        if (ke->isAutoRepeat()) return true;
        uint8_t vk = qtKeyToVk(ke->key(), ke->nativeScanCode(), ke->nativeVirtualKey());
        if (vk != 0) {
            appendRecordedAction(MacroAction::makeKey(vk, event->type() == QEvent::KeyRelease));
        }
        return true;
    }

    if (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonRelease) {
        auto* me = static_cast<QMouseEvent*>(event);
        if (recordBtn_->rect().contains(recordBtn_->mapFromGlobal(me->globalPosition().toPoint()))) {
            return false;
        }
        uint8_t vkMouse = 0;
        if (me->button() == Qt::LeftButton) vkMouse = 0xE0;
        else if (me->button() == Qt::RightButton) vkMouse = 0xE1;
        else if (me->button() == Qt::MiddleButton) vkMouse = 0xE2;
        else if (me->button() == Qt::BackButton) vkMouse = 0xE3;
        else if (me->button() == Qt::ForwardButton) vkMouse = 0xE4;
        if (vkMouse != 0) {
            appendRecordedAction(MacroAction::makeMouseButton(vkMouse, event->type() == QEvent::MouseButtonRelease));
        }
        return true;
    }

    return QWidget::eventFilter(watched, event);
}

} // namespace throne
