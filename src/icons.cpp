#include "icons.h"

#include <QPainter>
#include <QPainterPath>
#include <QPixmap>

namespace {

constexpr qreal kGrid = 24.0;

// Maps a 24x24 design grid onto the requested box, keeping the stroke width
// constant relative to the drawn size.
inline QTransform gridTransform(const QRectF &box)
{
    const qreal s = qMin(box.width(), box.height()) / kGrid;
    QTransform t;
    t.translate(box.center().x() - kGrid * s / 2.0,
                box.center().y() - kGrid * s / 2.0);
    t.scale(s, s);
    return t;
}

QPainterPath path(std::initializer_list<QPointF> points, bool close = false)
{
    QPainterPath p;
    if (points.size() == 0)
        return p;
    auto it = points.begin();
    p.moveTo(*it++);
    for (; it != points.end(); ++it)
        p.lineTo(*it);
    if (close)
        p.closeSubpath();
    return p;
}

QPainterPath roundRect(qreal x, qreal y, qreal w, qreal h, qreal r)
{
    QPainterPath p;
    p.addRoundedRect(QRectF(x, y, w, h), r, r);
    return p;
}

QPainterPath circle(qreal cx, qreal cy, qreal r)
{
    QPainterPath p;
    p.addEllipse(QPointF(cx, cy), r, r);
    return p;
}

}  // namespace

namespace Icons {

void paint(QPainter &painter, Icon icon, const QRectF &box, const QColor &color,
           qreal stroke)
{
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, true);
    const QTransform t = gridTransform(box);
    painter.setTransform(t, true);

    QPen pen(color, stroke, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);

