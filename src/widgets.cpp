#include "widgets.h"

#include <QEnterEvent>
#include <QHBoxLayout>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QResizeEvent>
#include <QScrollBar>
#include <QVBoxLayout>

namespace {

QColor mix(const QColor &a, const QColor &b, qreal t)
{
    return QColor(qRound(a.red() * (1 - t) + b.red() * t),
                  qRound(a.green() * (1 - t) + b.green() * t),
                  qRound(a.blue() * (1 - t) + b.blue() * t));
}

QPainterPath rounded(const QRectF &r, qreal radius)
{
    QPainterPath p;
    p.addRoundedRect(r, radius, radius);
    return p;
}

}  // namespace

void paintShadow(QPainter &painter, const QRectF &box, qreal radius)
{
    painter.save();
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(18, 45, 77, 8));
    painter.drawRoundedRect(box.adjusted(0, 2, 0, 3), radius, radius);
    painter.restore();
}

// ---------------------------------------------------------------- Card

Card::Card(QWidget *parent)
    : QFrame(parent)
{
    m_body = new QVBoxLayout(this);
    m_body->setContentsMargins(m_padding, m_padding, m_padding, m_padding);
    m_body->setSpacing(Theme::px(12));
    m_tint = Tok::Surface();
    m_border = QColor(0, 0, 0, 0);
}

void Card::setPadding(int px)
{
    m_padding = Theme::px(px);
    m_body->setContentsMargins(m_padding, m_padding, m_padding, m_padding);
}

void Card::setRadius(int px)
{
    m_radius = Theme::px(px);
    update();
}

void Card::setTint(const QColor &color)
{
    m_tint = color;
    update();
}

void Card::setBorder(const QColor &color)
{
    m_border = color;
    update();
}

void Card::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF box = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(18, 45, 77, 7));
    p.drawRoundedRect(box.adjusted(0, 2, 0, 2), m_radius, m_radius);
    p.setBrush(m_tint);
    if (m_border.alpha() > 0)
        p.setPen(QPen(m_border, 1));
    p.drawRoundedRect(box, m_radius, m_radius);
}

// ---------------------------------------------------------------- IconBadge

IconBadge::IconBadge(Icon icon, const QColor &tint, const QColor &ink, int size,
                     QWidget *parent)
    : QWidget(parent), m_icon(icon), m_tint(tint), m_ink(ink), m_size(Theme::px(size))
{
    setFixedSize(m_size, m_size);
}

void IconBadge::setIcon(Icon icon)
{
    m_icon = icon;
    update();
}

void IconBadge::setColors(const QColor &tint, const QColor &ink)
{
    m_tint = tint;
    m_ink = ink;
    update();
}

QSize IconBadge::sizeHint() const
{
    return QSize(m_size, m_size);
}

void IconBadge::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(Qt::NoPen);
    p.setBrush(m_tint);
    p.drawEllipse(QRectF(rect()));
    const qreal inset = m_size * 0.27;
    Icons::paint(p, m_icon, QRectF(rect()).adjusted(inset, inset, -inset, -inset), m_ink, 1.9);
}

// ---------------------------------------------------------------- PrimaryButton

PrimaryButton::PrimaryButton(const QString &textValue, QWidget *parent)
    : QAbstractButton(parent), m_fill(Tok::Accent()), m_text(Qt::white)
{
    setText(textValue);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
    setFont(Theme::font(Type::Body, QFont::Bold));
}

void PrimaryButton::setCompact(bool compact)
{
    m_compact = compact;
    updateGeometry();
    update();
}

void PrimaryButton::setTone(const QColor &fill, const QColor &textColor)
{
    m_fill = fill;
    m_text = textColor;
    update();
}

QSize PrimaryButton::sizeHint() const
{
    const QFontMetrics fm(font());
    return QSize(fm.horizontalAdvance(text()) + Theme::px(m_compact ? 30 : 46),
                 Theme::px(m_compact ? 34 : 44));
}

void PrimaryButton::enterEvent(QEnterEvent *)
{
    m_hover = true;
    update();
}

void PrimaryButton::leaveEvent(QEvent *)
{
    m_hover = false;
    update();
}

void PrimaryButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const qreal radius = Theme::px(m_compact ? 9 : 11);
    QColor fill = m_fill;
    if (!isEnabled())
        fill = mix(m_fill, Tok::Canvas(), 0.55);
    else if (m_hover)
        fill = fill.darker(107);
    p.setPen(Qt::NoPen);
    p.setBrush(fill);
    p.drawRoundedRect(QRectF(rect()), radius, radius);

    if (hasFocus()) {
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(QColor(255, 255, 255, 200), 1.5));
        p.drawRoundedRect(QRectF(rect()).adjusted(2, 2, -2, -2), radius - 2, radius - 2);
    }

    p.setPen(m_text);
    p.setFont(font());
    p.drawText(rect(), Qt::AlignCenter, text());
}

// ---------------------------------------------------------------- GhostButton

GhostButton::GhostButton(const QString &textValue, QWidget *parent)
    : QAbstractButton(parent)
{
    setText(textValue);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
    setFont(Theme::font(Type::Body, QFont::DemiBold));
}

void GhostButton::setCompact(bool compact)
{
    m_compact = compact;
    updateGeometry();
    update();
}

QSize GhostButton::sizeHint() const
{
    const QFontMetrics fm(font());
    return QSize(fm.horizontalAdvance(text()) + Theme::px(m_compact ? 28 : 38),
                 Theme::px(m_compact ? 34 : 42));
}

void GhostButton::enterEvent(QEnterEvent *)
{
    m_hover = true;
    update();
}

void GhostButton::leaveEvent(QEvent *)
{
    m_hover = false;
    update();
}

void GhostButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const qreal radius = Theme::px(10);
    const QRectF box = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    p.setPen(QPen(m_hover ? Tok::Line().darker(106) : Tok::Line(), 1));
    p.setBrush(m_hover ? Tok::SurfaceAlt() : Tok::Surface());
    p.drawRoundedRect(box, radius, radius);
    p.setPen(Tok::Ink());
    p.setFont(font());
    p.drawText(rect(), Qt::AlignCenter, text());
}

// ---------------------------------------------------------------- LinkButton

LinkButton::LinkButton(const QString &textValue, bool withArrow, QWidget *parent)
    : QAbstractButton(parent), m_arrow(withArrow), m_color(Tok::Ink())
{
    setText(textValue);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
    setFont(Theme::font(Type::Small, QFont::DemiBold));
    setFixedHeight(Theme::px(22));
}

void LinkButton::setColor(const QColor &color)
{
    m_color = color;
    update();
}

QSize LinkButton::sizeHint() const
{
    const QFontMetrics fm(font());
    return QSize(fm.horizontalAdvance(text()) + (m_arrow ? Theme::px(20) : 0), Theme::px(22));
}

void LinkButton::enterEvent(QEnterEvent *)
{
    m_hover = true;
    update();
}

void LinkButton::leaveEvent(QEvent *)
{
    m_hover = false;
    update();
}

void LinkButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    QColor color = m_hover ? mix(m_color, Tok::Accent(), 0.4) : m_color;
    p.setPen(color);
    p.setFont(font());
    const QRect textRect = rect().adjusted(0, 0, m_arrow ? -Theme::px(18) : 0, 0);
    p.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text());
    if (m_arrow)
        Icons::paint(p, Icon::ArrowRight,
                     QRectF(rect().right() - Theme::px(14), rect().center().y() - Theme::px(6),
                            Theme::px(13), Theme::px(13)),
                     color, 2.0);
}

// ---------------------------------------------------------------- ChipButton

ChipButton::ChipButton(const QString &textValue, QWidget *parent)
    : QAbstractButton(parent)
{
    setText(textValue);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
    setFont(Theme::font(Type::Small, QFont::DemiBold));
}

void ChipButton::setActive(bool active)
{
    m_active = active;
    update();
}

QSize ChipButton::sizeHint() const
{
    const QFontMetrics fm(font());
    return QSize(fm.horizontalAdvance(text()) + Theme::px(28), Theme::px(32));
}

void ChipButton::enterEvent(QEnterEvent *)
{
    m_hover = true;
    update();
}

void ChipButton::leaveEvent(QEvent *)
{
    m_hover = false;
    update();
}

void ChipButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF box = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    p.setPen(m_active ? Qt::NoPen : QPen(Tok::Line(), 1));
    p.setBrush(m_active ? Tok::Ink() : (m_hover ? Tok::SurfaceAlt() : Tok::Surface()));
    p.drawRoundedRect(box, Theme::px(8), Theme::px(8));
    p.setPen(m_active ? Qt::white : Tok::InkSoft());
    p.setFont(font());
    p.drawText(rect(), Qt::AlignCenter, text());
}

// ---------------------------------------------------------------- SegmentControl

