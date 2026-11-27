#include "MainWindow.h"
#include "ButtonsPage.h"
#include "DpiPage.h"
#include "I18n.h"
#include "MacroPage.h"
#include "PerformancePage.h"

#include <QActionGroup>
#include <QApplication>
#include <QCloseEvent>
#include <QFileDialog>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QHoverEvent>
#include <QInputDialog>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPixmap>
#include <QProcess>
#include <QResizeEvent>
#include <QStyle>
#include <QStyleHints>
#include <QVBoxLayout>
#include <QWindow>
#include <algorithm>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dwmapi.h>
#endif

namespace throne {

namespace {

QString appIconPath() {
#ifdef Q_OS_WIN
    return QStringLiteral(":/assets/windows/throne-m1.ico");
#else
    return QStringLiteral(":/assets/throne-m1.png");
#endif
}

} // namespace

MainWindow::MainWindow(bool startMinimized, QWidget* parent) : QMainWindow(parent) {
#ifdef Q_OS_WIN
    // Keep the standard native frame (title bar, system menu, snap layouts).
    customFrame_ = false;
#else
    customFrame_ = true;
    setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
#endif
    setAttribute(Qt::WA_Hover, true);

    store_.loadAll();
    tr_ = (store_.settings().language != "en");

    setupUi();
    applyTheme();
    setupTray();
    syncTrayVisibility(startMinimized);

    connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, this, [this](Qt::ColorScheme) {
        if (store_.settings().theme == "system") {
            applyTheme();
        }
    });

    connect(&device_, &Device::statusUpdated, this, &MainWindow::onDeviceStatus);
    connect(&device_, &Device::connectedChanged, this, [this](bool) {
        onDeviceStatus(device_.currentStatus());
    });
    connect(&device_, &Device::runAppTriggered, this, &MainWindow::onRunAppTriggered);
    connect(&device_, &Device::applyProgress, this, [this](int pct, const QString& step) {
        progressBar_->setVisible(true);
        progressBar_->setValue(pct);
        statusLbl_->setText(step);
    });
    connect(&device_, &Device::applyFinished, this, [this](bool ok, const QString& msg) {
        const bool wasFactoryReset = pendingFactoryReset_;
        pendingFactoryReset_ = false;
        const bool canWrite = device_.isConnected();
        applyBtn_->setEnabled(canWrite);
        if (actResetHw_) actResetHw_->setEnabled(canWrite);
        progressBar_->setVisible(false);
        if (ok) {
            if (wasFactoryReset) {
                const int idx = store_.settings().activeProfile;
                store_.profile(idx) = Profile::makeDefault(idx);
                store_.saveProfile(idx);
                loadActiveProfileIntoPages();
                updateLanguage();
                statusLbl_->setText(trText(tr_,
                    "Fare ve mevcut profil fabrika ayarlarına sıfırlandı.",
                    "Mouse and current profile reset to factory defaults."));
            } else {
                statusLbl_->setText(trText(tr_, "Ayarlar fareye başarıyla yazıldı.", "Settings applied to mouse."));
            }
        } else {
            statusLbl_->setText(msg);
            showWarning(this, tr_, "Throne Elite M1", msg);
        }
    });

    loadActiveProfileIntoPages();
    updateLanguage();
    onDeviceStatus(device_.currentStatus());
    device_.startMonitoring();
    updateResponsiveLayout();
    updateWindowStateIcons();

    qApp->installEventFilter(this);

    if (startMinimized && tray_ && tray_->isVisible()) {
        hide();
    } else {
        show();
    }
}

MainWindow::~MainWindow() {
    clearResizeCursor();
    qApp->removeEventFilter(this);
    if (tray_) tray_->hide();
    device_.stopMonitoring();
}

