#include "Theme.h"

#include <QGuiApplication>
#include <QPainter>
#include <QPen>
#include <QStyleHints>
#include <algorithm>
#include <cmath>

namespace throne {

namespace {

double linearizeChannel(double c) {
    return (c <= 0.03928) ? (c / 12.92) : std::pow((c + 0.055) / 1.055, 2.4);
}

double relLuminance(const QColor& col) {
    return 0.2126 * linearizeChannel(col.redF())
         + 0.7152 * linearizeChannel(col.greenF())
         + 0.0722 * linearizeChannel(col.blueF());
}

double contrastRatio(const QColor& a, const QColor& b) {
    double l1 = relLuminance(a);
    double l2 = relLuminance(b);
    if (l1 < l2) std::swap(l1, l2);
    return (l1 + 0.05) / (l2 + 0.05);
}

QColor blendColors(const QColor& a, const QColor& b, double t) {
    t = std::clamp(t, 0.0, 1.0);
    int r = static_cast<int>(std::round(a.red() * (1.0 - t) + b.red() * t));
    int g = static_cast<int>(std::round(a.green() * (1.0 - t) + b.green() * t));
    int bl = static_cast<int>(std::round(a.blue() * (1.0 - t) + b.blue() * t));
    int al = static_cast<int>(std::round(a.alpha() * (1.0 - t) + b.alpha() * t));
    return QColor(std::clamp(r, 0, 255), std::clamp(g, 0, 255), std::clamp(bl, 0, 255), std::clamp(al, 0, 255));
}

QColor pickOnColor(const QColor& bg) {
    QColor light("#FFFFFF");
    QColor dark("#111317");
    return (contrastRatio(light, bg) >= contrastRatio(dark, bg)) ? light : dark;
}

QString hexStr(const QColor& c) {
    return c.name(QColor::HexRgb);
}

QString rgbaStr(const QColor& c, double alpha) {
    int a = std::clamp(static_cast<int>(std::round(alpha * 255.0)), 0, 255);
    return QString("rgba(%1, %2, %3, %4)").arg(c.red()).arg(c.green()).arg(c.blue()).arg(a);
}

ThemeColors makeThroneDarkColors() {
    ThemeColors c;
    c.isDark        = true;
    c.bg            = QColor("#16181D");
    c.topBar        = QColor("#1B1E26");
    c.sidebar       = QColor("#1A1D24");
    c.card          = QColor("#1F222A");
    c.inputBg       = QColor("#16181D");
    c.buttonBg      = QColor("#272B35");
    c.hoverBg       = QColor("#323744");
    c.pressedBg     = QColor("#1E222B");
    c.disabledBg    = QColor("#1B1E24");
    c.disabledFg    = QColor("#616775");
    c.border        = QColor("#2E3340");
    c.borderStrong  = QColor("#5A6275");
    c.text          = QColor("#EAECEF");
    c.textSecondary = QColor("#B4BAC6");
    c.muted         = QColor("#8F97A6");
    c.accent        = QColor("#E53935");
    c.accentHover   = QColor("#EF5350");
    c.accentPressed = QColor("#B71C1C");
    c.onAccent      = QColor("#FFFFFF");
    c.closeBg       = QColor(255, 255, 255, 20);
    c.onlineFg      = QColor("#4ADE80");
    c.onlineBg      = QColor(46, 204, 113, 41);
    c.onlineBorder  = QColor("#2E7D32");
    c.sleepFg       = QColor("#FBBF24");
    c.sleepBg       = QColor(251, 191, 36, 41);
    c.sleepBorder   = QColor("#B45309");
    c.offlineFg     = QColor("#F87171");
    c.offlineBg     = QColor(239, 68, 68, 41);
    c.offlineBorder = QColor("#991B1B");
    return c;
}

} // namespace

ThemeColors resolveThemeColors(const QString& themeMode,
                               const QPalette& pal,
                               Qt::ColorScheme schemeOverride) {
    if (themeMode == "throne-dark") {
        return makeThroneDarkColors();
    }

    ThemeColors c;
    QColor winBg   = pal.color(QPalette::Active, QPalette::Window);
    QColor baseBg  = pal.color(QPalette::Active, QPalette::Base);
    QColor altBg   = pal.color(QPalette::Active, QPalette::AlternateBase);
    QColor btnBg   = pal.color(QPalette::Active, QPalette::Button);
    QColor winText = pal.color(QPalette::Active, QPalette::WindowText);
    QColor linkCol = pal.color(QPalette::Active, QPalette::Link);
    QColor hiCol   = pal.color(QPalette::Active, QPalette::Highlight);
    QColor accCol  = pal.color(QPalette::Active, QPalette::Accent);

    // "system" mode follows the OS color scheme when Qt reports it, because
    // Windows Qt palettes frequently contain stale light roles in dark mode.
    const bool systemMode = (themeMode == "system");
    Qt::ColorScheme cs = schemeOverride;
    if (cs == Qt::ColorScheme::Unknown && QGuiApplication::instance()) {
        if (auto* hints = QGuiApplication::styleHints()) {
            cs = hints->colorScheme();
        }
    }

    bool isDark = winBg.isValid() ? (relLuminance(winBg) < 0.25) : true;
    if (systemMode) {
        if (cs == Qt::ColorScheme::Dark) isDark = true;
        else if (cs == Qt::ColorScheme::Light) isDark = false;
    }

    auto matchesPolarity = [isDark](const QColor& col) {
        return col.isValid() && (isDark ? relLuminance(col) < 0.25 : relLuminance(col) >= 0.45);
    };

    if (!matchesPolarity(winBg)) {
        winBg = isDark ? QColor("#202020") : QColor("#F3F3F3");
    } else if (!isDark && relLuminance(winBg) > 0.96) {
        // Soften pure-white Window backgrounds so white cards retain crisp elevation.
        winBg = QColor("#F3F3F3");
    }

    if (!winText.isValid() || (isDark && relLuminance(winText) < 0.50) || (!isDark && relLuminance(winText) >= 0.35)) {
        winText = isDark ? QColor("#EAECEF") : QColor("#1A1D23");
    }

    // Discard secondary palette roles whose polarity disagrees with the active scheme
    // rather than clamping them to winBg (which would break downstream contrast checks).
    if (!matchesPolarity(baseBg)) baseBg = QColor();
    if (!matchesPolarity(altBg))  altBg  = QColor();
    if (!matchesPolarity(btnBg))  btnBg  = QColor();

    c.isDark = isDark;
    c.text = winText;
    c.muted = blendColors(winText, winBg, 0.42);
    c.textSecondary = blendColors(winText, winBg, 0.22);

    // Choose vibrant, readable accent (Material You KDE puts low-contrast container in Highlight, true accent in Link/Accent)
    QColor candidate = (accCol.isValid() && accCol != winBg) ? accCol : hiCol;
    if (candidate.isValid() && contrastRatio(candidate, winBg) < 2.6 &&
        linkCol.isValid() && contrastRatio(linkCol, winBg) >= 2.6 && linkCol.hsvSaturationF() > 0.15) {
        candidate = linkCol;
    }
    if (!candidate.isValid() || contrastRatio(candidate, winBg) < 2.0) {
        candidate = (linkCol.isValid() && contrastRatio(linkCol, winBg) >= 2.0)
            ? linkCol
            : QColor(c.isDark ? "#E53935" : "#C62828");
    }
    c.accent = candidate;
    c.onAccent = pickOnColor(c.accent);
    c.accentHover = blendColors(c.accent, c.onAccent, c.isDark ? 0.14 : 0.10);
    c.accentPressed = blendColors(c.accent, c.isDark ? QColor("#000000") : QColor("#111111"), 0.22);

    // Layered neutral surfaces derived cleanly from desktop Window/Base/AlternateBase/Button
    c.bg = (c.isDark && baseBg.isValid() && relLuminance(baseBg) <= relLuminance(winBg))
        ? blendColors(winBg, baseBg, 0.25)
        : winBg;

    QColor topCand;
    if (altBg.isValid() && (!c.isDark || relLuminance(altBg) < 0.16)) {
        topCand = altBg;
    } else if (btnBg.isValid() && (!c.isDark || relLuminance(btnBg) < 0.16)) {
        topCand = btnBg;
    }
    c.topBar = topCand.isValid()
        ? blendColors(c.bg, topCand, c.isDark ? 0.60 : 0.35)
        : blendColors(c.bg, c.text, c.isDark ? 0.04 : 0.035);
    if (contrastRatio(c.topBar, c.bg) < 1.04) {
        c.topBar = blendColors(c.bg, c.text, c.isDark ? 0.04 : 0.035);
    }
    c.sidebar = blendColors(c.bg, c.topBar, 0.65);

    auto isValidCardCandidate = [&](const QColor& cand) {
        if (!cand.isValid() || contrastRatio(cand, c.bg) < 1.10) return false;
        if (c.isDark) {
            return relLuminance(cand) > relLuminance(c.bg) && relLuminance(cand) < 0.22;
        }
        return relLuminance(cand) > relLuminance(c.bg);
    };
    QColor cardCand;
    if (isValidCardCandidate(altBg)) cardCand = altBg;
    else if (isValidCardCandidate(btnBg)) cardCand = btnBg;

    if (cardCand.isValid()) {
        c.card = c.isDark ? blendColors(cardCand, c.text, 0.02)
                          : blendColors(cardCand, QColor("#FFFFFF"), 0.70);
    } else {
        c.card = c.isDark ? blendColors(c.bg, c.text, 0.06) : QColor("#FFFFFF");
    }

    const bool baseGoodForInput = baseBg.isValid()
        && contrastRatio(baseBg, c.card) >= 1.08
        && (c.isDark ? relLuminance(baseBg) < relLuminance(c.card)
                     : relLuminance(baseBg) >= relLuminance(c.card));
    c.inputBg = baseGoodForInput
        ? baseBg
        : (c.isDark ? blendColors(c.bg, QColor("#000000"), 0.22) : QColor("#FFFFFF"));

    const bool btnGoodForCard = btnBg.isValid()
        && btnBg != winBg
        && contrastRatio(btnBg, c.card) >= 1.08
        && (c.isDark
            ? (relLuminance(btnBg) > relLuminance(c.card) && relLuminance(btnBg) < 0.28)
            : (relLuminance(btnBg) < relLuminance(c.card) && relLuminance(btnBg) >= 0.70));
    c.buttonBg = btnGoodForCard
        ? btnBg
        : blendColors(c.card, c.text, c.isDark ? 0.065 : 0.045);
    c.hoverBg   = blendColors(c.buttonBg, c.text, 0.10);
    c.pressedBg = c.isDark
        ? blendColors(c.buttonBg, c.bg, 0.28)
        : blendColors(c.buttonBg, c.text, 0.14);

    c.disabledBg = blendColors(c.bg, c.card, 0.5);
    c.disabledFg = blendColors(c.text, c.bg, 0.62);

    c.border       = blendColors(c.bg, c.text, c.isDark ? 0.14 : 0.16);
    c.borderStrong = blendColors(c.bg, c.text, c.isDark ? 0.34 : 0.36);

    c.closeBg = c.isDark ? QColor(255, 255, 255, 22) : QColor(0, 0, 0, 18);

    if (c.isDark) {
        c.onlineFg      = QColor("#52C98A");
        c.onlineBg      = QColor(46, 204, 113, 38);
        c.onlineBorder  = QColor("#2E7D32");
        c.sleepFg       = QColor("#FBBF24");
        c.sleepBg       = QColor(251, 191, 36, 38);
        c.sleepBorder   = QColor("#B45309");
        c.offlineFg     = QColor("#F87171");
        c.offlineBg     = QColor(239, 68, 68, 38);
        c.offlineBorder = QColor("#991B1B");
    } else {
        c.onlineFg      = QColor("#15803D");
        c.onlineBg      = QColor(22, 163, 74, 28);
        c.onlineBorder  = QColor("#16A34A");
        c.sleepFg       = QColor("#B45309");
        c.sleepBg       = QColor(217, 119, 6, 28);
        c.sleepBorder   = QColor("#D97706");
        c.offlineFg     = QColor("#B91C1C");
        c.offlineBg     = QColor(220, 38, 38, 28);
        c.offlineBorder = QColor("#DC2626");
    }
    return c;
}

QString buildStyleSheet(const ThemeColors& c, bool useSystemFont) {
    QString fontRule = useSystemFont
        ? QString("font-size: 13px;")
        : QString("font-family: \"Inter\", \"Noto Sans\", sans-serif; font-size: 13px;");
    const char* checkRes = (relLuminance(c.onAccent) > 0.5) ? ":/assets/check.png" : ":/assets/check_dark.png";

    QString qss = QString(R"(
        QMainWindow, QDialog { background-color: %1; color: %2; %3 }
        #CentralFrame { background-color: %1; border: 1px solid %4; }
        #CentralFrame[maximized="true"] { border: none; }
        #TopBar { background-color: %5; border-bottom: 1px solid %4; }
        #BottomBar { background-color: %5; border-top: 1px solid %4; }
        #HeaderDivider { background-color: %4; }
        #BrandSubtitle { color: %6; font-size: 11px; font-weight: 700; letter-spacing: 2px; padding-left: 4px; }
        #HeaderMenuBtn { background: transparent; border: none; border-radius: 6px; padding: 0px; }
        #HeaderMenuBtn:hover, #HeaderMenuBtn:pressed { background-color: %7; }
        #HeaderMenuBtn::menu-indicator { image: none; width: 0px; }
        #WinCtrlBtn { background: transparent; border: none; border-radius: 15px; padding: 0px; }
        #WinCtrlBtn:hover { background-color: %7; }
        #WinCtrlBtn:pressed { background-color: %8; }
        #WinCloseBtn { background-color: %9; border: none; border-radius: 15px; padding: 0px; }
        #WinCloseBtn:hover { background-color: #E53935; }
        #WinCloseBtn:pressed { background-color: #B71C1C; }
        #SidebarPanel { background-color: %10; border-right: 1px solid %4; }
        #Sidebar { background-color: transparent; border: none; padding-top: 10px; outline: none; }
        #SidebarStatusCard { background-color: %11; border: 1px solid %4; border-radius: 10px; }
        #Sidebar::item { height: 40px; padding-left: 10px; margin: 2px 8px; border-radius: 8px; color: %12; font-weight: 500; }
        #Sidebar::item:hover { background-color: %13; color: %2; }
        #Sidebar::item:selected { background-color: %14; color: %15; font-weight: 600; }
        #Card { background-color: %11; border: 1px solid %4; border-radius: 10px; padding: 12px; }
        #Card[activeLive="true"] { border: 2px solid %14; }
        #KeyPreviewBox { font-weight: 700; font-size: 14px; color: %2; background-color: %11; border: 1px solid %4; border-radius: 6px; padding: 8px; }
        #SectionTitle { font-size: 15px; font-weight: 700; color: %2; }
        #SubSectionTitle { font-size: 13px; font-weight: 600; color: %12; margin-top: 6px; }
        #SubtleNote { color: %6; font-size: 12px; }
    )")
    .arg(hexStr(c.bg),
         hexStr(c.text),
         fontRule,
         hexStr(c.border),
         hexStr(c.topBar),
         hexStr(c.muted),
         rgbaStr(c.text, c.isDark ? 0.10 : 0.08),
         rgbaStr(c.text, c.isDark ? 0.16 : 0.14),
         rgbaStr(c.closeBg, c.closeBg.alphaF()),
         hexStr(c.sidebar),
         hexStr(c.card),
         hexStr(c.textSecondary),
         rgbaStr(c.text, c.isDark ? 0.07 : 0.06),
         hexStr(c.accent),
         hexStr(c.onAccent));

    qss += QString(R"(
        #StatusConnLabel { background: transparent; color: %1; font-size: 11px; font-weight: 600; }
        #StatusRateLabel { background: transparent; color: %2; font-size: 11px; font-weight: 500; }
        #BatteryLabel { background: transparent; color: %1; font-weight: 600; font-size: 11px; }
        #BatteryBar { background-color: %3; border: none; border-radius: 2px; min-height: 4px; max-height: 4px; }
        #BatteryBar::chunk { background-color: %4; border-radius: 2px; }
        #BatteryBar[low="true"]::chunk { background-color: %5; border-radius: 2px; }
    )")
    .arg(hexStr(c.text),
         hexStr(c.textSecondary),
         rgbaStr(c.text, c.isDark ? 0.12 : 0.10),
         hexStr(c.accent),
         hexStr(c.offlineFg));

    qss += QString(R"(
        QScrollArea { background: transparent; border: none; }
        QScrollArea > QWidget > QWidget { background: transparent; }
        QScrollBar:vertical { background: transparent; width: 8px; margin: 2px; }
        QScrollBar::handle:vertical { background: %1; border-radius: 4px; min-height: 24px; }
        QScrollBar::handle:vertical:hover { background: %2; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }
        QScrollBar:horizontal { background: transparent; height: 8px; margin: 2px; }
        QScrollBar::handle:horizontal { background: %1; border-radius: 4px; min-width: 24px; }
        QScrollBar::handle:horizontal:hover { background: %2; }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0px; }
        QPushButton { background-color: %3; color: %4; border: 1px solid %1; border-radius: 7px; padding: 6px 12px; font-weight: 500; }
        QPushButton:hover { background-color: %5; border-color: %2; }
        QPushButton:pressed { background-color: %6; }
        QPushButton:disabled { color: %7; background-color: %8; border-color: %1; }
        #PrimaryButton { background-color: %9; border-color: %9; color: %10; font-weight: 700; padding: 7px 16px; }
        #PrimaryButton:hover { background-color: %11; border-color: %11; }
        #PrimaryButton:pressed, #PrimaryButton:checked { background-color: %12; border-color: %12; }
        #PrimaryButton:disabled { color: %7; background-color: %8; border-color: %1; }
        #SecondaryButton { background-color: %3; border: 1px solid %1; padding: 7px 14px; }
        #SmallButton { padding: 4px 8px; font-size: 12px; }
        #AssignButton { text-align: left; padding: 7px 12px; font-size: 13px; background-color: %3; }
        #AssignButton:hover { border-color: %9; background-color: %5; }
        #SegmentedBtn { padding: 5px 6px; font-size: 12px; }
        #SegmentedBtn:checked { background-color: %9; border-color: %9; color: %10; font-weight: 700; }
        #SegmentedBtn:disabled, #SegmentedBtn:checked:disabled { color: %7; background-color: %8; border-color: %1; font-weight: 500; }
    )")
    .arg(hexStr(c.border),
         hexStr(c.borderStrong),
         hexStr(c.buttonBg),
         hexStr(c.text),
         hexStr(c.hoverBg),
         hexStr(c.pressedBg),
         hexStr(c.disabledFg),
         hexStr(c.disabledBg),
         hexStr(c.accent),
         hexStr(c.onAccent),
         hexStr(c.accentHover),
         hexStr(c.accentPressed));