SegmentControl::SegmentControl(const QStringList &items, QWidget *parent)
    : QWidget(parent), m_items(items)
{
    setFont(Theme::font(Type::Small, QFont::DemiBold));
    setCursor(Qt::PointingHandCursor);
    setFixedHeight(Theme::px(38));
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

QSize SegmentControl::sizeHint() const
{
    const QFontMetrics fm(font());
    int w = 0;
    for (const QString &item : m_items)
        w = qMax(w, fm.horizontalAdvance(item) + Theme::px(30));
    return QSize(w * m_items.size() + Theme::px(6), Theme::px(38));
}

void SegmentControl::setCurrent(int index)
{
    if (index < 0 || index >= m_items.size() || index == m_current)
        return;
    m_current = index;
    update();
    emit changed(index);
}

int SegmentControl::indexAt(const QPoint &pos) const
{
    if (m_items.isEmpty())
        return -1;
    const qreal w = width() / qreal(m_items.size());
    return qBound(0, int(pos.x() / w), m_items.size() - 1);
}

void SegmentControl::mousePressEvent(QMouseEvent *event)
{
    setCurrent(indexAt(event->pos()));
}

void SegmentControl::mouseMoveEvent(QMouseEvent *event)
{
    const int index = indexAt(event->pos());
    if (index != m_hover) {
        m_hover = index;
        update();
    }
}

void SegmentControl::leaveEvent(QEvent *)
{
    m_hover = -1;
    update();
}

void SegmentControl::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF outer = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    p.setPen(Qt::NoPen);
    p.setBrush(Tok::SurfaceAlt());
    p.drawRoundedRect(outer, Theme::px(10), Theme::px(10));

    const qreal pad = Theme::px(3);
    const qreal segW = (outer.width() - pad * 2) / m_items.size();
    for (int i = 0; i < m_items.size(); ++i) {
        const QRectF seg(outer.left() + pad + i * segW, outer.top() + pad, segW,
                         outer.height() - pad * 2);
        if (i == m_current) {
            p.setPen(Qt::NoPen);
            p.setBrush(Tok::Surface());
            p.drawRoundedRect(seg, Theme::px(8), Theme::px(8));
            p.setPen(QPen(QColor(18, 45, 77, 14), 1));
            p.setBrush(Qt::NoBrush);
            p.drawRoundedRect(seg, Theme::px(8), Theme::px(8));
        }
        p.setPen(i == m_current ? Tok::Ink() : (i == m_hover ? Tok::InkSoft() : Tok::InkMuted()));
        p.setFont(font());
        p.drawText(seg, Qt::AlignCenter, m_items.at(i));
    }
}

// ---------------------------------------------------------------- ProgressBar

ProgressBar::ProgressBar(QWidget *parent)
    : QWidget(parent), m_fill(Tok::Mint()), m_track(QColor(0xE7, 0xEE, 0xF5))
{
    setFixedHeight(Theme::px(8));
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

void ProgressBar::setValue(int percent)
{
    m_value = qBound(0, percent, 100);
    update();
}

void ProgressBar::setColors(const QColor &fill, const QColor &track)
{
    m_fill = fill;
    m_track = track;
    update();
}

QSize ProgressBar::sizeHint() const
{
    return QSize(Theme::px(160), Theme::px(8));
}

void ProgressBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const qreal r = height() / 2.0;
    p.setPen(Qt::NoPen);
    p.setBrush(m_track);
    p.drawRoundedRect(QRectF(rect()), r, r);
    if (m_value > 0) {
        const qreal w = width() * m_value / 100.0;
        p.setBrush(m_fill);
        p.drawRoundedRect(QRectF(0, 0, qMax(w, r * 2), height()), r, r);
    }
}

// ---------------------------------------------------------------- Ring

Ring::Ring(QWidget *parent) : QWidget(parent)
{
    setFixedSize(Theme::px(64), Theme::px(64));
}

void Ring::setValue(int percent)
{
    m_value = qBound(0, percent, 100);
    update();
}

QSize Ring::sizeHint() const
{
    return QSize(Theme::px(64), Theme::px(64));
}

void Ring::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const qreal thickness = Theme::px(6);
    const QRectF box = QRectF(rect()).adjusted(thickness / 2, thickness / 2, -thickness / 2,
                                              -thickness / 2);
    p.setPen(QPen(QColor(0xE7, 0xEE, 0xF5), thickness, Qt::SolidLine, Qt::FlatCap));
    p.drawArc(box, 0, 360 * 16);
    p.setPen(QPen(Tok::Mint(), thickness, Qt::SolidLine, Qt::RoundCap));
    p.drawArc(box, 90 * 16, -int(360 * 16 * m_value / 100.0));
    p.setPen(Tok::Ink());
    p.setFont(Theme::font(Type::Small, QFont::Bold));
    p.drawText(rect(), Qt::AlignCenter, QString::number(m_value) + "%");
}

