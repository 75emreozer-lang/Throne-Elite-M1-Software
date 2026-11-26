#include "ButtonsPage.h"
#include "Dialogs.h"
#include "I18n.h"

#include <QAction>
#include <QApplication>
#include <QFont>
#include <QHBoxLayout>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QScrollArea>
#include <QVBoxLayout>
#include <algorithm>
#include <cmath>

namespace throne {

namespace {

enum class CalloutSide { Left, Right, LeftOuter, LeftInner };

// Exact normalized (x, y) target anchor centers on 408x515 mouse_clean.png for profile slots 0..8
struct CalloutSpec {
    double nx;
    double ny;
    int displayNumber;
    CalloutSide side;
};

constexpr std::array<CalloutSpec, 9> kCallouts = {{
    {0.4167, 0.1339, 1, CalloutSide::Left},      // 0: Left Click
    {0.7083, 0.1733, 2, CalloutSide::Right},     // 1: Right Click
    {0.5147, 0.2199, 3, CalloutSide::Left},      // 2: Middle Click
    {0.2794, 0.3612, 6, CalloutSide::Left},      // 3: Forward (upper thumb)
    {0.2917, 0.5146, 7, CalloutSide::Left},      // 4: Backward (lower thumb)
    {0.5417, 0.3151, 4, CalloutSide::Right},     // 5: Upper Center
    {0.5564, 0.4122, 5, CalloutSide::Right},     // 6: Lower Center (DPI)
    {0.2917, 0.4272, 8, CalloutSide::LeftOuter}, // 7: Thumb Wheel Up
    {0.2917, 0.4272, 9, CalloutSide::LeftInner}, // 8: Thumb Wheel Down
}};

} // namespace

MouseCanvasWidget::MouseCanvasWidget(QWidget* parent)
    : QWidget(parent),
      mousePix_(":/assets/mouse_clean.png"),
      theme_(resolveThemeColors("throne-dark", QApplication::palette())) {
    setMouseTracking(true);
    setMinimumSize(180, 210);
}

QRectF MouseCanvasWidget::imageRect() const {
    const QSize avail(std::max(1, width() - 16), std::max(1, height() - 16));
    if (mousePix_.isNull()) {
        return QRectF(8.0, 8.0, avail.width(), avail.height());
    }
    const QSizeF scaled = QSizeF(mousePix_.size()).scaled(QSizeF(avail), Qt::KeepAspectRatio);
    const double ox = (width() - scaled.width()) * 0.5;
    const double oy = (height() - scaled.height()) * 0.5;
    return QRectF(ox, oy, scaled.width(), scaled.height());
}

QPointF MouseCanvasWidget::anchorPoint(int btnIndex, const QRectF& imgRect) const {
    const auto& c = kCallouts[btnIndex];
    return QPointF(imgRect.left() + c.nx * imgRect.width(),
                   imgRect.top() + c.ny * imgRect.height());
}

QRectF MouseCanvasWidget::badgeRect(int btnIndex, const QRectF& imgRect) const {
    const auto& c = kCallouts[btnIndex];
    const double r = std::clamp(imgRect.width() * 0.032, 10.0, 13.5);
    const double cy = imgRect.top() + c.ny * imgRect.height();

    auto thumbPairCenters = [&]() -> std::pair<double, double> {
        // Keep #9 clear of the thumb rest silhouette (~0.175 of image width) and prevent #8/#9 overlap or clipping
        double cx9 = std::min(imgRect.left() + imgRect.width() * 0.128,
                              imgRect.left() + imgRect.width() * 0.175 - r - 3.0);
        const double sep = std::max(imgRect.width() * 0.078, r * 2.35);
        double cx8 = cx9 - sep;
        if (cx8 < r + 3.0) {
            cx8 = r + 3.0;
            cx9 = cx8 + sep;
        }
        return {cx8, cx9};
    };

    double cx = imgRect.left();
    switch (c.side) {
        case CalloutSide::Left:
            cx = std::clamp(imgRect.left() + imgRect.width() * 0.072, r + 3.0, width() - r - 3.0);
            break;
        case CalloutSide::Right:
            cx = std::clamp(imgRect.left() + imgRect.width() * 0.928, r + 3.0, width() - r - 3.0);
            break;
        case CalloutSide::LeftOuter:
            cx = thumbPairCenters().first;
            break;
        case CalloutSide::LeftInner:
            cx = thumbPairCenters().second;
            break;
    }
    return QRectF(cx - r, cy - r, r * 2.0, r * 2.0);
}

int MouseCanvasWidget::hitTestButton(const QPointF& pos) const {
    const QRectF img = imageRect();
    for (int i = 0; i < kButtonCount; ++i) {
        if (badgeRect(i, img).adjusted(-3.0, -3.0, 3.0, 3.0).contains(pos)) {
            return i;
        }
    }
    // Check anchor dots on the mouse body (prefer currently selected if #8/#9 share an anchor)
    if (selected_ == 7 || selected_ == 8) {
        const QPointF a = anchorPoint(selected_, img);
        if (std::hypot(pos.x() - a.x(), pos.y() - a.y()) <= 9.0) {
            return selected_;
        }
    }
    for (int i = 0; i < kButtonCount; ++i) {
        const QPointF a = anchorPoint(i, img);
        if (std::hypot(pos.x() - a.x(), pos.y() - a.y()) <= 9.0) {
            return i;
        }
    }
    return -1;
}

void MouseCanvasWidget::setSelectedButton(int btnIndex) {
    selected_ = std::clamp(btnIndex, 0, kButtonCount - 1);
    update();
}

void MouseCanvasWidget::setTheme(const ThemeColors& theme) {
    theme_ = theme;
    update();
}

void MouseCanvasWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);

    const QRectF img = imageRect();
    if (!mousePix_.isNull()) {
        p.drawPixmap(img.toRect(), mousePix_);
    }

    const QRectF badge8 = badgeRect(7, img);
    const QRectF badge9 = badgeRect(8, img);

    for (int pass = 0; pass < 3; ++pass) {
        for (int i = 0; i < kButtonCount; ++i) {
            const bool isSel = (i == selected_);
            const bool isHov = (i == hovered_ && !isSel);
            if ((pass == 0 && (isSel || isHov)) ||
                (pass == 1 && !isHov) ||
                (pass == 2 && !isSel)) {
                continue;
            }

            const auto& c = kCallouts[i];
            const QRectF badge = badgeRect(i, img);
            const QPointF anchor = anchorPoint(i, img);
            const bool fromLeft = (c.side != CalloutSide::Right);
            const double dotR = isSel ? 3.8 : (isHov ? 3.5 : 3.0);

            QColor lineCol = theme_.muted;
            lineCol.setAlpha(120);
            double lineW = 1.2;
            if (isSel) {
                lineCol = theme_.accent;
                lineW = 1.9;
            } else if (isHov) {
                lineCol = theme_.accent;
                lineCol.setAlpha(205);
                lineW = 1.6;
            }

            // 1. Leader line (avoid passing through badge #9 when drawing #8)
            p.setPen(QPen(lineCol, lineW, Qt::SolidLine, Qt::RoundCap));
            if (c.side == CalloutSide::LeftOuter) {
                if (badge8.right() + 1.0 < badge9.left() - 1.0) {
                    p.drawLine(QPointF(badge8.right() + 1.0, anchor.y()),
                               QPointF(badge9.left() - 1.0, anchor.y()));
                }
                if (isSel || isHov || pass == 0) {
                    p.drawLine(QPointF(badge9.right() + 1.0, anchor.y()),
                               QPointF(anchor.x() - dotR, anchor.y()));
                }
            } else {
                const double startX = fromLeft ? (badge.right() + 1.0) : (badge.left() - 1.0);
                const double endX = fromLeft ? (anchor.x() - dotR) : (anchor.x() + dotR);
                if ((fromLeft && startX < endX) || (!fromLeft && startX > endX)) {
                    p.drawLine(QPointF(startX, anchor.y()), QPointF(endX, anchor.y()));
                }
            }

            // 2. Anchor target dot on the mouse body
            if (isSel || isHov) {
                QColor halo = theme_.accent;
                halo.setAlpha(isSel ? 80 : 60);
                p.setPen(Qt::NoPen);
                p.setBrush(halo);
                p.drawEllipse(anchor, isSel ? 8.0 : 6.5, isSel ? 8.0 : 6.5);

                p.setPen(QPen(theme_.onAccent, isSel ? 1.3 : 1.1));
                p.setBrush(theme_.accent);
                p.drawEllipse(anchor, dotR, dotR);
            } else {
                QColor ring = theme_.card;
                ring.setAlpha(190);
                p.setPen(QPen(ring, 1.2));
                p.setBrush(theme_.textSecondary);
                p.drawEllipse(anchor, dotR, dotR);
            }

            // 3. Numbered circular vector badge
            if (isSel) {
                QColor halo = theme_.accent;
                halo.setAlpha(65);
                p.setPen(Qt::NoPen);
                p.setBrush(halo);
                p.drawEllipse(badge.adjusted(-2.5, -2.5, 2.5, 2.5));

                p.setPen(Qt::NoPen);
                p.setBrush(theme_.accent);
                p.drawEllipse(badge);
            } else if (isHov) {
                p.setPen(QPen(theme_.accent, 1.8));
                p.setBrush(theme_.hoverBg);
                p.drawEllipse(badge);
            } else {
                p.setPen(QPen(theme_.borderStrong, 1.25));
                p.setBrush(theme_.buttonBg);
                p.drawEllipse(badge);
            }

            QFont numFont = font();
            numFont.setBold(true);
            numFont.setPixelSize(std::clamp(static_cast<int>(std::round((badge.width() * 0.5) * 1.05)), 10, 13));
            p.setFont(numFont);
            p.setPen(isSel ? theme_.onAccent : theme_.text);
            p.drawText(badge, Qt::AlignCenter, QString::number(c.displayNumber));
        }
    }
}

