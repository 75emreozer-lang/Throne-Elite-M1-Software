#pragma once

#include "core/Protocol.h"

#include <QBoxLayout>
#include <QCheckBox>
#include <QElapsedTimer>
#include <QFrame>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QRadioButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QWidget>
#include <vector>

namespace throne {

class MacroPage : public QWidget {
    Q_OBJECT
public:
    explicit MacroPage(QWidget* parent = nullptr);
    ~MacroPage() override;

    void loadMacros(const std::vector<MacroDef>& macros, bool turkish);
    void setLanguage(bool turkish);

signals:
    void macrosModified(const std::vector<throne::MacroDef>& updated);
    void warningMessage(const QString& msg);
    void statusMessage(const QString& msg);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;

private:
    void updateResponsiveLayout();
    MacroDef* currentMacro();
    void refreshMacroList();
    void refreshActionTable();
    void toggleRecording();
    void stopRecording();
    void appendRecordedAction(const MacroAction& act);

    bool tr_ = true;
    bool updating_ = false;
    bool recording_ = false;
    QElapsedTimer recordTimer_;
    std::vector<MacroDef> macros_;
    int currentMacroIdx_ = -1;

    QBoxLayout* mainSplit_ = nullptr;
    QFrame* leftCard_ = nullptr;
    QBoxLayout* recBar_ = nullptr;
    QBoxLayout* loopBar_ = nullptr;
    QBoxLayout* loopTopRow_ = nullptr;

    QLabel* listTitle_ = nullptr;
    QListWidget* macroList_ = nullptr;
    QPushButton* newBtn_ = nullptr;
    QPushButton* renameBtn_ = nullptr;
    QPushButton* delBtn_ = nullptr;
    QPushButton* importBtn_ = nullptr;
    QPushButton* exportBtn_ = nullptr;

    QLabel* editorTitle_ = nullptr;
    QLabel* countLbl_ = nullptr;
    QTableWidget* actionTable_ = nullptr;

    QPushButton* recordBtn_ = nullptr;
    QCheckBox* autoDelayCheck_ = nullptr;
    QSpinBox* fixedDelaySpin_ = nullptr;

    QPushButton* addKeyBtn_ = nullptr;
    QPushButton* addMouseBtn_ = nullptr;
    QPushButton* addDelayBtn_ = nullptr;
    QPushButton* addMoveBtn_ = nullptr;
    QPushButton* editActBtn_ = nullptr;
    QPushButton* delActBtn_ = nullptr;

    QPushButton* topBtn_ = nullptr;
    QPushButton* upBtn_ = nullptr;
    QPushButton* downBtn_ = nullptr;
    QPushButton* bottomBtn_ = nullptr;

    QRadioButton* loopHold_ = nullptr;
    QRadioButton* loopToggle_ = nullptr;
    QRadioButton* loopFixed_ = nullptr;
    QSpinBox* loopCountSpin_ = nullptr;
};

} // namespace throne