// ---------------------------------------------------------------- StatTile

StatTile::StatTile(const QString &label, const QString &value, const QString &note,
                   const QColor &chipTint, const QColor &chipText, QWidget *parent)
    : QWidget(parent), m_label(label), m_value(value), m_note(note),
      m_chipTint(chipTint), m_chipText(chipText)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setFixedHeight(Theme::px(112));
}

QSize StatTile::sizeHint() const
{
    return QSize(Theme::px(176), Theme::px(112));
}

void StatTile::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF box = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    p.setPen(QPen(Tok::Line(), 1));
    p.setBrush(Tok::Surface());
    p.drawRoundedRect(box, Theme::px(14), Theme::px(14));

    const QFont chipFont = Theme::font(Type::Tiny, QFont::DemiBold);
    const QFontMetrics chipMetrics(chipFont);
    const int chipW = chipMetrics.horizontalAdvance(m_label) + Theme::px(18);
    const QRectF chip(box.left() + Theme::px(16), box.top() + Theme::px(14), chipW,
                      Theme::px(23));
    p.setPen(Qt::NoPen);
    p.setBrush(m_chipTint);
    p.drawRoundedRect(chip, Theme::px(7), Theme::px(7));
    p.setPen(m_chipText);
    p.setFont(chipFont);
    p.drawText(chip, Qt::AlignCenter, m_label);

    p.setPen(Tok::Ink());
    p.setFont(Theme::font(Type::Title, QFont::Bold));
    p.drawText(QRectF(box.left() + Theme::px(16), box.top() + Theme::px(44),
                      box.width() - Theme::px(32), Theme::px(34)),
               Qt::AlignLeft | Qt::AlignVCenter, m_value);

    p.setPen(Tok::InkMuted());
    p.setFont(Theme::font(Type::Tiny));
    p.drawText(QRectF(box.left() + Theme::px(16), box.top() + Theme::px(82),
                      box.width() - Theme::px(32), Theme::px(20)),
               Qt::AlignLeft | Qt::AlignVCenter, m_note);
}

// ---------------------------------------------------------------- Avatar

Avatar::Avatar(const QString &name, int size, QWidget *parent)
    : QWidget(parent), m_size(Theme::px(size))
{
    const QStringList parts = name.split(' ', Qt::SkipEmptyParts);
    for (int i = 0; i < parts.size() && i < 2; ++i)
        m_initials += parts.at(i).left(1).toUpper();
    setFixedSize(m_size, m_size);
}

QSize Avatar::sizeHint() const
{
    return QSize(m_size, m_size);
}

void Avatar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const qreal w = width();
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0xDC, 0xE8, 0xF6));
    p.drawEllipse(QRectF(rect()).adjusted(0, 0, -1, -1));

    QPainterPath clip;
    clip.addEllipse(QRectF(0, 0, w, w));
    p.setClipPath(clip);
    p.setBrush(QColor(0x2C, 0x55, 0x84));
    p.drawEllipse(QRectF(w * 0.14, w * 0.58, w * 0.72, w * 0.62));
    p.setBrush(QColor(0xE8, 0xC3, 0xA2));
    p.drawEllipse(QRectF(w * 0.29, w * 0.22, w * 0.42, w * 0.44));
    p.setBrush(QColor(0x1C, 0x3A, 0x5E));
    QPainterPath hair;
    hair.moveTo(w * 0.22, w * 0.44);
    hair.cubicTo(w * 0.2, w * 0.08, w * 0.8, w * 0.08, w * 0.78, w * 0.44);
    hair.lineTo(w * 0.82, w * 0.3);
    hair.lineTo(w * 0.2, w * 0.3);
    hair.closeSubpath();
    p.drawPath(hair);
    p.setClipping(false);
}

// ---------------------------------------------------------------- CoinPill

