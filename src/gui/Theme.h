#pragma once

#include <QColor>
#include <QIcon>
#include <QPalette>
#include <QPixmap>
#include <QString>
#include <Qt>

namespace throne {

struct ThemeColors {
    bool isDark = true;
    QColor bg;
    QColor topBar;
    QColor sidebar;
    QColor card;
    QColor inputBg;
    QColor buttonBg;
    QColor hoverBg;
    QColor pressedBg;
    QColor disabledBg;
    QColor disabledFg;
    QColor border;
    QColor borderStrong;
    QColor text;
    QColor textSecondary;
    QColor muted;
    QColor accent;
    QColor accentHover;
    QColor accentPressed;
    QColor onAccent;
    QColor closeBg;
    QColor onlineFg;
    QColor onlineBg;
    QColor onlineBorder;
    QColor sleepFg;
    QColor sleepBg;
    QColor sleepBorder;
    QColor offlineFg;
    QColor offlineBg;
    QColor offlineBorder;
};

ThemeColors resolveThemeColors(const QString& themeMode,
                               const QPalette& sysPal,
                               Qt::ColorScheme schemeOverride = Qt::ColorScheme::Unknown);
QString buildStyleSheet(const ThemeColors& c, bool useSystemFont);

QPixmap tintPixmap(const QPixmap& src, const QColor& color);
QIcon makeHamburgerIcon(const QColor& color);
QIcon makeMinimizeIcon(const QColor& color);
QIcon makeMaximizeIcon(bool maximized, const QColor& color);
QIcon makeCloseIcon(const QColor& color);
QPixmap makeStatusDotPixmap(const QColor& color);
QPixmap makeBatteryPixmap(int percent, bool hasBattery, int chargingState, const ThemeColors& theme);

} // namespace throne