void MainWindow::setupUi() {
    setWindowTitle("Throne Elite M1 Control Center");
    setWindowIcon(QIcon(appIconPath()));
    setMinimumSize(560, 370);
    resize(1180, 740);

    centralFrame_ = new QFrame(this);
    centralFrame_->setObjectName("CentralFrame");
    centralFrame_->setMouseTracking(true);
    setCentralWidget(centralFrame_);

    auto* mainLay = new QVBoxLayout(centralFrame_);
    const int initMargin = customFrame_ ? 1 : 0;
    mainLay->setContentsMargins(initMargin, initMargin, initMargin, initMargin);
    mainLay->setSpacing(0);
    if (!customFrame_) {
        centralFrame_->setProperty("maximized", true);
    }

    // CSD Header Bar
    topBar_ = new QFrame(centralFrame_);
    topBar_->setObjectName("TopBar");
    topBar_->setFixedHeight(48);
    topBar_->setMouseTracking(true);
    topBar_->installEventFilter(this);
    auto* topLay = new QHBoxLayout(topBar_);
    topLay->setContentsMargins(14, 6, 10, 6);
    topLay->setSpacing(8);

    logoLbl_ = new QLabel(topBar_);
    logoLbl_->setMouseTracking(true);
    logoLbl_->installEventFilter(this);
    QPixmap logo(":/assets/logo.png");
    if (!logo.isNull()) {
        logoLbl_->setPixmap(logo.scaledToHeight(22, Qt::SmoothTransformation));
    } else {
        logoLbl_->setText("THRONE");
    }
    topLay->addWidget(logoLbl_);

    subtitleLbl_ = new QLabel("ELITE M1", topBar_);
    subtitleLbl_->setObjectName("BrandSubtitle");
    subtitleLbl_->setMouseTracking(true);
    subtitleLbl_->installEventFilter(this);
    topLay->addWidget(subtitleLbl_);

    topLay->addStretch(1);

    profileCombo_ = new QComboBox(topBar_);
    profileCombo_->setMinimumWidth(100);
    profileCombo_->setMaximumWidth(160);
    connect(profileCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int idx) {
        if (updatingTop_ || idx < 0) return;
        store_.settings().activeProfile = idx;
        store_.saveSettings();
        loadActiveProfileIntoPages();
        updateTrayMenu();
    });
    topLay->addWidget(profileCombo_);

    setupAppMenu();

    menuBtn_ = new QPushButton(topBar_);
    menuBtn_->setObjectName("HeaderMenuBtn");
    menuBtn_->setFixedSize(32, 32);
    menuBtn_->setIconSize(QSize(16, 16));
    menuBtn_->setMenu(appMenu_);
    menuBtn_->setCursor(Qt::PointingHandCursor);
    topLay->addWidget(menuBtn_);

    auto* divider = new QFrame(topBar_);
    divider->setObjectName("HeaderDivider");
    divider->setFixedSize(1, 18);
    topLay->addWidget(divider);

    minBtn_ = new QPushButton(topBar_);
    minBtn_->setObjectName("WinCtrlBtn");
    minBtn_->setFixedSize(30, 30);
    minBtn_->setIconSize(QSize(16, 16));
    connect(minBtn_, &QPushButton::clicked, this, &QWidget::showMinimized);
    topLay->addWidget(minBtn_);

    maxBtn_ = new QPushButton(topBar_);
    maxBtn_->setObjectName("WinCtrlBtn");
    maxBtn_->setFixedSize(30, 30);
    maxBtn_->setIconSize(QSize(16, 16));
    connect(maxBtn_, &QPushButton::clicked, this, [this]() {
        if (isMaximized()) showNormal();
        else showMaximized();
        updateWindowStateIcons();
    });
    topLay->addWidget(maxBtn_);

    closeBtn_ = new QPushButton(topBar_);
    closeBtn_->setObjectName("WinCloseBtn");
    closeBtn_->setFixedSize(30, 30);
    closeBtn_->setIconSize(QSize(16, 16));
    closeBtn_->installEventFilter(this);
    connect(closeBtn_, &QPushButton::clicked, this, &QWidget::close);
    topLay->addWidget(closeBtn_);

    // On Windows the native frame supplies minimize/maximize/close.
    divider->setVisible(customFrame_);
    minBtn_->setVisible(customFrame_);
    maxBtn_->setVisible(customFrame_);
    closeBtn_->setVisible(customFrame_);

    mainLay->addWidget(topBar_);

    // Body: Left sidebar + Page stack
    auto* body = new QHBoxLayout();
    body->setContentsMargins(0, 0, 0, 0);
    body->setSpacing(0);

    sidebarPanel_ = new QFrame(centralFrame_);
    sidebarPanel_->setObjectName("SidebarPanel");
    sidebarPanel_->setFixedWidth(216);
    sidebarPanel_->setMouseTracking(true);
    auto* sidebarLay = new QVBoxLayout(sidebarPanel_);
    sidebarLay->setContentsMargins(0, 0, 0, 0);
    sidebarLay->setSpacing(0);

    navList_ = new QListWidget(sidebarPanel_);
    navList_->setObjectName("Sidebar");
    sidebarLay->addWidget(navList_, 1);

    auto* statusWrap = new QWidget(sidebarPanel_);
    auto* statusWrapLay = new QVBoxLayout(statusWrap);
    statusWrapLay->setContentsMargins(8, 6, 8, 10);
    statusWrapLay->setSpacing(0);

    auto* statusCard = new QFrame(statusWrap);
    statusCard->setObjectName("SidebarStatusCard");
    auto* statusCardLay = new QVBoxLayout(statusCard);
    statusCardLay->setContentsMargins(9, 9, 9, 9);
    statusCardLay->setSpacing(7);

    auto* connRow = new QHBoxLayout();
    connRow->setSpacing(5);
    connDotLbl_ = new QLabel(statusCard);
    connDotLbl_->setFixedSize(12, 12);
    connDotLbl_->setAlignment(Qt::AlignCenter);
    connNameLbl_ = new QLabel(statusCard);
    connNameLbl_->setObjectName("StatusConnLabel");
    connRateLbl_ = new QLabel(statusCard);
    connRateLbl_->setObjectName("StatusRateLabel");
    connRateLbl_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    connRow->addWidget(connDotLbl_);
    connRow->addWidget(connNameLbl_);
    connRow->addStretch(1);
    connRow->addWidget(connRateLbl_);
    statusCardLay->addLayout(connRow);

    auto* batRow = new QHBoxLayout();
    batRow->setSpacing(7);
    batIconLbl_ = new QLabel(statusCard);
    batIconLbl_->setFixedSize(24, 13);
    batIconLbl_->setAlignment(Qt::AlignCenter);
    batBar_ = new QProgressBar(statusCard);
    batBar_->setObjectName("BatteryBar");
    batBar_->setRange(0, 100);
    batBar_->setTextVisible(false);
    batBar_->setFixedHeight(4);
    batTextLbl_ = new QLabel(statusCard);
    batTextLbl_->setObjectName("BatteryLabel");
    batTextLbl_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    batRow->addWidget(batIconLbl_);
    batRow->addWidget(batBar_, 1);
    batRow->addWidget(batTextLbl_);
    statusCardLay->addLayout(batRow);

    statusWrapLay->addWidget(statusCard);
    sidebarLay->addWidget(statusWrap);
    body->addWidget(sidebarPanel_);

    stack_ = new QStackedWidget(centralFrame_);
    buttonsPage_  = new ButtonsPage(stack_);
    dpiPage_      = new DpiPage(stack_);
    perfPage_     = new PerformancePage(stack_);
    macroPage_    = new MacroPage(stack_);

    stack_->addWidget(buttonsPage_);
    stack_->addWidget(dpiPage_);
    stack_->addWidget(perfPage_);
    stack_->addWidget(macroPage_);
    body->addWidget(stack_, 1);

    connect(navList_, &QListWidget::currentRowChanged, this, [this](int row) {
        if (row < 0) return;
        stack_->setCurrentIndex(row);
        int idx = store_.settings().activeProfile;
        const Profile& p = store_.profile(idx);
        auto st = device_.currentStatus();
        SensorInfo si = sensorInfoFromId(st.sensorId);
        if (row == 0) buttonsPage_->loadProfile(p, store_.macros(), tr_);
        else if (row == 1) dpiPage_->loadProfile(p, si, tr_);
        else if (row == 2) perfPage_->loadProfile(p, st.maxPollingTier, tr_);
    });
    mainLay->addLayout(body, 1);

    // Compact bottom action bar
    auto* botBar = new QFrame(centralFrame_);
    botBar->setObjectName("BottomBar");
    botBar->setFixedHeight(50);
    botBar->setMouseTracking(true);
    auto* botLay = new QHBoxLayout(botBar);
    botLay->setContentsMargins(14, 6, 14, 6);
    botLay->setSpacing(10);

    statusLbl_ = new QLabel(botBar);
    statusLbl_->setObjectName("SubtleNote");
    statusLbl_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    progressBar_ = new QProgressBar(botBar);
    progressBar_->setFixedWidth(180);
    progressBar_->setVisible(false);

    applyBtn_ = new QPushButton(botBar);
    applyBtn_->setObjectName("PrimaryButton");
    applyBtn_->setMinimumWidth(130);

    botLay->addWidget(statusLbl_, 1);
    botLay->addWidget(progressBar_);
    botLay->addWidget(applyBtn_);
    mainLay->addWidget(botBar);

    // Section-scoped page change wiring
    connect(buttonsPage_, &ButtonsPage::profileModified, this, [this](const Profile& updated) {
        int idx = store_.settings().activeProfile;
        store_.profile(idx).mergeButtonsFrom(updated);
        store_.saveProfile(idx);
    });
    connect(buttonsPage_, &ButtonsPage::warningMessage, this, [this](const QString& m) {
        showWarning(this, tr_, "Throne Elite M1", m);
    });
    connect(dpiPage_, &DpiPage::profileModified, this, [this](const Profile& updated) {
        int idx = store_.settings().activeProfile;
        store_.profile(idx).mergeDpiFrom(updated);
        store_.saveProfile(idx);
        buttonsPage_->loadProfile(store_.profile(idx), store_.macros(), tr_);
    });
    connect(perfPage_, &PerformancePage::profileModified, this, [this](const Profile& updated) {
        int idx = store_.settings().activeProfile;
        store_.profile(idx).mergePerformanceFrom(updated);
        store_.saveProfile(idx);
    });
    connect(macroPage_, &MacroPage::macrosModified, this, [this](const std::vector<MacroDef>& m) {
        store_.macros() = m;
        store_.saveMacros();
        int idx = store_.settings().activeProfile;
        for (int b = 0; b < kButtonCount; ++b) {
            if (store_.profile(idx).keys[b][0] == 0x90) {
                if (const auto* def = store_.findMacroById(store_.profile(idx).keyMacroIds[b])) {
                    store_.profile(idx).keyMacros[b] = *def;
                }
            }
        }
        store_.saveProfile(idx);
        buttonsPage_->loadProfile(store_.profile(idx), store_.macros(), tr_);
    });
    connect(macroPage_, &MacroPage::warningMessage, this, [this](const QString& m) {
        showWarning(this, tr_, "Throne Elite M1", m);
    });
    connect(macroPage_, &MacroPage::statusMessage, this, [this](const QString& m) {
        statusLbl_->setText(m);
    });

    connect(applyBtn_, &QPushButton::clicked, this, &MainWindow::onApplyToMouse);
}