CoinPill::CoinPill(int points, QWidget *parent)
    : QWidget(parent), m_text(QString::number(points))
{
    setFont(Theme::font(Type::Small, QFont::Bold));
    setFixedHeight(Theme::px(34));
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

QSize CoinPill::sizeHint() const
{
    const QFontMetrics fm(font());
    return QSize(fm.horizontalAdvance(m_text) + Theme::px(46), Theme::px(34));
}

void CoinPill::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF box = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    p.setPen(Qt::NoPen);
    p.setBrush(Tok::WarnSoft());
    p.drawRoundedRect(box, Theme::px(17), Theme::px(17));
    Icons::paintCoin(p, QRectF(box.left() + Theme::px(9), box.center().y() - Theme::px(7),
                               Theme::px(14), Theme::px(14)));
    p.setPen(Tok::Peach());
    p.setFont(font());
    p.drawText(box.adjusted(Theme::px(29), 0, -Theme::px(10), 0),
               Qt::AlignLeft | Qt::AlignVCenter, m_text);
}

// ---------------------------------------------------------------- LogoMark

LogoMark::LogoMark(int size, bool onDark, QWidget *parent)
    : QWidget(parent), m_size(Theme::px(size)), m_onDark(onDark)
{
    setFixedSize(m_size, m_size);
}

QSize LogoMark::sizeHint() const
{
    return QSize(m_size, m_size);
}

void LogoMark::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(Qt::NoPen);
    p.setBrush(m_onDark ? Tok::Mint() : Tok::Mint());
    p.drawRoundedRect(QRectF(rect()), m_size * 0.28, m_size * 0.28);

    const qreal w = width();
    p.setPen(QPen(Qt::white, w * 0.072, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    QPainterPath book;
    book.moveTo(w * 0.24, w * 0.38);
    book.cubicTo(w * 0.37, w * 0.31, w * 0.46, w * 0.33, w * 0.5, w * 0.38);
    book.cubicTo(w * 0.54, w * 0.33, w * 0.63, w * 0.31, w * 0.76, w * 0.38);
    book.lineTo(w * 0.76, w * 0.67);
    book.cubicTo(w * 0.63, w * 0.6, w * 0.54, w * 0.62, w * 0.5, w * 0.67);
    book.cubicTo(w * 0.46, w * 0.62, w * 0.37, w * 0.6, w * 0.24, w * 0.67);
    book.closeSubpath();
    p.drawPath(book);
    p.drawLine(QPointF(w * 0.5, w * 0.38), QPointF(w * 0.5, w * 0.67));
}

// ---------------------------------------------------------------- SparkleChip

SparkleChip::SparkleChip(const QString &textValue, QWidget *parent)
    : QWidget(parent), m_text(textValue)
{
    setFont(Theme::font(Type::Tiny, QFont::DemiBold));
    setFixedHeight(Theme::px(30));
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

QSize SparkleChip::sizeHint() const
{
    const QFontMetrics fm(font());
    return QSize(fm.horizontalAdvance(m_text) + Theme::px(42), Theme::px(30));
}

void SparkleChip::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF box = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    p.setPen(QPen(QColor(0xE1, 0xEC, 0xE6), 1));
    p.setBrush(Tok::Surface());
    p.drawRoundedRect(box, Theme::px(15), Theme::px(15));
    Icons::paint(p, Icon::Sparkle,
                 QRectF(box.left() + Theme::px(11), box.center().y() - Theme::px(6),
                        Theme::px(12), Theme::px(12)),
                 Tok::Mint(), 1.6);
    p.setPen(Tok::InkSoft());
    p.setFont(font());
    p.drawText(box.adjusted(Theme::px(29), 0, -Theme::px(12), 0),
               Qt::AlignLeft | Qt::AlignVCenter, m_text);
}

// ---------------------------------------------------------------- Eyebrow

Eyebrow::Eyebrow(const QString &textValue, const QColor &color, QWidget *parent)
    : QWidget(parent), m_text(textValue), m_color(color)
{
    setFont(Theme::label(Type::Tiny, QFont::Bold));
    setFixedHeight(Theme::px(16));
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

QSize Eyebrow::sizeHint() const
{
    const QFontMetrics fm(font());
    return QSize(fm.horizontalAdvance(m_text.toUpper()) + Theme::px(2), Theme::px(16));
}

void Eyebrow::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(m_color);
    p.setFont(font());
    p.drawText(rect(), Qt::AlignLeft | Qt::AlignVCenter, m_text.toUpper());
}

// ---------------------------------------------------------------- Illustration

Illustration::Illustration(Scene scene, QWidget *parent) : QWidget(parent), m_scene(scene)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setFixedHeight(Theme::px(m_height));
}

void Illustration::setScene(Scene scene)
{
    m_scene = scene;
    update();
}

void Illustration::setHeight(int pxValue)
{
    m_height = pxValue;
    setFixedHeight(Theme::px(pxValue));
    update();
}