void MouseCanvasWidget::mouseMoveEvent(QMouseEvent* event) {
    const int hit = hitTestButton(event->position());
    if (hit != hovered_) {
        hovered_ = hit;
        setCursor(hit >= 0 ? Qt::PointingHandCursor : Qt::ArrowCursor);
        update();
    }
}

void MouseCanvasWidget::mousePressEvent(QMouseEvent* event) {
    const int hit = hitTestButton(event->position());
    if (hit >= 0) {
        setSelectedButton(hit);
        emit buttonClicked(hit, event->globalPosition().toPoint(), true);
    }
}

ButtonsPage::ButtonsPage(QWidget* parent) : QWidget(parent) {
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    outer->addWidget(scroll);

    auto* container = new QWidget(scroll);
    scroll->setWidget(container);

    contentLay_ = new QBoxLayout(QBoxLayout::LeftToRight, container);
    contentLay_->setContentsMargins(14, 14, 14, 14);
    contentLay_->setSpacing(14);

    // Left: Mouse diagram card
    leftCard_ = new QFrame(container);
    leftCard_->setObjectName("Card");
    auto* leftLay = new QVBoxLayout(leftCard_);
    hintLbl_ = new QLabel(leftCard_);
    hintLbl_->setObjectName("SubtleNote");
    hintLbl_->setAlignment(Qt::AlignCenter);
    hintLbl_->setWordWrap(true);
    canvas_ = new MouseCanvasWidget(leftCard_);
    connect(canvas_, &MouseCanvasWidget::buttonClicked, this, [this](int idx, const QPoint& gpos, bool openMenu) {
        if (openMenu) openAssignMenu(idx, gpos);
    });
    leftLay->addWidget(canvas_, 1);
    leftLay->addWidget(hintLbl_);
    contentLay_->addWidget(leftCard_, 4);

    // Right: 9 button assignment rows
    auto* rightCard = new QFrame(container);
    rightCard->setObjectName("Card");
    auto* rightLay = new QVBoxLayout(rightCard);
    rightLay->setSpacing(6);

    titleLbl_ = new QLabel(rightCard);
    titleLbl_->setObjectName("SectionTitle");
    rightLay->addWidget(titleLbl_);

    for (int i = 0; i < kButtonCount; ++i) {
        auto* row = new QHBoxLayout();
        row->setSpacing(8);

        auto* btn = new QPushButton(rightCard);
        btn->setObjectName("AssignButton");
        btn->setMinimumHeight(34);
        btn->setMinimumWidth(0);
        btn->setCursor(Qt::PointingHandCursor);
        connect(btn, &QPushButton::clicked, this, [this, i, btn]() {
            canvas_->setSelectedButton(i);
            openAssignMenu(i, btn->mapToGlobal(QPoint(btn->width() / 2, btn->height())));
        });
        rowBtns_[i] = btn;
        row->addWidget(btn, 1);
        rightLay->addLayout(row);
    }
    rightLay->addStretch();
    contentLay_->addWidget(rightCard, 5);

    setLanguage(true);
}