void MainWindow::setupAppMenu() {
    appMenu_ = new QMenu(this);

    profileMenu_ = appMenu_->addMenu(QString());

    actRenameProf_ = profileMenu_->addAction(QString());
    connect(actRenameProf_, &QAction::triggered, this, [this]() {
        int idx = store_.settings().activeProfile;
        bool ok = false;
        QString name = askTextInput(this, tr_,
                                    trText(tr_, "Profili Yeniden Adlandır", "Rename Profile"),
                                    trText(tr_, "Profil adı:", "Profile name:"),
                                    store_.profile(idx).name, &ok);
        if (ok && !name.trimmed().isEmpty()) {
            store_.profile(idx).name = name.trimmed();
            store_.saveProfile(idx);
            updateLanguage();
        }
    });

    actImportProf_ = profileMenu_->addAction(QString());
    connect(actImportProf_, &QAction::triggered, this, [this]() {
        QString path = QFileDialog::getOpenFileName(this, trText(tr_, "Profil İçe Aktar", "Import Profile"),
                                                    QString(), "Throne Profile (*.psf)");
        if (path.isEmpty()) return;
        Profile p;
        if (ProfileStore::loadPsf(path, p, device_.currentSensor())) {
            int idx = store_.settings().activeProfile;
            store_.profile(idx) = p;
            store_.saveProfile(idx);
            loadActiveProfileIntoPages();
            updateLanguage();
            statusLbl_->setText(trText(tr_, "Profil içe aktarıldı.", "Profile imported."));
        }
    });

    actExportProf_ = profileMenu_->addAction(QString());
    connect(actExportProf_, &QAction::triggered, this, [this]() {
        int idx = store_.settings().activeProfile;
        QString path = QFileDialog::getSaveFileName(this, trText(tr_, "Profili Dışa Aktar", "Export Profile"),
                                                    store_.profile(idx).name + ".psf", "Throne Profile (*.psf)");
        if (path.isEmpty()) return;
        if (ProfileStore::savePsf(path, store_.profile(idx), device_.currentSensor())) {
            statusLbl_->setText(trText(tr_, "Profil dışa aktarıldı.", "Profile exported."));
        }
    });

    profileMenu_->addSeparator();

    actResetProf_ = profileMenu_->addAction(QString());
    connect(actResetProf_, &QAction::triggered, this, [this]() {
        int idx = store_.settings().activeProfile;
        if (askConfirm(this, tr_, "Throne Elite M1",
                       trText(tr_, "Mevcut profil varsayılanlara sıfırlansın mı?",
                                   "Restore current profile to defaults?"), true)) {
            store_.profile(idx) = Profile::makeDefault(idx);
            store_.saveProfile(idx);
            loadActiveProfileIntoPages();
            updateLanguage();
        }
    });

    themeMenu_ = appMenu_->addMenu(QString());
    auto* themeGroup = new QActionGroup(themeMenu_);
    themeGroup->setExclusive(true);
    actThemeSystem_ = themeMenu_->addAction(QString());
    actThemeSystem_->setCheckable(true);
    actThemeSystem_->setData("system");
    actThemeDark_ = themeMenu_->addAction(QString());
    actThemeDark_->setCheckable(true);
    actThemeDark_->setData("throne-dark");
    themeGroup->addAction(actThemeSystem_);
    themeGroup->addAction(actThemeDark_);
    if (store_.settings().theme == "throne-dark") actThemeDark_->setChecked(true);
    else actThemeSystem_->setChecked(true);
    connect(themeGroup, &QActionGroup::triggered, this, [this](QAction* act) {
        store_.settings().theme = act->data().toString();
        store_.saveSettings();
        applyTheme();
    });

    langMenu_ = appMenu_->addMenu(QString());
    auto* langGroup = new QActionGroup(langMenu_);
    langGroup->setExclusive(true);
    actLangTr_ = langMenu_->addAction("Türkçe");
    actLangTr_->setCheckable(true);
    actLangEn_ = langMenu_->addAction("English");
    actLangEn_->setCheckable(true);
    langGroup->addAction(actLangTr_);
    langGroup->addAction(actLangEn_);
    (tr_ ? actLangTr_ : actLangEn_)->setChecked(true);
    connect(langGroup, &QActionGroup::triggered, this, [this](QAction* act) {
        bool wantTr = (act == actLangTr_);
        if (wantTr == tr_) return;
        tr_ = wantTr;
        store_.settings().language = tr_ ? "tr" : "en";
        store_.saveSettings();
        updateLanguage();
    });

    appMenu_->addSeparator();

    actTray_ = appMenu_->addAction(QString());
    actTray_->setCheckable(true);
    actTray_->setChecked(store_.settings().minimizeToTray);
    connect(actTray_, &QAction::toggled, this, [this](bool on) {
        store_.settings().minimizeToTray = on;
        store_.saveSettings();
        syncTrayVisibility();
    });

    appMenu_->addSeparator();

    actResetHw_ = appMenu_->addAction(QString());
    connect(actResetHw_, &QAction::triggered, this, &MainWindow::onFactoryReset);

    appMenu_->addSeparator();

    actQuit_ = appMenu_->addAction(QString());
    connect(actQuit_, &QAction::triggered, this, [this]() {
        reallyQuit_ = true;
        if (tray_) tray_->hide();
        device_.stopMonitoring();
        qApp->quit();
    });
}

