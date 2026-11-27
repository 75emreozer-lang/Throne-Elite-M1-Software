#include <QtTest>
#include <QPalette>
#include <algorithm>
#include <cmath>

#include "gui/Theme.h"

namespace {

double linearize(double c) {
    return (c <= 0.03928) ? (c / 12.92) : std::pow((c + 0.055) / 1.055, 2.4);
}

double relLum(const QColor& col) {
    return 0.2126 * linearize(col.redF())
         + 0.7152 * linearize(col.greenF())
         + 0.0722 * linearize(col.blueF());
}

double contrast(const QColor& a, const QColor& b) {
    double l1 = relLum(a);
    double l2 = relLum(b);
    if (l1 < l2) std::swap(l1, l2);
    return (l1 + 0.05) / (l2 + 0.05);
}

} // namespace

class TestTheme : public QObject {
    Q_OBJECT
private slots:
    void windows11DarkBrokenPalette() {
        QPalette pal;
        pal.setColor(QPalette::Window, QColor("#202020"));
        pal.setColor(QPalette::Base, QColor("#2D2D2D"));
        pal.setColor(QPalette::AlternateBase, QColor("#F5F5F5")); // Qt 6.8 Windows mismatch
        pal.setColor(QPalette::Button, QColor("#2B2B2B"));
        pal.setColor(QPalette::WindowText, QColor("#FFFFFF"));
        pal.setColor(QPalette::Accent, QColor("#4CC2FF"));

        const auto c = throne::resolveThemeColors("system", pal, Qt::ColorScheme::Dark);

        QVERIFY(c.isDark);
        QCOMPARE(c.accent, QColor("#4CC2FF"));
        QVERIFY(relLum(c.bg) < 0.05);
        QVERIFY(relLum(c.topBar) < 0.12);
        QVERIFY(relLum(c.sidebar) < 0.12);
        QVERIFY(relLum(c.card) < 0.12);
        QVERIFY(relLum(c.card) > relLum(c.bg));
        QVERIFY(relLum(c.buttonBg) > relLum(c.card));
        QVERIFY(contrast(c.text, c.card) >= 10.0);
        QVERIFY(contrast(c.text, c.topBar) >= 10.0);
        QVERIFY(contrast(c.muted, c.topBar) >= 4.0);
        QVERIFY(contrast(c.text, c.buttonBg) >= 8.0);
    }

    void windows11DarkAllLightFallbackPalette() {
        QPalette pal;
        pal.setColor(QPalette::Window, QColor("#F0F0F0"));
        pal.setColor(QPalette::Base, QColor("#FFFFFF"));
        pal.setColor(QPalette::AlternateBase, QColor("#F5F5F5"));
        pal.setColor(QPalette::Button, QColor("#F0F0F0"));
        pal.setColor(QPalette::WindowText, QColor("#000000"));
        pal.setColor(QPalette::Accent, QColor("#4CC2FF"));

        const auto c = throne::resolveThemeColors("system", pal, Qt::ColorScheme::Dark);

        QVERIFY(c.isDark);
        QCOMPARE(c.accent, QColor("#4CC2FF"));
        QVERIFY(relLum(c.bg) < 0.15);
        QVERIFY(relLum(c.topBar) < 0.15);
        QVERIFY(relLum(c.sidebar) < 0.15);
        QVERIFY(relLum(c.card) < 0.15);
        QVERIFY(relLum(c.buttonBg) < 0.15);
        QVERIFY(relLum(c.buttonBg) > relLum(c.card));
        QVERIFY(relLum(c.card) > relLum(c.bg));
        QVERIFY(contrast(c.text, c.card) >= 10.0);
    }

    void windows11LightBrokenPalette() {
        QPalette pal;
        pal.setColor(QPalette::Window, QColor("#FFFFFF"));
        pal.setColor(QPalette::Base, QColor("#FFFFFF"));
        pal.setColor(QPalette::AlternateBase, QColor("#202020"));
        pal.setColor(QPalette::Button, QColor("#1E1E1E"));
        pal.setColor(QPalette::WindowText, QColor("#000000"));
        pal.setColor(QPalette::Accent, QColor("#0067C0"));

        const auto c = throne::resolveThemeColors("system", pal, Qt::ColorScheme::Light);

        QVERIFY(!c.isDark);
        QCOMPARE(c.bg, QColor("#F3F3F3"));
        QCOMPARE(c.card, QColor("#FFFFFF"));
        QCOMPARE(c.accent, QColor("#0067C0"));
        QVERIFY(relLum(c.topBar) > 0.70);
        QVERIFY(relLum(c.sidebar) > 0.70);
        QVERIFY(relLum(c.buttonBg) > 0.70);
        QVERIFY(contrast(c.text, c.card) >= 12.0);
        QVERIFY(contrast(c.text, c.buttonBg) >= 10.0);
    }

    void linuxMaterialYouDarkPreserved() {
        QPalette pal;
        pal.setColor(QPalette::Window, QColor("#1D1B18"));
        pal.setColor(QPalette::Base, QColor("#181613"));
        pal.setColor(QPalette::AlternateBase, QColor("#282521"));
        pal.setColor(QPalette::Button, QColor("#2D2A25"));
        pal.setColor(QPalette::WindowText, QColor("#EDE6DC"));
        pal.setColor(QPalette::Accent, QColor("#E2B97B"));

        const auto c = throne::resolveThemeColors("system", pal, Qt::ColorScheme::Dark);

        QVERIFY(c.isDark);
        QCOMPARE(c.accent, QColor("#E2B97B"));
        QVERIFY(c.card.red() > c.card.blue());
        QVERIFY(relLum(c.buttonBg) > relLum(c.card));
        QVERIFY(relLum(c.card) > relLum(c.bg));
        QVERIFY(relLum(c.bg) > relLum(c.inputBg));
    }

    void throneDarkCanonical() {
        const auto c = throne::resolveThemeColors("throne-dark", QPalette());
        QVERIFY(c.isDark);
        QCOMPARE(c.bg, QColor("#16181D"));
        QCOMPARE(c.accent, QColor("#E53935"));
    }
};

QTEST_GUILESS_MAIN(TestTheme)
#include "test_theme.moc"
