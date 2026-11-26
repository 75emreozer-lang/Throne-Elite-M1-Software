#pragma once

#include "core/Device.h"
#include "core/ProfileStore.h"
#include "Theme.h"

#include <QAction>
#include <QComboBox>
#include <QFrame>
#include <QLabel>
#include <QListWidget>
#include <QMainWindow>
#include <QProgressBar>
#include <QPushButton>
#include <QStackedWidget>
#include <QSystemTrayIcon>

namespace throne {

class ButtonsPage;
class DpiPage;
class PerformancePage;
class MacroPage;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(bool startMinimized = false, QWidget* parent = nullptr);
    ~MainWindow() override;

public slots:
    void bringToFront();

protected:
    void closeEvent(QCloseEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void changeEvent(QEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private slots:
    void onDeviceStatus(const throne::DeviceStatus& status);
    void onRunAppTriggered(int buttonIndex);
    void onApplyToMouse();
    void onFactoryReset();

private:
    void setupUi();
    void setupAppMenu();
    void setupTray();
    void syncTrayVisibility(bool forceShow = false);
    void applyTheme();
    void loadActiveProfileIntoPages();
    void updateLanguage();
    void updateTrayMenu();
    void updateResponsiveLayout();
    void updateWindowStateIcons();
    Qt::Edges hitTestResizeEdges(const QPoint& localPos) const;
    void setResizeCursor(Qt::Edges edges);
    void clearResizeCursor();

    Device device_;
    ProfileStore store_;
    ThemeColors currentTheme_;
    bool customFrame_ = true;
    bool tr_ = true;
    bool reallyQuit_ = false;
    bool updatingTop_ = false;
    bool applyingTheme_ = false;
    bool pendingFactoryReset_ = false;
    bool resizeCursorActive_ = false;
    uint16_t lastSensorId_ = 0x3220;
    int lastMaxPollingTier_ = 1;

    // CSD Shell & Header Bar
    QFrame* centralFrame_ = nullptr;
    QFrame* topBar_ = nullptr;
    QLabel* logoLbl_ = nullptr;
    QLabel* subtitleLbl_ = nullptr;
    QComboBox* profileCombo_ = nullptr;
    QPushButton* menuBtn_ = nullptr;
    QMenu* appMenu_ = nullptr;
    QPushButton* minBtn_ = nullptr;
    QPushButton* maxBtn_ = nullptr;
    QPushButton* closeBtn_ = nullptr;

    // Hamburger Menu Actions
    QMenu* profileMenu_ = nullptr;
    QAction* actRenameProf_ = nullptr;
    QAction* actImportProf_ = nullptr;
    QAction* actExportProf_ = nullptr;
    QAction* actResetProf_ = nullptr;
    QMenu* langMenu_ = nullptr;
    QAction* actLangTr_ = nullptr;
    QAction* actLangEn_ = nullptr;
    QMenu* themeMenu_ = nullptr;
    QAction* actThemeSystem_ = nullptr;
    QAction* actThemeDark_ = nullptr;
    QAction* actTray_ = nullptr;
    QAction* actResetHw_ = nullptr;
    QAction* actQuit_ = nullptr;

    // Sidebar & Status Card
    QFrame* sidebarPanel_ = nullptr;
    QListWidget* navList_ = nullptr;
    QLabel* connDotLbl_ = nullptr;
    QLabel* connNameLbl_ = nullptr;
    QLabel* connRateLbl_ = nullptr;
    QLabel* batIconLbl_ = nullptr;
    QProgressBar* batBar_ = nullptr;
    QLabel* batTextLbl_ = nullptr;

    // Pages & Bottom Bar
    QStackedWidget* stack_ = nullptr;
    ButtonsPage* buttonsPage_ = nullptr;
    DpiPage* dpiPage_ = nullptr;
    PerformancePage* perfPage_ = nullptr;
    MacroPage* macroPage_ = nullptr;
    QPushButton* applyBtn_ = nullptr;
    QProgressBar* progressBar_ = nullptr;
    QLabel* statusLbl_ = nullptr;

    QSystemTrayIcon* tray_ = nullptr;
    QMenu* trayMenu_ = nullptr;
};

} // namespace throne