void MainWindow::bringToFront() {
    if (isMinimized()) showNormal();
    else show();
    raise();
    activateWindow();
    updateWindowStateIcons();
}

void MainWindow::setupTray() {
    if (!QSystemTrayIcon::isSystemTrayAvailable()) return;
    tray_ = new QSystemTrayIcon(QIcon(appIconPath()), this);
    trayMenu_ = new QMenu(this);
    tray_->setContextMenu(trayMenu_);
    connect(tray_, &QSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::Trigger || reason == QSystemTrayIcon::DoubleClick) {
            if (isVisible()) hide();
            else bringToFront();
        }
    });
    updateTrayMenu();
}

void MainWindow::syncTrayVisibility(bool forceShow) {
    if (!tray_) return;
    if (forceShow || store_.settings().minimizeToTray) {
        tray_->show();
    } else {
        tray_->hide();
    }
}

void MainWindow::updateTrayMenu() {
    if (!trayMenu_) return;
    trayMenu_->clear();
    QAction* showAct = trayMenu_->addAction(trText(tr_, "Pencereyi Göster", "Show Window"));
    connect(showAct, &QAction::triggered, this, &MainWindow::bringToFront);
    trayMenu_->addSeparator();
    for (int i = 0; i < kProfileCount; ++i) {
        QAction* pa = trayMenu_->addAction(store_.profile(i).name);
        pa->setCheckable(true);
        pa->setChecked(store_.settings().activeProfile == i);
        connect(pa, &QAction::triggered, this, [this, i]() {
            profileCombo_->setCurrentIndex(i);
            onApplyToMouse();
        });
    }
    trayMenu_->addSeparator();
    QAction* quitAct = trayMenu_->addAction(trText(tr_, "Çıkış", "Quit"));
    connect(quitAct, &QAction::triggered, this, [this]() {
        reallyQuit_ = true;
        if (tray_) tray_->hide();
        device_.stopMonitoring();
        qApp->quit();
    });
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (!reallyQuit_ && actTray_ && actTray_->isChecked() && tray_ && tray_->isVisible()) {
        hide();
        event->ignore();
        return;
    }
    reallyQuit_ = true;
    clearResizeCursor();
    if (tray_) tray_->hide();
    device_.stopMonitoring();
    event->accept();
    qApp->quit();
}

