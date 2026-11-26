#pragma once

#include <QDialogButtonBox>
#include <QInputDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QStringList>

namespace throne {

inline QString trText(bool tr, const char* turkish, const char* english) {
    return tr ? QString::fromUtf8(turkish) : QString::fromUtf8(english);
}

inline QString buttonSlotName(int idx, bool tr) {
    static const char* trNames[9] = {
        "1 · Sol Tuş",
        "2 · Sağ Tuş",
        "3 · Orta Tekerlek Tuşu",
        "6 · İleri (Üst Yan Tuş)",
        "7 · Geri (Alt Yan Tuş)",
        "4 · Üst Orta Tuş",
        "5 · Alt Orta Tuş (DPI)",
        "8 · Yan Tekerlek Yukarı",
        "9 · Yan Tekerlek Aşağı"
    };
    static const char* enNames[9] = {
        "1 · Left Button",
        "2 · Right Button",
        "3 · Middle Button",
        "6 · Forward (Upper Side)",
        "7 · Backward (Lower Side)",
        "4 · Upper Center Button",
        "5 · Lower Center (DPI)",
        "8 · Thumb Wheel Up",
        "9 · Thumb Wheel Down"
    };
    if (idx < 0 || idx >= 9) return "?";
    return QString::fromUtf8(tr ? trNames[idx] : enNames[idx]);
}

inline QString lightingModeName(int mode, bool tr) {
    switch (mode) {
        case 0: return tr ? "Kapalı" : "Off";
        case 1: return tr ? "Renkli Akış (Streaming)" : "Colorful Streaming";
        case 2: return tr ? "Nefes Alma (Breathing)" : "Breathing";
        case 3: return tr ? "Sabit (Steady)" : "Steady";
        case 4: return tr ? "Neon" : "Neon";
        case 5: return tr ? "Yılan (Snake)" : "Snake";
        case 6: return tr ? "Renkli Sabit" : "Colorful Steady";
        case 7: return tr ? "Dalga (Wave)" : "Wave";
        case 8: return tr ? "Titreşim (Flicker)" : "Flicker";
        case 9: return tr ? "Yıldız Parıltısı" : "Stars Twinkle";
        default: return QString("Mode %1").arg(mode);
    }
}

inline void localizeButtonBox(QDialogButtonBox* box, bool tr) {
    if (!box) return;
    if (auto* b = box->button(QDialogButtonBox::Ok)) b->setText(trText(tr, "Tamam", "OK"));
    if (auto* b = box->button(QDialogButtonBox::Cancel)) b->setText(trText(tr, "İptal", "Cancel"));
    if (auto* b = box->button(QDialogButtonBox::Save)) b->setText(trText(tr, "Kaydet", "Save"));
    if (auto* b = box->button(QDialogButtonBox::Close)) b->setText(trText(tr, "Kapat", "Close"));
    if (auto* b = box->button(QDialogButtonBox::Yes)) b->setText(trText(tr, "Evet", "Yes"));
    if (auto* b = box->button(QDialogButtonBox::No)) b->setText(trText(tr, "Hayır", "No"));
    if (auto* b = box->button(QDialogButtonBox::Reset)) b->setText(trText(tr, "Sıfırla", "Reset"));
}

inline bool askConfirm(QWidget* parent, bool tr, const QString& title, const QString& text, bool danger = false) {
    QMessageBox box(QMessageBox::Question, title, text, QMessageBox::NoButton, parent);
    QPushButton* yesBtn = box.addButton(trText(tr, "Evet", "Yes"),
                                        danger ? QMessageBox::DestructiveRole : QMessageBox::YesRole);
    QPushButton* noBtn = box.addButton(trText(tr, "Hayır", "No"), QMessageBox::NoRole);
    box.setDefaultButton(danger ? noBtn : yesBtn);
    box.setEscapeButton(noBtn);
    box.exec();
    return box.clickedButton() == yesBtn;
}

inline void showWarning(QWidget* parent, bool tr, const QString& title, const QString& text) {
    QMessageBox box(QMessageBox::Warning, title, text, QMessageBox::NoButton, parent);
    QPushButton* okBtn = box.addButton(trText(tr, "Tamam", "OK"), QMessageBox::AcceptRole);
    box.setDefaultButton(okBtn);
    box.setEscapeButton(okBtn);
    box.exec();
}

inline QString askTextInput(QWidget* parent, bool tr, const QString& title, const QString& label,
                            const QString& initial = {}, bool* okOut = nullptr) {
    QInputDialog dlg(parent);
    dlg.setWindowTitle(title);
    dlg.setLabelText(label);
    dlg.setTextValue(initial);
    dlg.setOkButtonText(trText(tr, "Tamam", "OK"));
    dlg.setCancelButtonText(trText(tr, "İptal", "Cancel"));
    const bool ok = (dlg.exec() == QDialog::Accepted);
    if (okOut) *okOut = ok;
    return ok ? dlg.textValue() : QString();
}

inline int askIntInput(QWidget* parent, bool tr, const QString& title, const QString& label,
                       int val, int minVal, int maxVal, int step = 1, bool* okOut = nullptr) {
    QInputDialog dlg(parent);
    dlg.setInputMode(QInputDialog::IntInput);
    dlg.setWindowTitle(title);
    dlg.setLabelText(label);
    dlg.setIntRange(minVal, maxVal);
    dlg.setIntStep(step);
    dlg.setIntValue(val);
    dlg.setOkButtonText(trText(tr, "Tamam", "OK"));
    dlg.setCancelButtonText(trText(tr, "İptal", "Cancel"));
    const bool ok = (dlg.exec() == QDialog::Accepted);
    if (okOut) *okOut = ok;
    return ok ? dlg.intValue() : val;
}

inline QString askItemInput(QWidget* parent, bool tr, const QString& title, const QString& label,
                            const QStringList& items, int current = 0, bool editable = false,
                            bool* okOut = nullptr) {
    QInputDialog dlg(parent);
    dlg.setWindowTitle(title);
    dlg.setLabelText(label);
    dlg.setComboBoxItems(items);
    dlg.setComboBoxEditable(editable);
    if (current >= 0 && current < items.size()) dlg.setTextValue(items.at(current));
    dlg.setOkButtonText(trText(tr, "Tamam", "OK"));
    dlg.setCancelButtonText(trText(tr, "İptal", "Cancel"));
    const bool ok = (dlg.exec() == QDialog::Accepted);
    if (okOut) *okOut = ok;
    return ok ? dlg.textValue() : QString();
}

} // namespace throne