QSize Illustration::sizeHint() const
{
    return QSize(Theme::px(320), Theme::px(m_height));
}

void Illustration::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const QRectF box = QRectF(rect());
    if (box.width() < 40 || box.height() < 40)
        return;

    QColor ground, line, accent, second, skin;
    switch (m_scene) {
    case Exam:
        ground = QColor(0xEC, 0xF0, 0xFB);
        line = QColor(0x3A, 0x51, 0x99);
        accent = QColor(0xF5, 0xB5, 0x2A);
        second = QColor(0x1E, 0xA9, 0x7B);
        skin = QColor(0xE8, 0xC1, 0x9C);
        break;
    case Teamwork:
        ground = QColor(0xE9, 0xF7, 0xF1);
        line = QColor(0x1C, 0x6E, 0x5A);
        accent = QColor(0x2E, 0x8B, 0xD6);
        second = QColor(0xF2, 0x9B, 0x2E);
        skin = QColor(0xE2, 0xBC, 0x97);
        break;
    case Queue:
        ground = QColor(0xF3, 0xEC, 0xFB);
        line = QColor(0x53, 0x3C, 0x8A);
        accent = QColor(0xF2, 0x8B, 0x3C);
        second = QColor(0x2E, 0xA0, 0x8C);
        skin = QColor(0xE9, 0xC5, 0xA3);
        break;
    case Road:
        ground = QColor(0xFD, 0xEE, 0xEA);
        line = QColor(0x9C, 0x37, 0x2F);
        accent = QColor(0x2F, 0x86, 0xC9);
        second = QColor(0xF0, 0xB0, 0x2E);
        skin = QColor(0xDF, 0xB4, 0x8C);
        break;
    case Digital:
        ground = QColor(0xE8, 0xF1, 0xFB);
        line = QColor(0x27, 0x5C, 0x9E);
        accent = QColor(0xF2, 0x8B, 0x3C);
        second = QColor(0x2E, 0xA0, 0x8C);
        skin = QColor(0xE6, 0xC0, 0x9E);
        break;
    case Study:
    default:
        ground = QColor(0xE9, 0xF7, 0xF0);
        line = QColor(0x1B, 0x6D, 0x55);
        accent = QColor(0x27, 0x8B, 0xD8);
        second = QColor(0xF2, 0xB5, 0x35);
        skin = QColor(0xE7, 0xC2, 0x9E);
        break;
    }

    const qreal s = qMin(box.width() / 340.0, box.height() / 220.0);
    p.save();
    p.translate(box.center());
    p.scale(s, s);
    p.translate(-170, -110);

    p.setPen(Qt::NoPen);
    p.setBrush(ground);
    p.drawRoundedRect(QRectF(0, 6, 340, 208), 24, 24);
    p.setBrush(mix(ground, Qt::white, 0.5));
    p.drawEllipse(QPointF(74, 62), 44, 38);
    p.drawEllipse(QPointF(272, 154), 50, 32);

    auto figure = [&](const QPointF &at, qreal sc, const QColor &shirt, qreal lean) {
        p.save();
        p.translate(at);
        p.scale(sc, sc);
        p.rotate(lean);
        p.setPen(Qt::NoPen);
        p.setBrush(line.darker(118));
        p.drawRoundedRect(QRectF(-16, 44, 13, 44), 6, 6);
        p.drawRoundedRect(QRectF(4, 44, 13, 44), 6, 6);
        p.setBrush(shirt);
        p.drawRoundedRect(QRectF(-21, 2, 42, 48), 15, 15);
        p.setBrush(shirt.lighter(110));
        p.drawRoundedRect(QRectF(-31, 8, 12, 40), 6, 6);
        p.drawRoundedRect(QRectF(19, 8, 12, 40), 6, 6);
        p.setBrush(skin.darker(106));
        p.drawRoundedRect(QRectF(-6, -9, 12, 15), 5, 5);
        p.setBrush(skin);
        p.drawEllipse(QRectF(-17, -35, 34, 37));
        p.setBrush(line.darker(134));
        QPainterPath hair;
        hair.moveTo(-18, -19);
        hair.cubicTo(-20, -45, 20, -47, 18, -19);
        hair.lineTo(9, -24);
        hair.cubicTo(3, -31, -7, -31, -13, -24);
        hair.closeSubpath();
        p.drawPath(hair);
        p.restore();
    };

    const QPen stroke(line, 3.2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);

    switch (m_scene) {
    case Exam: {
        p.setPen(QPen(line.darker(110), 3.0, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(44, 190), QPointF(300, 190));
        figure(QPointF(106, 92), 1.0, accent, -3);
        figure(QPointF(240, 92), 1.0, second, 3);
        p.setPen(QPen(line.darker(115), 3.0));
        p.drawLine(QPointF(56, 128), QPointF(158, 128));
        p.drawLine(QPointF(182, 128), QPointF(286, 128));
        p.setPen(QPen(line.darker(125), 2.6));
        p.drawLine(QPointF(64, 128), QPointF(64, 176));
        p.drawLine(QPointF(150, 128), QPointF(150, 176));
        p.drawLine(QPointF(190, 128), QPointF(190, 176));
        p.drawLine(QPointF(278, 128), QPointF(278, 176));
        p.setPen(Qt::NoPen);
        p.setBrush(Qt::white);
        p.save();
        p.translate(172, 96);
        p.rotate(-9);
        p.drawRoundedRect(QRectF(-17, -12, 34, 24), 3, 3);
        p.setPen(QPen(line, 1.7));
        p.drawLine(QPointF(-10, -3), QPointF(9, -3));
        p.drawLine(QPointF(-10, 4), QPointF(4, 4));
        p.restore();
        p.setPen(QPen(line, 2.6));
        p.setBrush(ground.lighter(103));
        p.drawEllipse(QPointF(62, 46), 15, 15);
        p.drawLine(QPointF(62, 46), QPointF(62, 37));
        p.drawLine(QPointF(62, 46), QPointF(69, 49));
        break;
    }
    case Teamwork: {
        p.setPen(QPen(line.darker(110), 3.0, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(40, 190), QPointF(300, 190));
        p.setPen(Qt::NoPen);
        p.setBrush(Qt::white);
        p.drawRoundedRect(QRectF(96, 132, 148, 50), 9, 9);
        p.setPen(QPen(line.darker(118), 2.4));
        p.drawLine(QPointF(116, 150), QPointF(196, 150));
        p.drawLine(QPointF(116, 162), QPointF(174, 162));
        figure(QPointF(112, 88), 0.95, accent, -4);
        figure(QPointF(228, 88), 0.95, second, 4);
        p.setBrush(Qt::white);
        p.setPen(QPen(line.darker(122), 2.2));
        const QPointF pins[3] = {{170, 92}, {182, 100}, {158, 104}};
        for (const QPointF &pin : pins) {
            p.setBrush(pin == pins[0] ? accent : second);
            p.drawEllipse(pin, 5, 5);
        }
        break;
    }
    case Queue: {
        p.setPen(QPen(line.darker(110), 3.0, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(30, 192), QPointF(310, 192));
        p.setPen(QPen(line.darker(130), 2.2, Qt::DotLine));
        p.drawLine(QPointF(52, 170), QPointF(292, 170));
        figure(QPointF(86, 100), 0.86, accent, 0);
        figure(QPointF(150, 100), 0.86, second, 0);
        figure(QPointF(214, 100), 0.86, line.lighter(112), 0);
        p.setPen(Qt::NoPen);
        p.setBrush(ground.darker(104));
        p.drawRoundedRect(QRectF(254, 118, 44, 52), 8, 8);
        p.setPen(QPen(second, 2.6));
        p.drawLine(QPointF(266, 134), QPointF(286, 134));
        p.drawLine(QPointF(266, 146), QPointF(286, 146));
        break;
    }
    case Road: {
        p.setPen(Qt::NoPen);
        p.setBrush(line.darker(112));
        QPainterPath road;
        road.moveTo(126, 198);
        road.lineTo(214, 198);
        road.lineTo(196, 60);
        road.lineTo(144, 60);
        road.closeSubpath();
        p.drawPath(road);
        p.setBrush(Qt::white);
        for (int i = 0; i < 4; ++i) {
            QRectF dash(168, 78 + i * 30, 4, 16);
            p.drawRoundedRect(dash, 2, 2);
        }
        p.setPen(QPen(Qt::white, 3.6, Qt::SolidLine, Qt::RoundCap));
        for (int i = 0; i < 3; ++i)
            p.drawLine(QPointF(138, 180 + i * 4), QPointF(126, 180 + i * 4));
        p.setPen(Qt::NoPen);
        p.setBrush(second);
        p.drawEllipse(QPointF(68, 84), 15, 15);
        p.setBrush(Qt::white);
        p.drawRoundedRect(QRectF(48, 132, 34, 26), 5, 5);
        p.setBrush(accent);
        p.drawRoundedRect(QRectF(48, 122, 34, 16), 5, 5);
        p.setBrush(line.darker(110));
        p.drawEllipse(QPointF(56, 162), 7, 7);
        p.drawEllipse(QPointF(74, 162), 7, 7);
        p.setBrush(second.darker(115));
        p.drawEllipse(QPointF(268, 150), 10, 10);
        p.drawRoundedRect(QRectF(258, 156, 20, 22), 6, 6);
        break;
    }
    case Digital:
    default: {
        p.setPen(Qt::NoPen);
        p.setBrush(Qt::white);
        p.drawRoundedRect(QRectF(96, 34, 148, 156), 14, 14);
        p.setBrush(ground.darker(103));
        p.drawRoundedRect(QRectF(108, 48, 124, 100), 9, 9);
        p.setBrush(accent);
        p.drawRoundedRect(QRectF(116, 60, 52, 34), 7, 7);
        p.setBrush(second);
        p.drawRoundedRect(QRectF(178, 60, 44, 34), 7, 7);
        p.setBrush(second.lighter(120));
        p.drawRoundedRect(QRectF(116, 102, 106, 10), 5, 5);
        p.setBrush(ground.darker(108));
        p.drawRoundedRect(QRectF(116, 118, 74, 10), 5, 5);
        p.setBrush(line);
        p.drawRoundedRect(QRectF(150, 178, 40, 7), 4, 4);
        p.setPen(QPen(line, 2.6));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QPointF(66, 76), 17, 17);
        p.drawLine(QPointF(79, 89), QPointF(92, 102));
        p.setPen(QPen(second, 2.6));
        p.drawEllipse(QPointF(276, 132), 14, 14);
        break;
    }
    }

    p.restore();
}

// ---------------------------------------------------------------- Divider

Divider::Divider(QWidget *parent) : QWidget(parent)
{
    setFixedHeight(1);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

QSize Divider::sizeHint() const
{
    return QSize(10, 1);
}

void Divider::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), Tok::LineSoft());
}