void MainWindow::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    updateResponsiveLayout();
}

void MainWindow::changeEvent(QEvent* event) {
    QMainWindow::changeEvent(event);
    if (event->type() == QEvent::WindowStateChange) {
        updateWindowStateIcons();
    } else if (event->type() == QEvent::ApplicationPaletteChange || event->type() == QEvent::ThemeChange) {
        if (!applyingTheme_ && store_.settings().theme == "system") {
            applyTheme();
        }
    }
}

void MainWindow::updateResponsiveLayout() {
    if (!sidebarPanel_ || !subtitleLbl_ || !progressBar_) return;
    bool compactSidebar = width() < 900;
    int targetSidebarW = compactSidebar ? 182 : 216;
    if (sidebarPanel_->width() != targetSidebarW) {
        sidebarPanel_->setFixedWidth(targetSidebarW);
    }
    subtitleLbl_->setVisible(width() >= 660);
    progressBar_->setFixedWidth(width() < 700 ? 110 : 180);
}

void MainWindow::updateWindowStateIcons() {
    bool maxed = isMaximized();
    if (customFrame_ && maxBtn_) {
        QColor icCol = currentTheme_.textSecondary.isValid() ? currentTheme_.textSecondary : QColor("#B8BEC9");
        maxBtn_->setIcon(makeMaximizeIcon(maxed, icCol));
        maxBtn_->setToolTip(maxed
            ? trText(tr_, "Önceki Boyut", "Restore")
            : trText(tr_, "Ekranı Kapla", "Maximize"));
    }
    if (centralFrame_ && centralFrame_->layout()) {
        const bool borderless = maxed || !customFrame_;
        const int m = borderless ? 0 : 1;
        centralFrame_->layout()->setContentsMargins(m, m, m, m);
        centralFrame_->setProperty("maximized", borderless);
        centralFrame_->style()->unpolish(centralFrame_);
        centralFrame_->style()->polish(centralFrame_);
    }
}

Qt::Edges MainWindow::hitTestResizeEdges(const QPoint& pos) const {
    if (isMaximized()) return {};
    constexpr int kBorder = 6;
    Qt::Edges edges;
    if (pos.x() <= kBorder) edges |= Qt::LeftEdge;
    else if (pos.x() >= width() - kBorder) edges |= Qt::RightEdge;
    if (pos.y() <= kBorder) edges |= Qt::TopEdge;
    else if (pos.y() >= height() - kBorder) edges |= Qt::BottomEdge;
    return edges;
}

void MainWindow::setResizeCursor(Qt::Edges edges) {
    if (edges == 0) {
        clearResizeCursor();
        return;
    }
    Qt::CursorShape shape = Qt::ArrowCursor;
    if (edges == (Qt::LeftEdge | Qt::TopEdge) || edges == (Qt::RightEdge | Qt::BottomEdge)) {
        shape = Qt::SizeFDiagCursor;
    } else if (edges == (Qt::RightEdge | Qt::TopEdge) || edges == (Qt::LeftEdge | Qt::BottomEdge)) {
        shape = Qt::SizeBDiagCursor;
    } else if (edges & (Qt::LeftEdge | Qt::RightEdge)) {
        shape = Qt::SizeHorCursor;
    } else if (edges & (Qt::TopEdge | Qt::BottomEdge)) {
        shape = Qt::SizeVerCursor;
    }
    if (resizeCursorActive_) {
        QApplication::changeOverrideCursor(QCursor(shape));
    } else {
        QApplication::setOverrideCursor(QCursor(shape));
        resizeCursorActive_ = true;
    }
}

