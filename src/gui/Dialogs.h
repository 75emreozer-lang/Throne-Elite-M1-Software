#pragma once

#include "core/Protocol.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QSpinBox>

namespace throne {

class FireKeyDialog : public QDialog {
    Q_OBJECT
public:
    explicit FireKeyDialog(bool turkish, const KeyCode& current, QWidget* parent = nullptr);
    KeyCode resultCode() const;

private:
    QSpinBox* intervalSpin_ = nullptr;
    QSpinBox* loopSpin_ = nullptr;
};

class KeyComboDialog : public QDialog {
    Q_OBJECT
public:
    explicit KeyComboDialog(bool turkish, const KeyCode& current, QWidget* parent = nullptr);
    KeyCode resultCode() const;

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void updatePreview();
    bool tr_ = true;
    QCheckBox* ctrlBox_ = nullptr;
    QCheckBox* shiftBox_ = nullptr;
    QCheckBox* altBox_ = nullptr;
    QCheckBox* winBox_ = nullptr;
    QLineEdit* keyEdit_ = nullptr;
    QPushButton* clearKeyBtn_ = nullptr;
    QLabel* previewLbl_ = nullptr;
    QPushButton* okBtn_ = nullptr;
    uint8_t hidUsage_ = 0x00;
};

class DpiLockDialog : public QDialog {
    Q_OBJECT
public:
    explicit DpiLockDialog(bool turkish, const DpiConfig& dpi, const KeyCode& current, QWidget* parent = nullptr);
    KeyCode resultCode() const;

private:
    QComboBox* stageCombo_ = nullptr;
};

class MacroAssignDialog : public QDialog {
    Q_OBJECT
public:
    explicit MacroAssignDialog(bool turkish, const std::vector<MacroDef>& macros, const KeyCode& current, int currentMacroId, QWidget* parent = nullptr);
    int selectedMacroId() const;
    uint8_t loopType() const;
    uint8_t loopCount() const;

private:
    QComboBox* macroCombo_ = nullptr;
    QRadioButton* loopHold_ = nullptr;
    QRadioButton* loopToggle_ = nullptr;
    QRadioButton* loopFixed_ = nullptr;
    QSpinBox* loopCountSpin_ = nullptr;
};

class RunAppDialog : public QDialog {
    Q_OBJECT
public:
    explicit RunAppDialog(bool turkish, const QString& currentUrl, QWidget* parent = nullptr);
    QString url() const;

private:
    QLineEdit* pathEdit_ = nullptr;
};

} // namespace throne
