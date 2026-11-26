#pragma once

#include "Theme.h"
#include "core/Protocol.h"

#include <QBoxLayout>
#include <QColor>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include <array>
#include <vector>

namespace throne {

class MouseCanvasWidget : public QWidget {
    Q_OBJECT
public:
    explicit MouseCanvasWidget(QWidget* parent = nullptr);

    void setSelectedButton(int btnIndex);
    int selectedButton() const { return selected_; }
    void setTheme(const ThemeColors& theme);

signals:
    void buttonClicked(int btnIndex, const QPoint& globalPos, bool openMenu);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    QSize sizeHint() const override { return {400, 500}; }

private:
    QRectF imageRect() const;
    QPointF anchorPoint(int btnIndex, const QRectF& imgRect) const;
    QRectF badgeRect(int btnIndex, const QRectF& imgRect) const;
    int hitTestButton(const QPointF& pos) const;

    QPixmap mousePix_;
    ThemeColors theme_;
    int selected_ = 0;
    int hovered_ = -1;
};

class ButtonsPage : public QWidget {
    Q_OBJECT
public:
    explicit ButtonsPage(QWidget* parent = nullptr);

    void loadProfile(const Profile& profile, const std::vector<MacroDef>& macros, bool turkish);
    void setLanguage(bool turkish);
    void setTheme(const ThemeColors& theme);
    void setBluetoothMode(bool bluetooth, int btMaxPollingHz = 250);

signals:
    void profileModified(const throne::Profile& updated);
    void warningMessage(const QString& msg);

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void openAssignMenu(int btnIndex, const QPoint& globalPos);
    void refreshLabels();
    bool hasAtLeastOneLeftClick(int replaceIdx, const KeyCode& candidate) const;

    bool tr_ = true;
    bool bluetoothMode_ = false;
    int btMaxPollingHz_ = 250;
    Profile profile_;
    std::vector<MacroDef> macros_;

    QBoxLayout* contentLay_ = nullptr;
    QFrame* leftCard_ = nullptr;
    MouseCanvasWidget* canvas_ = nullptr;
    QLabel* titleLbl_ = nullptr;
    QLabel* hintLbl_ = nullptr;
    std::array<QPushButton*, kButtonCount> rowBtns_{};
};

} // namespace throne