    qss += QString(R"(
        QComboBox, QSpinBox, QDoubleSpinBox, QLineEdit { background-color: %1; color: %2; border: 1px solid %3; border-radius: 6px; padding: 5px 8px; }
        QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus, QLineEdit:focus { border-color: %4; }
        QComboBox QAbstractItemView { background-color: %5; color: %2; border: 1px solid %3; selection-background-color: %4; selection-color: %6; }
        QCheckBox, QRadioButton { color: %2; spacing: 8px; }
        QCheckBox::indicator { width: 17px; height: 17px; border-radius: 4px; border: 2px solid %7; background-color: %1; }
        QCheckBox::indicator:hover { border-color: %4; }
        QCheckBox::indicator:checked { background-color: %4; border-color: %4; image: url(%8); }
        QCheckBox::indicator:disabled { border-color: %3; background-color: %9; }
        QRadioButton::indicator { width: 17px; height: 17px; border-radius: 9px; border: 2px solid %7; background-color: %1; }
        QRadioButton::indicator:hover { border-color: %4; }
        QRadioButton::indicator:checked { border: 2px solid %4; background-color: qradialgradient(cx:0.5, cy:0.5, radius:0.45, fx:0.5, fy:0.5, stop:0 %6, stop:0.55 %6, stop:0.65 %4, stop:1 %4); }
        QRadioButton::indicator:disabled { border-color: %3; background-color: %9; }
        QListWidget, QTableWidget { background-color: %1; color: %2; border: 1px solid %3; border-radius: 6px; gridline-color: %3; }
        QListWidget::item:selected, QTableWidget::item:selected { background-color: %4; color: %6; }
        QHeaderView::section { background-color: %5; color: %10; border: none; border-bottom: 1px solid %3; padding: 6px; font-weight: 600; }
        QSlider::groove:horizontal { height: 6px; background: %3; border-radius: 3px; }
        QSlider::sub-page:horizontal { background: %4; border-radius: 3px; }
        QSlider::handle:horizontal { background: %11; border: 2px solid %4; width: 16px; height: 16px; margin: -5px 0; border-radius: 8px; }
        QProgressBar { background-color: %1; border: 1px solid %3; border-radius: 6px; text-align: center; color: %2; }
        QProgressBar::chunk { background-color: %4; border-radius: 5px; }
        QMenu { background-color: %5; color: %2; border: 1px solid %3; padding: 6px; }
        QMenu::item { padding: 6px 14px; border-radius: 5px; }
        QMenu::item:selected { background-color: %4; color: %6; }
        QMenu::item:disabled { color: %12; background: transparent; }
        QMenu::separator { height: 1px; background: %3; margin: 4px 8px; }
    )")
    .arg(hexStr(c.inputBg),
         hexStr(c.text),
         hexStr(c.border),
         hexStr(c.accent),
         hexStr(c.card),
         hexStr(c.onAccent),
         hexStr(c.borderStrong),
         checkRes,
         hexStr(c.disabledBg),
         hexStr(c.textSecondary),
         c.isDark ? QString("#FFFFFF") : hexStr(c.card),
         hexStr(c.disabledFg));