void ButtonsPage::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    if (!contentLay_ || !leftCard_) return;
    bool vertical = width() < 640;
    contentLay_->setDirection(vertical ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
    leftCard_->setMinimumHeight(vertical ? 230 : 0);
}

void ButtonsPage::loadProfile(const Profile& profile, const std::vector<MacroDef>& macros, bool turkish) {
    profile_ = profile;
    macros_ = macros;
    tr_ = turkish;
    refreshLabels();
}

void ButtonsPage::setLanguage(bool turkish) {
    tr_ = turkish;
    titleLbl_->setText(trText(tr_, "Tuş Atamaları", "Button Assignments"));
    hintLbl_->setText(trText(tr_,
        "Fare üzerindeki numaralara veya sağdaki listeye tıklayarak işlev atayın.",
        "Click a numbered marker on the mouse or an item on the right to assign a function."));
    refreshLabels();
}

void ButtonsPage::setTheme(const ThemeColors& theme) {
    if (canvas_) canvas_->setTheme(theme);
}

void ButtonsPage::setBluetoothMode(bool bluetooth, int btMaxPollingHz) {
    btMaxPollingHz = (btMaxPollingHz >= 250) ? 250 : 125;
    if (bluetoothMode_ == bluetooth && btMaxPollingHz_ == btMaxPollingHz) return;
    bluetoothMode_ = bluetooth;
    btMaxPollingHz_ = btMaxPollingHz;
    refreshLabels();
}

