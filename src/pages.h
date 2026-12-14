#pragma once

#include <functional>

#include "data.h"
#include "widgets.h"

enum class Page {
    Beranda,
    Masuk,
    Daftar,
    Dasbor,
    Materi,
    MateriDetail,
    Kuis,
    KuisHasil,
    Simulasi,
    SimulasiDetail,
    SimulasiHasil,
    Tantangan,
    Poin,
    Leaderboard,
    Profil
};

struct Router {
    std::function<void(Page)> go;
    std::function<void(const QString &)> openLesson;
    std::function<void(const QString &)> openSimulation;
    std::function<void(const QString &, int)> finishSimulation;
    std::function<void(int, int)> finishQuiz;
    std::function<void()> signIn;
    std::function<void()> signOut;
    std::function<bool()> signedIn;
    std::function<QString()> currentLesson;
    std::function<QString()> currentSimulation;
    std::function<int()> lastSimulationChoice;
};

// A card that behaves like one big button. Used for lesson and simulation
// previews, where the whole tile is the target instead of a single link.
class ClickCard : public Card
{
public:
    using Card::Card;
    std::function<void()> onClick;

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    bool m_pressed = false;
};

// A category pill that can be clicked to filter a catalogue.
class ChipBadge : public QWidget
{
public:
    explicit ChipBadge(const Category &category, QWidget *parent = nullptr);
    std::function<void()> onClick;
    void setSelected(bool selected);
    bool isSelected() const { return m_selected; }

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    void refresh();
    Category m_category;
    bool m_selected = false;
};

namespace Pages {

QLabel *h1(const QString &value);
QLabel *h2(const QString &value);
QLabel *h3(const QString &value);
QLabel *body(const QString &value);
QLabel *muted(const QString &value);
QLabel *meta(const QString &value);

Card *plainCard(int padding = 22);
Card *tintCard(const QColor &tint, int padding = 22);
ClickCard *lessonCard(const Lesson &lesson, std::function<void()> open);
ClickCard *simulationCard(const Simulation &simulation, std::function<void()> open);
QWidget *sectionTitle(const QString &eyebrow, const QString &title,
                      const QString &subtitle = QString());
QWidget *pageHeader(const QString &eyebrow, const QString &title, const QString &subtitle,
                    const QString &meta = QString());
ChipBadge *categoryChip(const Category &category);
Category categoryFor(const QString &key);

QWidget *beranda(const Router &router);
QWidget *masuk(const Router &router);
QWidget *daftar(const Router &router);
QWidget *dasbor(const Router &router);
QWidget *materi(const Router &router);
QWidget *materiDetail(const Router &router);
QWidget *kuis(const Router &router);
QWidget *kuisHasil(const Router &router);
QWidget *simulasi(const Router &router);
QWidget *simulasiDetail(const Router &router);
QWidget *simulasiHasil(const Router &router);
QWidget *tantangan(const Router &router);
QWidget *poin(const Router &router);
QWidget *leaderboard(const Router &router);
QWidget *profil(const Router &router);

}  // namespace Pages