    return qss;
}

QPixmap tintPixmap(const QPixmap& src, const QColor& color) {
    if (src.isNull()) return src;
    QPixmap out(src.size());
    out.setDevicePixelRatio(src.devicePixelRatio());
    out.fill(Qt::transparent);
    QPainter p(&out);
    p.drawPixmap(0, 0, src);
    p.setCompositionMode(QPainter::CompositionMode_SourceIn);
    p.fillRect(out.rect(), color);
    p.end();
    return out;
}

QIcon makeHamburgerIcon(const QColor& color) {
    QPixmap pm(32, 32);
    pm.fill(Qt::transparent);
    pm.setDevicePixelRatio(2.0);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(color, 1.6, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(3.0, 4.5), QPointF(13.0, 4.5));
    p.drawLine(QPointF(3.0, 8.0), QPointF(13.0, 8.0));
    p.drawLine(QPointF(3.0, 11.5), QPointF(13.0, 11.5));
    return QIcon(pm);
}

QIcon makeMinimizeIcon(const QColor& color) {
    QPixmap pm(32, 32);
    pm.fill(Qt::transparent);
    pm.setDevicePixelRatio(2.0);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(color, 1.6, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(4.5, 8.5), QPointF(11.5, 8.5));
    return QIcon(pm);
}