void ButtonsPage::refreshLabels() {
    for (int i = 0; i < kButtonCount; ++i) {
        if (!rowBtns_[i]) continue;
        QString macroName;
        if (profile_.keys[i][0] == 0x90) {
            if (auto it = std::find_if(macros_.begin(), macros_.end(), [&](const MacroDef& m) { return m.id == profile_.keyMacroIds[i]; });
                it != macros_.end()) {
                macroName = it->name;
            } else if (!profile_.keyMacros[i].name.isEmpty()) {
                macroName = profile_.keyMacros[i].name;
            }
        }
        QString desc = describeKeyCode(profile_.keys[i], tr_, macroName, profile_.keyUrls[i]);
        rowBtns_[i]->setText(QString("%1 → %2").arg(buttonSlotName(i, tr_), desc));

        const bool isUnsupportedOverBt = bluetoothMode_ && btMaxPollingHz_ <= 125 &&
            profile_.keys[i] == KeyCode{0x50, 0x00, 0x00};
        rowBtns_[i]->setToolTip(isUnsupportedOverBt
            ? trText(tr_,
                "Bu atama 125 Hz Bluetooth modunda etkin değildir (2.4G veya USB gerekir).",
                "This assignment is inactive in 125 Hz Bluetooth mode (requires 2.4G or USB).")
            : QString());
    }
}

bool ButtonsPage::hasAtLeastOneLeftClick(int replaceIdx, const KeyCode& candidate) const {
    constexpr KeyCode leftClick{0x10, 0x01, 0x00};
    for (int i = 0; i < kButtonCount; ++i) {
        const KeyCode& kc = (i == replaceIdx) ? candidate : profile_.keys[i];
        if (kc == leftClick) return true;
    }
    return false;
}