// ---------------------------------------------------------------- ScrollPage

ScrollPage::ScrollPage(QWidget *parent) : QScrollArea(parent)
{
    setFrameShape(QFrame::NoFrame);
    setWidgetResizable(true);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_content = new QWidget(this);
    m_content->setAttribute(Qt::WA_StyledBackground, false);
    m_layout = new QVBoxLayout(m_content);
    m_layout->setContentsMargins(Theme::px(32), Theme::px(26), Theme::px(32), Theme::px(36));
    m_layout->setSpacing(Theme::px(18));
    setWidget(m_content);

    setStyleSheet(QStringLiteral(
        "QScrollBar:vertical { background: transparent; width: 10px; margin: 4px 2px; }"
        "QScrollBar::handle:vertical { background: #C9D6E4; border-radius: 5px; min-height: 40px; }"
        "QScrollBar::handle:vertical:hover { background: #AFC1D5; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }"));
}

void ScrollPage::setNarrow(bool narrow)
{
    m_narrow = narrow;
    const int side = Theme::px(narrow ? 20 : 32);
    m_layout->setContentsMargins(side, Theme::px(narrow ? 18 : 26), side,
                                 Theme::px(narrow ? 26 : 36));
}

void ScrollPage::resizeEvent(QResizeEvent *event)
{
    QScrollArea::resizeEvent(event);
}

// ---------------------------------------------------------------- helpers

QHBoxLayout *row(int spacing)
{
    auto *layout = new QHBoxLayout();
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(Theme::px(spacing));
    return layout;
}

QLabel *text(const QString &value, int size, QFont::Weight weight, const QColor &color,
             QWidget *parent)
{
    auto *label = new QLabel(value, parent);
    label->setFont(Theme::font(size, weight));
    QPalette pal = label->palette();
    pal.setColor(QPalette::WindowText, color);
    label->setPalette(pal);
    label->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    return label;
}

QLabel *wrapped(const QString &value, int size, QFont::Weight weight, const QColor &color,
                QWidget *parent)
{
    QLabel *label = text(value, size, weight, color, parent);
    label->setWordWrap(true);
    label->setTextFormat(Qt::PlainText);
    label->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    return label;
}

QLabel *labelled(const QString &value, int size, QFont::Weight weight, const QColor &color,
                 QWidget *parent)
{
    QLabel *label = new QLabel(value.toUpper(), parent);
    label->setFont(Theme::label(size, weight));
    QPalette pal = label->palette();
    pal.setColor(QPalette::WindowText, color);
    label->setPalette(pal);
    label->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    return label;
}