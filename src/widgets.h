#pragma once

#include <QAbstractButton>
#include <QFrame>
#include <QLabel>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QWidget>

#include "icons.h"
#include "theme.h"

class QHBoxLayout;

// Soft elevation used by every card: a hairline plus two low-alpha bands drawn
// with rounded rects, so no per-widget graphics effect is needed.
void paintShadow(QPainter &painter, const QRectF &box, qreal radius);

class Card : public QFrame
{
    Q_OBJECT
public:
    explicit Card(QWidget *parent = nullptr);
    QVBoxLayout *body() const { return m_body; }
    void setPadding(int px);
    void setRadius(int px);
    void setTint(const QColor &color);
    void setBorder(const QColor &color);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QVBoxLayout *m_body = nullptr;
    int m_padding = 20;
    int m_radius = 16;
    QColor m_tint;
    QColor m_border;
};

class IconBadge : public QWidget
{
    Q_OBJECT
public:
    IconBadge(Icon icon, const QColor &tint, const QColor &ink, int size = 44,
              QWidget *parent = nullptr);
    void setIcon(Icon icon);
    void setColors(const QColor &tint, const QColor &ink);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Icon m_icon;
    QColor m_tint;
    QColor m_ink;
    int m_size;
};

class PrimaryButton : public QAbstractButton
{
    Q_OBJECT
public:
    explicit PrimaryButton(const QString &text, QWidget *parent = nullptr);
    void setCompact(bool compact);
    void setTone(const QColor &fill, const QColor &textColor);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    bool m_hover = false;
    bool m_compact = false;
    QColor m_fill;
    QColor m_text;
};

class GhostButton : public QAbstractButton
{
    Q_OBJECT
public:
    explicit GhostButton(const QString &text, QWidget *parent = nullptr);
    void setCompact(bool compact);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    bool m_hover = false;
    bool m_compact = false;
};

// Text link with a trailing arrow, used for "Baca materi →".
class LinkButton : public QAbstractButton
{
    Q_OBJECT
public:
    explicit LinkButton(const QString &text, bool withArrow = true,
                        QWidget *parent = nullptr);
    void setColor(const QColor &color);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    bool m_hover = false;
    bool m_arrow = true;
    QColor m_color;
};

class ChipButton : public QAbstractButton
{
    Q_OBJECT
public:
    explicit ChipButton(const QString &text, QWidget *parent = nullptr);
    void setActive(bool active);
    bool isActive() const { return m_active; }
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    bool m_active = false;
    bool m_hover = false;
};

class SegmentControl : public QWidget
{
    Q_OBJECT
public:
    explicit SegmentControl(const QStringList &items, QWidget *parent = nullptr);
    void setCurrent(int index);
    int current() const { return m_current; }
    QSize sizeHint() const override;

signals:
    void changed(int index);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    int indexAt(const QPoint &pos) const;

    QStringList m_items;
    int m_current = 0;
    int m_hover = -1;
};

class ProgressBar : public QWidget
{
    Q_OBJECT
public:
    explicit ProgressBar(QWidget *parent = nullptr);
    void setValue(int percent);
    void setColors(const QColor &fill, const QColor &track);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    int m_value = 0;
    QColor m_fill;
    QColor m_track;
};

class Ring : public QWidget
{
    Q_OBJECT
public:
    explicit Ring(QWidget *parent = nullptr);
    void setValue(int percent);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    int m_value = 60;
};

class StatTile : public QWidget
{
    Q_OBJECT
public:
    StatTile(const QString &label, const QString &value, const QString &note,
             const QColor &chipTint, const QColor &chipText, QWidget *parent = nullptr);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_label;
    QString m_value;
    QString m_note;
    QColor m_chipTint;
    QColor m_chipText;
};

class Avatar : public QWidget
{
    Q_OBJECT
public:
    explicit Avatar(const QString &name, int size = 34, QWidget *parent = nullptr);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_initials;
    int m_size;
};

class CoinPill : public QWidget
{
    Q_OBJECT
public:
    explicit CoinPill(int points, QWidget *parent = nullptr);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_text;
};

class LogoMark : public QWidget
{
    Q_OBJECT
public:
    explicit LogoMark(int size = 34, bool onDark = false, QWidget *parent = nullptr);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    int m_size;
    bool m_onDark;
};

class SparkleChip : public QWidget
{
    Q_OBJECT
public:
    explicit SparkleChip(const QString &text, QWidget *parent = nullptr);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_text;
};

class Eyebrow : public QWidget
{
    Q_OBJECT
public:
    explicit Eyebrow(const QString &text, const QColor &color = Tok::Mint(),
                     QWidget *parent = nullptr);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_text;
    QColor m_color;
};

// Flat vector scenes drawn from the app palette, one per topic.
class Illustration : public QWidget
{
    Q_OBJECT
public:
    enum Scene { Study, Exam, Teamwork, Queue, Road, Digital };
    explicit Illustration(Scene scene, QWidget *parent = nullptr);
    void setScene(Scene scene);
    void setHeight(int px);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Scene m_scene;
    int m_height = 200;
};

class Divider : public QWidget
{
    Q_OBJECT
public:
    explicit Divider(QWidget *parent = nullptr);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent *event) override;
};

// Page container: a scroll area whose content is capped to a readable width.
class ScrollPage : public QScrollArea
{
    Q_OBJECT
public:
    explicit ScrollPage(QWidget *parent = nullptr);
    QVBoxLayout *content() const { return m_layout; }
    QWidget *contentWidget() const { return m_content; }
    void setNarrow(bool narrow);
    bool isNarrow() const { return m_narrow; }

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    QWidget *m_content = nullptr;
    QVBoxLayout *m_layout = nullptr;
    bool m_narrow = false;
};

QHBoxLayout *row(int spacing = 12);

QLabel *text(const QString &value, int size = Type::Body,
             QFont::Weight weight = QFont::Normal, const QColor &color = Tok::Ink(),
             QWidget *parent = nullptr);

QLabel *wrapped(const QString &value, int size = Type::Body,
                QFont::Weight weight = QFont::Normal, const QColor &color = Tok::InkSoft(),
                QWidget *parent = nullptr);

QLabel *labelled(const QString &value, int size = Type::Tiny,
                 QFont::Weight weight = QFont::Bold, const QColor &color = Tok::InkMuted(),
                 QWidget *parent = nullptr);