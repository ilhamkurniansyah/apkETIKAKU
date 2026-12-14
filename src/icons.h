#pragma once

#include <QColor>
#include <QIcon>
#include <QRectF>
#include <QString>

class QPainter;

// One drawn stroke set for the whole app: 24x24 grid, 1.8 unit strokes, round
// caps and joins. Nothing here comes from an emoji or a system icon font.
enum class Icon {
    Home,
    Book,
    Quiz,
    Simulate,
    Target,
    Trophy,
    Sparkle,
    Compass,
    Heart,
    Shield,
    Users,
    Clock,
    Search,
    Check,
    ArrowRight,
    ArrowLeft,
    ChevronRight,
    ChevronLeft,
    Lock,
    Flame,
    Star,
    Scale,
    Leaf,
    Phone,
    Glasses,
    Globe,
    Chat,
    Coin,
    Bell,
    Filter,
    Calendar,
    Play,
    Refresh,
    Info,
};

namespace Icons {

void paint(QPainter &painter, Icon icon, const QRectF &box, const QColor &color,
           qreal stroke = 1.8);

void paintOn(QPainter &painter, Icon icon, const QRectF &box, const QColor &color,
             qreal stroke = 1.8);

QPixmap pixmap(Icon icon, int size, const QColor &color, qreal stroke = 1.8,
               qreal dpr = 2.0);

QIcon icon(Icon icon, const QColor &color, int size = 20);

// Small drawn glyphs that are not part of the line set.
void paintCoin(QPainter &painter, const QRectF &box);
void paintDots(QPainter &painter, const QRectF &box, const QColor &color, int count,
               int active);

}  // namespace Icons