void MainWindow::clearResizeCursor() {
    if (resizeCursorActive_) {
        QApplication::restoreOverrideCursor();
        resizeCursorActive_ = false;
    }
}

bool MainWindow::eventFilter(QObject* watched, QEvent* event) {
    // Keep close button X crisp white when hovered over #E53935 red background
    if (watched == closeBtn_) {
        if (event->type() == QEvent::Enter) {
            closeBtn_->setIcon(makeCloseIcon(QColor("#FFFFFF")));
        } else if (event->type() == QEvent::Leave) {
            QColor col = currentTheme_.text.isValid() ? currentTheme_.text : QColor("#D0D5DF");
            closeBtn_->setIcon(makeCloseIcon(col));
        }
    }

    // 1. Header bar drag-to-move & double-click maximize (custom frame only)
    if (customFrame_ && (watched == topBar_ || watched == logoLbl_ || watched == subtitleLbl_)) {
        if (event->type() == QEvent::MouseButtonDblClick) {
            auto* me = static_cast<QMouseEvent*>(event);
            if (me->button() == Qt::LeftButton) {
                if (isMaximized()) showNormal();
                else showMaximized();
                updateWindowStateIcons();
                return true;
            }
        }
        if (event->type() == QEvent::MouseButtonPress) {
            auto* me = static_cast<QMouseEvent*>(event);
            if (me->button() == Qt::LeftButton) {
                QPoint winPos = mapFromGlobal(me->globalPosition().toPoint());
                Qt::Edges edges = hitTestResizeEdges(winPos);
                clearResizeCursor();
                if (edges != 0) {
                    if (QWindow* wh = windowHandle()) wh->startSystemResize(edges);
                } else {
                    if (QWindow* wh = windowHandle()) wh->startSystemMove();
                }
                return true;
            }
        }
    }

    // 2. Frameless 8-edge resize on main window only (never touch dialogs or menus)
    if (customFrame_ && qApp->activePopupWidget() == nullptr && watched && watched->isWidgetType()) {
        auto* w = static_cast<QWidget*>(watched);
        if (w->window() == this) {
            const auto t = event->type();
            if (t == QEvent::MouseMove || t == QEvent::HoverMove) {
                QPoint globalPos = (t == QEvent::MouseMove)
                    ? static_cast<QMouseEvent*>(event)->globalPosition().toPoint()
                    : mapToGlobal(static_cast<QHoverEvent*>(event)->position().toPoint());
                QPoint winPos = mapFromGlobal(globalPos);
                Qt::Edges edges = hitTestResizeEdges(winPos);
                if (edges != 0) setResizeCursor(edges);
                else clearResizeCursor();
            } else if (t == QEvent::Leave && w == this) {
                clearResizeCursor();
            } else if (t == QEvent::MouseButtonPress) {
                auto* me = static_cast<QMouseEvent*>(event);
                if (me->button() == Qt::LeftButton) {
                    QPoint winPos = mapFromGlobal(me->globalPosition().toPoint());
                    Qt::Edges edges = hitTestResizeEdges(winPos);
                    if (edges != 0) {
                        clearResizeCursor();
                        if (QWindow* wh = windowHandle()) wh->startSystemResize(edges);
                        return true;
                    }
                }
            }
        }
    }

    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::loadActiveProfileIntoPages() {
    int idx = store_.settings().activeProfile;
    const Profile& p = store_.profile(idx);
    auto st = device_.currentStatus();
    SensorInfo sensor = sensorInfoFromId(st.sensorId);
    const bool isBt = st.connected && (st.productId == 0x026D);

    buttonsPage_->setBluetoothMode(isBt, st.btMaxPollingHz);
    buttonsPage_->loadProfile(p, store_.macros(), tr_);
    dpiPage_->loadProfile(p, sensor, tr_);
    perfPage_->setBluetoothMode(isBt, st.btMaxPollingHz);
    perfPage_->loadProfile(p, st.maxPollingTier, tr_);
    macroPage_->loadMacros(store_.macros(), tr_);
}

void MainWindow::updateLanguage() {
    updatingTop_ = true;
    int curNav = std::clamp(navList_->currentRow(), 0, 3);
    navList_->clear();
    navList_->addItem(trText(tr_, "  Tuş Atama", "  Key Assignment"));
    navList_->addItem(trText(tr_, "  DPI Ayarları", "  DPI Settings"));
    navList_->addItem(trText(tr_, "  Performans", "  Performance"));
    navList_->addItem(trText(tr_, "  Makro Editörü", "  Macro Editor"));
    navList_->setCurrentRow(curNav);

    profileCombo_->clear();
    for (int i = 0; i < kProfileCount; ++i) {
        profileCombo_->addItem(store_.profile(i).name);
    }
    profileCombo_->setCurrentIndex(store_.settings().activeProfile);
    updatingTop_ = false;

    setWindowTitle(trText(tr_, "Throne Elite M1 Kontrol Merkezi", "Throne Elite M1 Control Center"));

    profileMenu_->setTitle(trText(tr_, "Profil", "Profile"));
    actRenameProf_->setText(trText(tr_, "Yeniden Adlandır...", "Rename..."));
    actImportProf_->setText(trText(tr_, "İçe Aktar...", "Import..."));
    actExportProf_->setText(trText(tr_, "Dışa Aktar...", "Export..."));
    actResetProf_->setText(trText(tr_, "Varsayılana Sıfırla", "Reset to Defaults"));

    themeMenu_->setTitle(trText(tr_, "Tema", "Theme"));
    actThemeSystem_->setText(trText(tr_, "Sistem Teması", "System Theme"));
    actThemeDark_->setText(trText(tr_, "Throne Koyu", "Throne Dark"));

    langMenu_->setTitle(trText(tr_, "Dil", "Language"));
    actLangTr_->setChecked(tr_);
    actLangEn_->setChecked(!tr_);

    actTray_->setText(trText(tr_, "Kapatınca Tepsiye Küçült", "Minimize to Tray on Close"));
    actResetHw_->setText(trText(tr_, "Fabrika Ayarlarına Sıfırla...", "Reset to Factory Defaults..."));
    actQuit_->setText(trText(tr_, "Çıkış", "Quit"));

    menuBtn_->setToolTip(trText(tr_, "Menü", "Menu"));
    minBtn_->setToolTip(trText(tr_, "Küçült", "Minimize"));
    closeBtn_->setToolTip(trText(tr_, "Kapat", "Close"));
    updateWindowStateIcons();

    applyBtn_->setText(trText(tr_, "Fareye Uygula", "Apply to Mouse"));

    buttonsPage_->setLanguage(tr_);
    dpiPage_->setLanguage(tr_);
    perfPage_->setLanguage(tr_);
    macroPage_->setLanguage(tr_);
    onDeviceStatus(device_.currentStatus());
    updateTrayMenu();
}

void MainWindow::onDeviceStatus(const DeviceStatus& st) {
    const bool isBt = st.connected && (st.productId == 0x026D);
    buttonsPage_->setBluetoothMode(isBt, st.btMaxPollingHz);
    perfPage_->setBluetoothMode(isBt, st.btMaxPollingHz);

    QString connName;
    if (st.productId == 0x026E || st.connectionType.contains("USB", Qt::CaseInsensitive)) {
        connName = trText(tr_, "USB Kablolu", "USB Wired");
    } else if (st.productId == 0x026D || st.connectionType.contains("Bluetooth", Qt::CaseInsensitive)) {
        connName = "Bluetooth";
    } else {
        connName = trText(tr_, "2.4G Kablosuz", "2.4G Wireless");
    }

    auto setBatUi = [&](bool hasBat, int pct, int charging, const QString& text, const QString& tip, bool showBar) {
        const int clamped = std::clamp(pct, 0, 100);
        batIconLbl_->setPixmap(makeBatteryPixmap(clamped, hasBat, charging, currentTheme_));
        batIconLbl_->setToolTip(tip);
        batTextLbl_->setText(text);
        batTextLbl_->setToolTip(tip);
        batTextLbl_->setAlignment((showBar ? Qt::AlignRight : Qt::AlignLeft) | Qt::AlignVCenter);
        batBar_->setVisible(showBar);
        batBar_->setValue(hasBat ? clamped : 0);
        batBar_->setProperty("low", hasBat && charging == 0 && clamped <= 20);
        batBar_->style()->unpolish(batBar_);
        batBar_->style()->polish(batBar_);
    };

    if (!st.connected) {
        connDotLbl_->setPixmap(makeStatusDotPixmap(currentTheme_.offlineFg));
        connNameLbl_->setText(trText(tr_, "Bağlı Değil", "Disconnected"));
        connRateLbl_->clear();
        connRateLbl_->setVisible(false);
        setBatUi(false, 0, 0, "--%", QString(), true);
        dpiPage_->setLiveActiveStage(-1);
    } else if (!st.online) {
        connDotLbl_->setPixmap(makeStatusDotPixmap(currentTheme_.sleepFg));
        connNameLbl_->setText(trText(tr_, "Uykuda", "Sleeping"));
        connRateLbl_->clear();
        connRateLbl_->setVisible(false);
        setBatUi(false, 0, 0, "--%", QString(), true);
        dpiPage_->setLiveActiveStage(-1);
    } else {
        SensorInfo si = sensorInfoFromId(st.sensorId);
        connDotLbl_->setPixmap(makeStatusDotPixmap(currentTheme_.onlineFg));
        connNameLbl_->setText(connName);
        if (st.pollingRateHz > 0) {
            connRateLbl_->setText(QString("%1 Hz").arg(st.pollingRateHz));
            connRateLbl_->setVisible(true);
        } else {
            connRateLbl_->clear();
            connRateLbl_->setVisible(false);
        }

        if (!st.hasReport04 && !st.hasBattery) {
            setBatUi(false, 0, 0, "--%", QString(), true);
        } else if (st.chargingState == 1) {
            const QString tip = trText(tr_,
                "USB üzerinden şarj oluyor (tam dolduğunda %100 gösterilir)",
                "Charging over USB (shows 100% when fully charged)");
            setBatUi(true, 0, 1, trText(tr_, "Şarj oluyor", "Charging"), tip, false);
        } else if (st.chargingState == 2) {
            setBatUi(true, 100, 2, "100%", trText(tr_, "Tam şarj", "Fully charged"), true);
        } else {
            const int pct = std::clamp(st.batteryPercent, 0, 100);
            setBatUi(true, pct, 0, QString("%1%").arg(pct), QString(), true);
        }

        dpiPage_->setLiveActiveStage(st.hasReport04 ? st.activeDpiStage : -1);
        if (st.sensorId != lastSensorId_ || st.maxPollingTier != lastMaxPollingTier_) {
            lastSensorId_ = st.sensorId;
            lastMaxPollingTier_ = st.maxPollingTier;
            const Profile& p = store_.profile(store_.settings().activeProfile);
            dpiPage_->loadProfile(p, si, tr_);
            perfPage_->loadProfile(p, st.maxPollingTier, tr_);
        }
    }

    bool canWrite = st.connected;
    applyBtn_->setEnabled(canWrite);
    if (actResetHw_) actResetHw_->setEnabled(canWrite);
}

void MainWindow::onRunAppTriggered(int buttonIndex) {
    if (buttonIndex < 0 || buttonIndex >= kButtonCount) return;
    const Profile& p = store_.profile(store_.settings().activeProfile);
    QString cmd = p.keyUrls[buttonIndex].trimmed();
    if (!cmd.isEmpty()) {
#ifdef Q_OS_WIN
        QProcess::startDetached("cmd.exe", {"/c", cmd});
#else
        QProcess::startDetached("/bin/sh", {"-c", cmd});
#endif
        statusLbl_->setText(QString("%1: %2").arg(trText(tr_, "Çalıştırıldı", "Launched"), cmd));
    }
}

void MainWindow::onApplyToMouse() {
    if (!device_.isConnected()) {
        showWarning(this, tr_, "Throne Elite M1", trText(tr_, "Cihaz bağlı değil!", "Device not connected!"));
        return;
    }
    int idx = store_.settings().activeProfile;
    Profile p = store_.profile(idx);
    for (int i = 0; i < kButtonCount; ++i) {
        if (p.keys[i][0] == 0x90) {
            if (const auto* def = store_.findMacroById(p.keyMacroIds[i])) {
                p.keyMacros[i] = *def;
                uint8_t slot = static_cast<uint8_t>((i + 1) & 0x0F);
                p.keys[i][1] = static_cast<uint8_t>(((def->loopType & 0x0F) << 4) | slot);
                p.keys[i][2] = def->loopCount;
            }
        }
    }
    pendingFactoryReset_ = false;
    applyBtn_->setEnabled(false);
    if (actResetHw_) actResetHw_->setEnabled(false);
    device_.applyProfileAsync(p, tr_);
}

void MainWindow::onFactoryReset() {
    if (!device_.isConnected()) return;
    if (!askConfirm(this, tr_, "Throne Elite M1",
                    trText(tr_, "Fare belleği ve mevcut profil fabrika ayarlarına sıfırlansın mı?",
                                "Reset mouse onboard memory and current profile to factory defaults?"), true)) {
        return;
    }
    pendingFactoryReset_ = true;
    applyBtn_->setEnabled(false);
    if (actResetHw_) actResetHw_->setEnabled(false);
    device_.resetFactoryAsync(tr_);
}

void MainWindow::applyTheme() {
    if (applyingTheme_) return;
    applyingTheme_ = true;

    const QString& mode = store_.settings().theme;
    currentTheme_ = resolveThemeColors(mode, QApplication::palette());
    setStyleSheet(buildStyleSheet(currentTheme_, mode == "system"));

    if (logoLbl_) {
        QPixmap logo(":/assets/logo.png");
        if (!logo.isNull()) {
            logoLbl_->setPixmap(tintPixmap(logo.scaledToHeight(22, Qt::SmoothTransformation), currentTheme_.text));
        }
    }
    if (menuBtn_)  menuBtn_->setIcon(makeHamburgerIcon(currentTheme_.textSecondary));
    if (minBtn_)   minBtn_->setIcon(makeMinimizeIcon(currentTheme_.textSecondary));
    if (closeBtn_) closeBtn_->setIcon(makeCloseIcon(currentTheme_.text));
    if (buttonsPage_) buttonsPage_->setTheme(currentTheme_);
    updateWindowStateIcons();
    if (connNameLbl_) onDeviceStatus(device_.currentStatus());

#ifdef Q_OS_WIN
    // Keep the native title bar in sync with the selected theme.
    if (HWND hwnd = reinterpret_cast<HWND>(winId())) {
        const BOOL dark = currentTheme_.isDark ? TRUE : FALSE;
        DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark)); // Win10 20H1+/Win11
        DwmSetWindowAttribute(hwnd, 19, &dark, sizeof(dark)); // Win10 1809/1909

        auto toColorRef = [](const QColor& col) -> COLORREF {
            return static_cast<COLORREF>(col.red())
                 | (static_cast<COLORREF>(col.green()) << 8)
                 | (static_cast<COLORREF>(col.blue()) << 16);
        };
        const COLORREF captionCol = toColorRef(currentTheme_.topBar);
        const COLORREF textCol = toColorRef(currentTheme_.text);
        DwmSetWindowAttribute(hwnd, 35, &captionCol, sizeof(captionCol)); // Win11 DWMWA_CAPTION_COLOR
        DwmSetWindowAttribute(hwnd, 36, &textCol, sizeof(textCol));       // Win11 DWMWA_TEXT_COLOR
    }
#endif

    applyingTheme_ = false;
}

} // namespace throne