    switch (icon) {
    case Icon::Home: {
        painter.drawPath(path({{3.4, 10.6}, {12, 3.6}, {20.6, 10.6}}));
        painter.drawPath(path({{5.6, 9.6}, {5.6, 19.4}, {18.4, 19.4}, {18.4, 9.6}}));
        painter.drawPath(path({{10, 19.4}, {10, 14.2}, {14, 14.2}, {14, 19.4}}));
        break;
    }
    case Icon::Book: {
        QPainterPath p;
        p.moveTo(12, 6.6);
        p.cubicTo(9.6, 4.8, 6.2, 4.6, 3.6, 5.4);
        p.lineTo(3.6, 18.2);
        p.cubicTo(6.2, 17.4, 9.6, 17.6, 12, 19.4);
        p.cubicTo(14.4, 17.6, 17.8, 17.4, 20.4, 18.2);
        p.lineTo(20.4, 5.4);
        p.cubicTo(17.8, 4.6, 14.4, 4.8, 12, 6.6);
        painter.drawPath(p);
        painter.drawPath(path({{12, 6.6}, {12, 19.4}}));
        break;
    }
    case Icon::Quiz: {
        painter.drawPath(roundRect(3.4, 4.2, 17.2, 12.6, 3.2));
        painter.drawPath(path({{7.8, 16.8}, {7.4, 20.6}, {11.6, 16.8}}));
        painter.drawPath(path({{8.8, 10.6}, {11.2, 13}, {15.4, 8.4}}));
        break;
    }
    case Icon::Simulate: {
        painter.drawPath(circle(6.4, 6.6, 2.6));
        painter.drawPath(circle(17.6, 17.4, 2.6));
        QPainterPath p;
        p.moveTo(6.4, 9.2);
        p.lineTo(6.4, 13.4);
        p.cubicTo(6.4, 16.2, 8.6, 17.4, 11.2, 17.4);
        p.lineTo(15.0, 17.4);
        painter.drawPath(p);
        break;
    }
    case Icon::Target: {
        painter.drawPath(circle(12, 12, 8.6));
        painter.drawPath(circle(12, 12, 5.0));
        painter.setBrush(color);
        painter.drawPath(circle(12, 12, 1.9));
        painter.setBrush(Qt::NoBrush);
        break;
    }
    case Icon::Trophy: {
        QPainterPath cup;
        cup.moveTo(7.2, 3.8);
        cup.lineTo(16.8, 3.8);
        cup.lineTo(16.8, 9.4);
        cup.cubicTo(16.8, 12.6, 14.6, 14.6, 12, 14.6);
        cup.cubicTo(9.4, 14.6, 7.2, 12.6, 7.2, 9.4);
        cup.closeSubpath();
        painter.drawPath(cup);
        QPainterPath left;
        left.moveTo(7.2, 5.6);
        left.cubicTo(4.6, 5.8, 4.0, 9.4, 7.4, 10.4);
        painter.drawPath(left);
        QPainterPath right;
        right.moveTo(16.8, 5.6);
        right.cubicTo(19.4, 5.8, 20.0, 9.4, 16.6, 10.4);
        painter.drawPath(right);
        painter.drawPath(path({{12, 14.6}, {12, 18.2}}));
        painter.drawPath(path({{8.2, 20.2}, {12, 18.2}, {15.8, 20.2}}));
        break;
    }
    case Icon::Sparkle: {
        QPainterPath p;
        p.moveTo(12, 3.2);
        p.cubicTo(12.8, 8.4, 15.6, 11.2, 20.8, 12);
        p.cubicTo(15.6, 12.8, 12.8, 15.6, 12, 20.8);
        p.cubicTo(11.2, 15.6, 8.4, 12.8, 3.2, 12);
        p.cubicTo(8.4, 11.2, 11.2, 8.4, 12, 3.2);
        p.closeSubpath();
        painter.setBrush(color);
        painter.drawPath(p);
        painter.setBrush(Qt::NoBrush);
        break;
    }
    case Icon::Compass: {
        painter.drawPath(circle(12, 12, 8.8));
        QPainterPath needle;
        needle.moveTo(15.8, 8.2);
        needle.lineTo(13.4, 13.4);
        needle.lineTo(8.2, 15.8);
        needle.lineTo(10.6, 10.6);
        needle.closeSubpath();
        painter.drawPath(needle);
        break;
    }
    case Icon::Heart: {
        QPainterPath p;
        p.moveTo(12, 19.6);
        p.cubicTo(4.0, 14.6, 3.0, 9.0, 6.4, 6.6);
        p.cubicTo(8.6, 5.0, 11.0, 6.2, 12, 8.2);
        p.cubicTo(13.0, 6.2, 15.4, 5.0, 17.6, 6.6);
        p.cubicTo(21.0, 9.0, 20.0, 14.6, 12, 19.6);
        p.closeSubpath();
        painter.drawPath(p);
        break;
    }
    case Icon::Shield: {
        QPainterPath p;
        p.moveTo(12, 3.2);
        p.lineTo(19.4, 6.0);
        p.lineTo(19.4, 11.8);
        p.cubicTo(19.4, 16.4, 16.2, 19.4, 12, 20.8);
        p.cubicTo(7.8, 19.4, 4.6, 16.4, 4.6, 11.8);
        p.lineTo(4.6, 6.0);
        p.closeSubpath();
        painter.drawPath(p);
        painter.drawPath(path({{9.0, 11.8}, {11.4, 14.2}, {15.2, 9.6}}));
        break;
    }
    case Icon::Users: {
        painter.drawPath(circle(9.4, 8.4, 3.2));
        QPainterPath body;
        body.moveTo(3.6, 19.6);
        body.cubicTo(3.6, 15.8, 6.0, 13.4, 9.4, 13.4);
        body.cubicTo(12.8, 13.4, 15.2, 15.8, 15.2, 19.6);
        painter.drawPath(body);
        QPainterPath second;
        second.moveTo(16.2, 5.6);
        second.cubicTo(18.6, 6.0, 19.6, 8.4, 18.4, 10.6);
        painter.drawPath(second);
        QPainterPath secondBody;
        secondBody.moveTo(17.0, 13.6);
        secondBody.cubicTo(19.6, 14.2, 20.8, 16.6, 20.6, 19.6);
        painter.drawPath(secondBody);
        break;
    }
    case Icon::Clock: {
        painter.drawPath(circle(12, 12, 8.8));
        painter.drawPath(path({{12, 7.2}, {12, 12}, {15.6, 14.0}}));
        break;
    }
    case Icon::Search: {
        painter.drawPath(circle(10.6, 10.4, 6.4));
        painter.drawPath(path({{15.4, 15.2}, {20.4, 20.2}}));
        break;
    }
    case Icon::Check: {
        painter.drawPath(path({{4.6, 12.6}, {9.6, 17.6}, {19.4, 6.6}}));
        break;
    }
    case Icon::ArrowRight: {
        painter.drawPath(path({{4.4, 12}, {19.2, 12}}));
        painter.drawPath(path({{13.4, 6.2}, {19.2, 12}, {13.4, 17.8}}));
        break;
    }
    case Icon::ArrowLeft: {
        painter.drawPath(path({{19.6, 12}, {4.8, 12}}));
        painter.drawPath(path({{10.6, 6.2}, {4.8, 12}, {10.6, 17.8}}));
        break;
    }
    case Icon::ChevronRight: {
        painter.drawPath(path({{9.6, 5.6}, {16.0, 12}, {9.6, 18.4}}));
        break;
    }
    case Icon::ChevronLeft: {
        painter.drawPath(path({{14.4, 5.6}, {8.0, 12}, {14.4, 18.4}}));
        break;
    }
    case Icon::Lock: {
        painter.drawPath(roundRect(4.4, 10.4, 15.2, 10.0, 2.6));
        QPainterPath shackle;
        shackle.moveTo(7.8, 10.4);
        shackle.lineTo(7.8, 8.0);
        shackle.cubicTo(7.8, 5.2, 9.6, 3.6, 12, 3.6);
        shackle.cubicTo(14.4, 3.6, 16.2, 5.2, 16.2, 8.0);
        shackle.lineTo(16.2, 10.4);
        painter.drawPath(shackle);
        break;
    }
    case Icon::Flame: {
        QPainterPath p;
        p.moveTo(12, 20.6);
        p.cubicTo(7.6, 20.6, 5.0, 17.6, 5.0, 14.0);
        p.cubicTo(5.0, 10.4, 8.0, 8.6, 9.4, 5.0);
        p.cubicTo(9.8, 7.8, 10.8, 9.4, 12.2, 10.6);
        p.cubicTo(12.6, 8.4, 13.6, 6.6, 15.4, 4.6);
        p.cubicTo(15.4, 8.0, 19.0, 9.6, 19.0, 14.0);
        p.cubicTo(19.0, 17.6, 16.4, 20.6, 12, 20.6);
        p.closeSubpath();
        painter.drawPath(p);
        break;
    }
    case Icon::Star: {
        QPainterPath p;
        p.moveTo(12, 3.4);
        p.lineTo(14.6, 9.2);
        p.lineTo(20.8, 9.9);
        p.lineTo(16.1, 14.0);
        p.lineTo(17.5, 20.2);
        p.lineTo(12, 17.0);
        p.lineTo(6.5, 20.2);
        p.lineTo(7.9, 14.0);
        p.lineTo(3.2, 9.9);
        p.lineTo(9.4, 9.2);
        p.closeSubpath();
        painter.drawPath(p);
        break;
    }
    case Icon::Scale: {
        painter.drawPath(path({{12, 3.4}, {12, 20.4}}));
        painter.drawPath(path({{7.0, 20.4}, {17.0, 20.4}}));
        painter.drawPath(path({{4.6, 7.4}, {19.4, 7.4}}));
        QPainterPath left;
        left.moveTo(4.6, 7.4);
        left.lineTo(1.8, 13.4);
        left.cubicTo(2.8, 15.4, 6.4, 15.4, 7.4, 13.4);
        left.closeSubpath();
        painter.drawPath(left);
        QPainterPath right;
        right.moveTo(19.4, 7.4);
        right.lineTo(16.6, 13.4);
        right.cubicTo(17.6, 15.4, 21.2, 15.4, 22.2, 13.4);
        right.closeSubpath();
        painter.drawPath(right);
        painter.drawPath(circle(12, 7.4, 1.5));
        break;
    }
    case Icon::Leaf: {
        QPainterPath p;
        p.moveTo(5.0, 19.4);
        p.cubicTo(4.0, 12.0, 8.6, 5.4, 19.6, 4.4);
        p.cubicTo(20.6, 14.4, 15.0, 19.6, 8.0, 19.6);
        p.cubicTo(7.0, 19.6, 6.0, 19.6, 5.0, 19.4);
        p.closeSubpath();
        painter.drawPath(p);
        painter.drawPath(path({{6.4, 18.0}, {16.0, 8.4}}));
        break;
    }
    case Icon::Phone: {
        painter.drawPath(roundRect(7.0, 2.6, 10.0, 18.8, 2.6));
        painter.drawPath(path({{10.6, 5.4}, {13.4, 5.4}}));
        painter.drawPath(circle(12, 18.0, 0.9));
        break;
    }
    case Icon::Glasses: {
        painter.drawPath(circle(6.6, 13.4, 3.4));
        painter.drawPath(circle(17.4, 13.4, 3.4));
        painter.drawPath(path({{10.0, 12.6}, {14.0, 12.6}}));
        painter.drawPath(path({{3.2, 12.0}, {4.6, 8.4}, {8.0, 8.0}}));
        painter.drawPath(path({{20.8, 12.0}, {19.4, 8.4}, {16.0, 8.0}}));
        break;
    }
    case Icon::Globe: {
        painter.drawPath(circle(12, 12, 8.8));
        QPainterPath meridian;
        meridian.moveTo(12, 3.2);
        meridian.cubicTo(7.4, 7.4, 7.4, 16.6, 12, 20.8);
        meridian.cubicTo(16.6, 16.6, 16.6, 7.4, 12, 3.2);
        painter.drawPath(meridian);
        painter.drawPath(path({{3.4, 12}, {20.6, 12}}));
        break;
    }
    case Icon::Chat: {
        painter.drawPath(roundRect(3.4, 4.8, 17.2, 12.4, 3.4));
        painter.drawPath(path({{8.2, 17.2}, {7.4, 20.6}, {11.8, 17.2}}));
        painter.drawPath(path({{8.4, 9.4}, {8.4, 12.6}}));
        painter.drawPath(path({{12.0, 8.6}, {12.0, 12.6}}));
        painter.drawPath(path({{15.6, 10.4}, {15.6, 12.6}}));
        break;
    }
    case Icon::Coin: {
        painter.drawPath(circle(12, 12, 8.6));
        painter.drawPath(circle(12, 12, 3.4));
        painter.drawPath(path({{12, 3.4}, {12, 5.0}}));
        painter.drawPath(path({{12, 19.0}, {12, 20.6}}));
        break;
    }
    case Icon::Bell: {
        QPainterPath p;
        p.moveTo(6.2, 16.4);
        p.lineTo(6.2, 10.6);
        p.cubicTo(6.2, 7.2, 8.8, 4.6, 12, 4.6);
        p.cubicTo(15.2, 4.6, 17.8, 7.2, 17.8, 10.6);
        p.lineTo(17.8, 16.4);
        p.lineTo(19.4, 18.2);
        p.lineTo(4.6, 18.2);
        p.closeSubpath();
        painter.drawPath(p);
        painter.drawPath(path({{10.0, 19.8}, {12.0, 21.2}, {14.0, 19.8}}));
        break;
    }
    case Icon::Filter: {
        painter.drawPath(path({{4.0, 6.0}, {20.0, 6.0}, {14.0, 13.0}, {14.0, 19.6}, {10.0, 17.4}, {10.0, 13.0}}, true));
        break;
    }
    case Icon::Calendar: {
        painter.drawPath(roundRect(3.6, 5.4, 16.8, 14.6, 2.6));
        painter.drawPath(path({{3.6, 10.0}, {20.4, 10.0}}));
        painter.drawPath(path({{8.6, 3.4}, {8.6, 7.0}}));
        painter.drawPath(path({{15.4, 3.4}, {15.4, 7.0}}));
        painter.drawPath(circle(8.8, 14.2, 0.9));
        painter.drawPath(circle(12.0, 14.2, 0.9));
        break;
    }
    case Icon::Play: {
        QPainterPath p;
        p.moveTo(8.4, 5.6);
        p.lineTo(18.8, 12.0);
        p.lineTo(8.4, 18.4);
        p.closeSubpath();
        painter.drawPath(p);
        break;
    }
    case Icon::Refresh: {
        QPainterPath p;
        p.arcMoveTo(QRectF(4.4, 4.4, 15.2, 15.2), 70);
        p.arcTo(QRectF(4.4, 4.4, 15.2, 15.2), 70, -300);
        painter.drawPath(p);
        painter.drawPath(path({{16.6, 2.6}, {16.6, 7.4}, {11.8, 7.4}}));
        break;
    }
    case Icon::Info: {
        painter.drawPath(circle(12, 12, 8.8));
        painter.drawPath(path({{12, 11.0}, {12, 16.6}}));
        painter.setBrush(color);
        painter.drawPath(circle(12, 7.8, 1.1));
        painter.setBrush(Qt::NoBrush);
        break;
    }
    }

