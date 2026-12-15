#include "theme.h"

#include <QApplication>
#include <QPalette>
#include <QFontDatabase>
#include <QScreen>

namespace {
qreal g_scale = 1.0;

QString registerFamily(const QString &resource)
{
    const int id = QFontDatabase::addApplicationFont(resource);
    if (id < 0)
        return {};
    const QStringList families = QFontDatabase::applicationFontFamilies(id);
    return families.isEmpty() ? QString() : families.first();
}
}  // namespace

namespace Theme {

QString familyName()
{
    static const QString family = QStringLiteral("Atkinson Hyperlegible Next");
    return family;
}

void install()
{
    const QStringList faces = {
        QStringLiteral(":/resources/fonts/AtkinsonHyperlegibleNext-Regular.ttf"),
        QStringLiteral(":/resources/fonts/AtkinsonHyperlegibleNext-Medium.ttf"),
        QStringLiteral(":/resources/fonts/AtkinsonHyperlegibleNext-SemiBold.ttf"),
        QStringLiteral(":/resources/fonts/AtkinsonHyperlegibleNext-Bold.ttf"),
        QStringLiteral(":/resources/fonts/AtkinsonHyperlegibleNext-ExtraBold.ttf"),
    };
    QString family;
    for (const QString &face : faces) {
        const QString registered = registerFamily(face);
        if (family.isEmpty())
            family = registered;
    }
    if (family.isEmpty())
        family = QStringLiteral("Segoe UI");
    Q_UNUSED(family)

    QFont base = QApplication::font();
    base.setFamily(familyName());
    base.setPixelSize(px(Type::Body));
    base.setHintingPreference(QFont::PreferFullHinting);
    base.setStyleStrategy(QFont::PreferAntialias);
    QApplication::setFont(base);

    QPalette palette = QApplication::palette();
    palette.setColor(QPalette::Window, Tok::Canvas());
    palette.setColor(QPalette::Base, Tok::Surface());
    palette.setColor(QPalette::Text, Tok::Ink());
    palette.setColor(QPalette::WindowText, Tok::Ink());
    palette.setColor(QPalette::Highlight, Tok::Accent());
    palette.setColor(QPalette::HighlightedText, Qt::white);
    QApplication::setPalette(palette);
}

void setScale(qreal factor)
{
    g_scale = qBound(0.85, factor, 1.9);
}

qreal scale()
{
    return g_scale;
}

int px(int value)
{
    return qRound(value * g_scale);
}

QFont font(int size, QFont::Weight weight, qreal letterSpacing)
{
    QFont f(familyName());
    f.setPixelSize(px(size));
    f.setWeight(weight);
    f.setLetterSpacing(QFont::AbsoluteSpacing, letterSpacing);
    f.setHintingPreference(QFont::PreferFullHinting);
    return f;
}

QFont label(int size, QFont::Weight weight)
{
    return font(size, weight, px(0.7));
}

}  // namespace Theme