void ButtonsPage::openAssignMenu(int btnIndex, const QPoint& globalPos) {
    QMenu menu(this);
    menu.setToolTipsVisible(true);

    auto* catMouse   = menu.addMenu(trText(tr_, "Fare İşlevleri", "Mouse Functions"));
    auto* catDpi     = menu.addMenu(trText(tr_, "DPI Ayarları", "DPI Functions"));
    auto* catMedia   = menu.addMenu(trText(tr_, "Multimedya", "Multimedia"));
    auto* catOffice  = menu.addMenu(trText(tr_, "Ofis Kısayolları", "Office Shortcuts"));
    auto* catWindow  = menu.addMenu(trText(tr_, "Pencere Yönetimi", "Window Management"));
    auto* catSpecial = menu.addMenu(trText(tr_, "Özel İşlevler", "Special Functions"));
    catSpecial->setToolTipsVisible(true);

    auto applyCode = [this, btnIndex](const KeyCode& kc, const QString& url = {}, int macroId = 0, const MacroDef* macroDef = nullptr) {
        if (!hasAtLeastOneLeftClick(btnIndex, kc)) {
            emit warningMessage(trText(tr_,
                "En az bir tuş 'Sol Tık' olarak atanmış olmalıdır!",
                "At least one button must remain assigned to Left Click!"));
            return;
        }
        profile_.keys[btnIndex] = kc;
        profile_.keyNames[btnIndex] = describeKeyCode(kc, false, macroDef ? macroDef->name : QString(), url);
        profile_.keyUrls[btnIndex] = url;
        profile_.keyMacroIds[btnIndex] = macroId;
        if (macroDef) {
            profile_.keyMacros[btnIndex] = *macroDef;
        } else {
            profile_.keyMacros[btnIndex] = MacroDef{};
        }
        refreshLabels();
        emit profileModified(profile_);
    };

    for (const auto& preset : allKeyPresets()) {
        QMenu* target = catMouse;
        if (preset.category == "dpi") target = catDpi;
        else if (preset.category == "multimedia") target = catMedia;
        else if (preset.category == "office") target = catOffice;
        else if (preset.category == "window") target = catWindow;
        else if (preset.category == "special") target = catSpecial;

        QAction* act = target->addAction(tr_ ? preset.labelTr : preset.labelEn);
        if (bluetoothMode_ && btMaxPollingHz_ <= 125 && preset.id == "switch_polling") {
            act->setEnabled(false);
            act->setToolTip(trText(tr_,
                "125 Hz Bluetooth modunda desteklenmiyor (2.4G veya USB gerekir)",
                "Not supported in 125 Hz Bluetooth mode (requires 2.4G or USB)"));
        }
        connect(act, &QAction::triggered, this, [applyCode, code = preset.code]() {
            applyCode(code);
        });
    }

    // DPI Lock submenu
    QAction* actDpiLock = catDpi->addAction(trText(tr_, "Özel DPI Kilidi...", "Custom DPI Lock..."));
    connect(actDpiLock, &QAction::triggered, this, [this, btnIndex, applyCode]() {
        DpiLockDialog dlg(tr_, profile_.dpi, profile_.keys[btnIndex], this);
        if (dlg.exec() == QDialog::Accepted) applyCode(dlg.resultCode());
    });

    menu.addSeparator();

    QAction* actFire = menu.addAction(trText(tr_, "Ateş Tuşu...", "Fire Key..."));
    connect(actFire, &QAction::triggered, this, [this, btnIndex, applyCode]() {
        FireKeyDialog dlg(tr_, profile_.keys[btnIndex], this);
        if (dlg.exec() == QDialog::Accepted) applyCode(dlg.resultCode());
    });

    QAction* actCombo = menu.addAction(trText(tr_, "Tuş / Kombinasyon...", "Key / Combination..."));
    connect(actCombo, &QAction::triggered, this, [this, btnIndex, applyCode]() {
        KeyComboDialog dlg(tr_, profile_.keys[btnIndex], this);
        if (dlg.exec() == QDialog::Accepted) applyCode(dlg.resultCode());
    });

    QAction* actMacro = menu.addAction(trText(tr_, "Makro Ata...", "Assign Macro..."));
    actMacro->setEnabled(!macros_.empty());
    connect(actMacro, &QAction::triggered, this, [this, btnIndex, applyCode]() {
        MacroAssignDialog dlg(tr_, macros_, profile_.keys[btnIndex], profile_.keyMacroIds[btnIndex], this);
        if (dlg.exec() == QDialog::Accepted) {
            int mid = dlg.selectedMacroId();
            const MacroDef* found = nullptr;
            for (const auto& m : macros_) {
                if (m.id == mid) { found = &m; break; }
            }
            if (found) {
                uint8_t slot = static_cast<uint8_t>((btnIndex + 1) & 0x0F);
                uint8_t b1 = static_cast<uint8_t>(((dlg.loopType() & 0x0F) << 4) | slot);
                KeyCode kc{0x90, b1, dlg.loopCount()};
                applyCode(kc, {}, mid, found);
            }
        }
    });

    QAction* actRunApp = menu.addAction(trText(tr_, "Uygulama Çalıştır...", "Run Application..."));
    connect(actRunApp, &QAction::triggered, this, [this, btnIndex, applyCode]() {
        RunAppDialog dlg(tr_, profile_.keyUrls[btnIndex], this);
        if (dlg.exec() == QDialog::Accepted && !dlg.url().isEmpty()) {
            applyCode({0x60, 0x05, 0x00}, dlg.url());
        }
    });

    menu.exec(globalPos);
}

} // namespace throne