    painter.restore();
}

void paintOn(QPainter &painter, Icon icon, const QRectF &box, const QColor &color,
             qreal stroke)
{
    paint(painter, icon, box, color, stroke);
}

QPixmap pixmap(Icon icon, int size, const QColor &color, qreal stroke, qreal dpr)
{
    QPixmap pm(QSize(size, size) * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing, true);
    paint(p, icon, QRectF(0, 0, size, size), color, stroke);
    p.end();
    return pm;
}

QIcon icon(Icon which, const QColor &color, int size)
{
    QIcon result;
    for (qreal ratio : {1.0, 1.5, 2.0})
        result.addPixmap(pixmap(which, size, color, 1.8, ratio));
    return result;
}

void paintCoin(QPainter &painter, const QRectF &box)
{
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0xF2, 0xB5, 0x2A));
    painter.drawEllipse(box);
    painter.setBrush(QColor(0xD4, 0x93, 0x12));
    const qreal r = box.width() * 0.22;
    painter.drawEllipse(box.center(), r, r);
    painter.restore();
}

void paintDots(QPainter &painter, const QRectF &box, const QColor &color, int count,
               int active)
{
    painter.save();
    painter.setRenderHint(QPainter::Antialiasing, true);
    const qreal d = 7.0;
    const qreal gap = 8.0;
    qreal x = box.left();
    for (int i = 0; i < count; ++i) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(i == active ? color : color.lighter(160));
        painter.drawEllipse(QRectF(x, box.center().y() - d / 2, d, d));
        x += d + gap;
    }
    painter.restore();
}

}  // namespace Icons