QIcon makeMaximizeIcon(bool maximized, const QColor& color) {
    QPixmap pm(32, 32);
    pm.fill(Qt::transparent);
    pm.setDevicePixelRatio(2.0);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(color, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    if (!maximized) {
        p.drawRoundedRect(QRectF(4.5, 4.5, 7.0, 7.0), 1.0, 1.0);
    } else {
        p.drawRect(QRectF(4.0, 6.0, 5.5, 5.5));
        p.drawLine(QPointF(6.0, 6.0), QPointF(6.0, 4.0));
        p.drawLine(QPointF(6.0, 4.0), QPointF(11.5, 4.0));
        p.drawLine(QPointF(11.5, 4.0), QPointF(11.5, 9.5));
        p.drawLine(QPointF(11.5, 9.5), QPointF(9.5, 9.5));
    }
    return QIcon(pm);
}

QIcon makeCloseIcon(const QColor& color) {
    QPixmap pm(32, 32);
    pm.fill(Qt::transparent);
    pm.setDevicePixelRatio(2.0);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(color, 1.6, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPointF(5.0, 5.0), QPointF(11.0, 11.0));
    p.drawLine(QPointF(11.0, 5.0), QPointF(5.0, 11.0));
    return QIcon(pm);
}

QPixmap makeStatusDotPixmap(const QColor& color) {
    QPixmap pm(24, 24);
    pm.fill(Qt::transparent);
    pm.setDevicePixelRatio(2.0);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    QColor glow = color;
    glow.setAlpha(50);
    p.setBrush(glow);
    p.drawEllipse(QPointF(6.0, 6.0), 5.0, 5.0);
    p.setBrush(color);
    p.drawEllipse(QPointF(6.0, 6.0), 3.4, 3.4);
    return pm;
}

QPixmap makeBatteryPixmap(int percent, bool hasBattery, int chargingState, const ThemeColors& theme) {
    QPixmap pm(48, 26);
    pm.fill(Qt::transparent);
    pm.setDevicePixelRatio(2.0);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);

    const QColor outline = hasBattery ? theme.textSecondary : theme.muted;
    p.setPen(QPen(outline, 1.25));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(QRectF(1.2, 1.8, 18.6, 9.4), 2.2, 2.2);

    p.setPen(Qt::NoPen);
    p.setBrush(outline);
    p.drawRoundedRect(QRectF(20.6, 4.4, 2.0, 4.2), 0.9, 0.9);

    if (!hasBattery) {
        return pm;
    }

    if (chargingState == 1) {
        QPolygonF bolt;
        bolt << QPointF(11.4, 2.7)
             << QPointF(8.3, 6.9)
             << QPointF(10.5, 6.9)
             << QPointF(9.6, 10.3)
             << QPointF(12.7, 6.1)
             << QPointF(10.5, 6.1);
        p.setBrush(theme.accent);
        p.drawPolygon(bolt);
    } else {
        const int clamped = qBound(0, percent, 100);
        const double frac = clamped / 100.0;
        if (frac > 0.0) {
            const QColor fill = (clamped <= 20 && chargingState == 0) ? theme.offlineFg : theme.accent;
            p.setBrush(fill);
            p.drawRoundedRect(QRectF(3.1, 3.6, qMax(2.0, 14.8 * frac), 5.8), 1.0, 1.0);
        }
    }
    return pm;
}

} // namespace throne
