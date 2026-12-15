#include "pages.h"

#include "state.h"

#include <QMessageBox>

#include <QGridLayout>
#include <QHBoxLayout>
#include <QPainter>
#include <QVBoxLayout>

namespace Pages {

namespace {

// Small calendar for the challenge page. Draws the December grid with the
// days that carry a completed challenge filled in.
class MonthGrid : public QWidget
{
public:
    explicit MonthGrid(QWidget *parent = nullptr) : QWidget(parent)
    {
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        setFixedHeight(Theme::px(210));
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        static const QStringList names = {QStringLiteral("S"), QStringLiteral("S"),
                                          QStringLiteral("R"), QStringLiteral("K"),
                                          QStringLiteral("J"), QStringLiteral("S"),
                                          QStringLiteral("S")};
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);

        const qreal cell = width() / 7.0;
        const qreal rowH = (height() - Theme::px(26)) / 6.0;

        p.setPen(Tok::InkFaint());
        p.setFont(Theme::label(Type::Tiny, QFont::Bold));
        for (int i = 0; i < 7; ++i)
            p.drawText(QRectF(i * cell, 0, cell, Theme::px(22)), Qt::AlignCenter,
                       names.at(i));

        // December 2026 starts on a Tuesday.
        const int firstColumn = 2;
        const int days = 31;
        const int today = 13;
        QVector<int> marked;
        const int streak = State::instance().streak();
        for (int day = qMax(1, today - streak + 1); day <= today; ++day)
            marked.append(day);

        for (int day = 1; day <= days; ++day) {
            const int slot = firstColumn + day - 1;
            const int col = slot % 7;
            const int rowIndex = slot / 7;
            const QRectF box(col * cell + Theme::px(2),
                             Theme::px(26) + rowIndex * rowH + Theme::px(2),
                             cell - Theme::px(4), rowH - Theme::px(4));

            if (day == today) {
                p.setPen(Qt::NoPen);
                p.setBrush(Tok::Ink());
                p.drawRoundedRect(box, Theme::px(9), Theme::px(9));
                p.setPen(Qt::white);
            } else if (marked.contains(day)) {
                p.setPen(Qt::NoPen);
                p.setBrush(Tok::MintSoft());
                p.drawRoundedRect(box, Theme::px(9), Theme::px(9));
                p.setPen(Tok::Mint());
            } else {
                p.setPen(Tok::InkMuted());
            }
            p.setFont(Theme::font(Type::Small, day == today ? QFont::Bold : QFont::Medium));
            p.drawText(box, Qt::AlignCenter, QString::number(day));
        }
    }
};

// A row of clickable items for settings.
class ClickableRow : public QWidget
{
public:
    std::function<void()> onClick;

protected:
    void mousePressEvent(QMouseEvent *) override
    {
        if (onClick)
            onClick();
    }
    void enterEvent(QEnterEvent *) override { setCursor(Qt::PointingHandCursor); }
    void leaveEvent(QEvent *) override { unsetCursor(); }
};

QWidget *streakCard()
{
    auto *card = plainCard(26);
    card->setTint(Tok::Ink());
    card->body()->setSpacing(Theme::px(18));

    auto *top = row(16);
    auto *flame = new IconBadge(Icon::Flame, QColor(255, 255, 255, 30), Tok::Accent(), 46);
    top->addWidget(flame, 0, Qt::AlignVCenter);

    auto *copy = new QVBoxLayout();
    copy->setContentsMargins(0, 0, 0, 0);
    copy->setSpacing(Theme::px(3));
    copy->addWidget(labelled(QStringLiteral("Streak saat ini"), Type::Tiny, QFont::Bold, QColor(0x5E, 0xE0, 0xB8)));
    auto *big = row(8);
    big->addWidget(text(QString::number(State::instance().streak()), Type::Display,
                        QFont::ExtraBold, Qt::white));
    auto *unit = new QVBoxLayout();
    unit->setContentsMargins(0, 0, 0, 0);
    unit->setSpacing(0);
    unit->addStretch(1);
    unit->addWidget(text(QStringLiteral("hari berturut-turut"), Type::Small, QFont::Medium,
                         QColor(0xC6, 0xD6, 0xE6)));
    unit->addStretch(1);
    big->addLayout(unit);
    big->addStretch(1);
    copy->addLayout(big);
    top->addLayout(copy, 1);
    card->body()->addLayout(top);

    auto *week = row(8);
    const QStringList labels = {QStringLiteral("S"), QStringLiteral("S"), QStringLiteral("R"),
                                QStringLiteral("K"), QStringLiteral("J"), QStringLiteral("S"),
                                QStringLiteral("S")};
    const int doneCount = qMin(5, State::instance().streak());
    for (int i = 0; i < labels.size(); ++i) {
        auto *day = new QWidget();
        day->setFixedHeight(Theme::px(46));
        auto *box = new QVBoxLayout(day);
        box->setContentsMargins(0, 0, 0, 0);
        box->setSpacing(Theme::px(4));
        auto *dot = new QWidget();
        dot->setFixedSize(Theme::px(26), Theme::px(26));
        const bool done = i < doneCount;
        dot->setStyleSheet(QStringLiteral("background: %1; border-radius: 13px;")
                               .arg(done ? Tok::Mint().name()
                                         : QStringLiteral("rgba(255,255,255,0.14)")));
        dot->setAttribute(Qt::WA_StyledBackground, true);
        box->addWidget(dot, 0, Qt::AlignHCenter);
        auto *label = text(labels.at(i), Type::Tiny, QFont::Medium,
                           done ? QColor(0x5E, 0xE0, 0xB8) : QColor(0x9F, 0xB4, 0xC8));
        box->addWidget(label, 0, Qt::AlignHCenter);
        week->addWidget(day, 1);
    }
    card->body()->addLayout(week);

    QLabel *note = text(QStringLiteral("%1 hari lagi untuk mencapai rekor sembilan hari.")
                            .arg(qMax(0, 9 - State::instance().streak())),
                        Type::Small, QFont::Normal, QColor(0xC6, 0xD6, 0xE6));
    note->setWordWrap(true);
    card->body()->addWidget(note);
    return card;
}

QWidget *challengeRow(const Challenge &challenge, int index,
                      const Router &router)
{
    const bool done = State::instance().challengeDone(index);
    auto *card = plainCard(20);
    card->body()->setSpacing(Theme::px(8));
    if (done) {
        card->setTint(Tok::MintSoft());
        card->setBorder(Tok::MintLine());
    }

    auto *top = row(12);
    auto *mark = new IconBadge(done ? Icon::Check : Icon::Target,
                               done ? QColor(255, 255, 255, 210) : Tok::SurfaceAlt(),
                               done ? Tok::Mint() : Tok::InkMuted(), 32);
    top->addWidget(mark, 0, Qt::AlignTop);

    auto *copy = new QVBoxLayout();
    copy->setContentsMargins(0, 0, 0, 0);
    copy->setSpacing(Theme::px(3));
    copy->addWidget(labelled(QStringLiteral("Tantangan %1").arg(index + 1), Type::Tiny,
                             QFont::Bold, done ? Tok::Mint() : Tok::InkMuted()));
    QLabel *title = text(challenge.title, Type::Subhead, QFont::Bold, Tok::Ink());
    title->setWordWrap(true);
    copy->addWidget(title);
    QLabel *desc = text(challenge.description, Type::Small, QFont::Normal, Tok::InkSoft());
    desc->setWordWrap(true);
    copy->addWidget(desc);
    top->addLayout(copy, 1);

    auto *reward = new QWidget();
    reward->setFixedHeight(Theme::px(28));
    auto *rewardRow = row(6);
    rewardRow->setContentsMargins(Theme::px(10), 0, Theme::px(12), 0);
    rewardRow->addWidget(new IconBadge(Icon::Star, Tok::AccentSoft(), Tok::Peach(), 18));
    rewardRow->addWidget(text(QStringLiteral("+%1").arg(challenge.reward), Type::Tiny, QFont::Bold,
                              Tok::Peach()));
    reward->setLayout(rewardRow);
    reward->setStyleSheet(QStringLiteral("background: %1; border-radius: %2px;")
                              .arg(Tok::AccentSoft().name(), QString::number(Theme::px(14))));
    reward->setAttribute(Qt::WA_StyledBackground, true);
    top->addWidget(reward, 0, Qt::AlignTop);
    card->body()->addLayout(top);

    auto *bottom = row(10);
    auto *bar = new ProgressBar();
    bar->setValue(done ? 100 : 0);
    bar->setColors(done ? Tok::Mint() : Tok::Accent(),
                   done ? Tok::MintLine() : QColor(0xF6, 0xE6, 0xD2));
    bar->setFixedHeight(Theme::px(6));
    bottom->addWidget(bar, 1);
    QLabel *count = text(QStringLiteral("%1/1").arg(done ? 1 : 0),
                         Type::Tiny, QFont::Bold,
                         done ? Tok::Mint() : Tok::InkMuted());
    bottom->addWidget(count, 0, Qt::AlignVCenter);
    auto *toggle = new GhostButton(done ? QStringLiteral("Selesai")
                                        : QStringLiteral("Tandai selesai"));
    toggle->setCompact(true);
    toggle->setEnabled(!done);
    QObject::connect(toggle, &QAbstractButton::clicked, toggle,
                     [router, index, reward = challenge.reward] {
                         State::instance().completeChallenge(index, reward);
                         router.go(Page::Tantangan);
                     });
    bottom->addWidget(toggle, 0, Qt::AlignVCenter);
    card->body()->addLayout(bottom);

    return card;
}

QWidget *historyRow(const QString &date, const QString &title, int points)
{
    auto *line = row(12);
    auto *dot = new QWidget();
    dot->setFixedSize(Theme::px(8), Theme::px(8));
    dot->setStyleSheet(QStringLiteral("background: %1; border-radius: 4px;").arg(Tok::Mint().name()));
    dot->setAttribute(Qt::WA_StyledBackground, true);
    line->addWidget(dot, 0, Qt::AlignTop);
    auto *copy = new QVBoxLayout();
    copy->setContentsMargins(0, 0, 0, 0);
    copy->setSpacing(Theme::px(2));
    copy->addWidget(text(title, Type::Small, QFont::DemiBold, Tok::Ink()));
    copy->addWidget(meta(date));
    line->addLayout(copy, 1);
    line->addWidget(text(QStringLiteral("+%1").arg(points), Type::Tiny, QFont::Bold, Tok::Mint()),
                    0, Qt::AlignVCenter);
    auto *host = new QWidget();
    host->setLayout(line);
    return host;
}

}  // namespace

// ---------------------------------------------------------------- Tantangan

QWidget *tantangan(const Router &router)
{
    auto *page = new QWidget();
    auto *outer = new QHBoxLayout(page);
    outer->setContentsMargins(Theme::px(44), Theme::px(26), Theme::px(44), Theme::px(44));
    auto *holder = new QWidget();
    holder->setMaximumWidth(Theme::px(1120));
    auto *col = new QVBoxLayout(holder);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(Theme::px(20));
    outer->addStretch(1);
    outer->addWidget(holder, 200);
    outer->addStretch(1);

    col->addWidget(pageHeader(QStringLiteral("Tantangan harian"),
                              QStringLiteral("Hal baik hari ini, kebiasaan baik esok."),
                              QStringLiteral("Tiga tantangan ringan setiap hari. Selesaikan semuanya "
                                             "untuk menjaga streak dan mengumpulkan poin."),
                              QStringLiteral("Desember 2026 · hari ke-13")));

    auto *split = row(22);

    auto *left = new QVBoxLayout();
    left->setContentsMargins(0, 0, 0, 0);
    left->setSpacing(Theme::px(16));
    left->addWidget(streakCard());

    auto *listHead = row(10);
    listHead->addWidget(text(QStringLiteral("Tantangan hari ini"), Type::Headline, QFont::Bold,
                             Tok::Ink()), 1);
    int todayDone = 0;
    int todayPoints = 0;
    for (int i = 0; i < 3 && i < Data::challenges().size(); ++i) {
        if (State::instance().challengeDone(i)) {
            ++todayDone;
            todayPoints += Data::challenges().at(i).reward;
        }
    }
    auto *progress = text(QStringLiteral("%1 dari 3 selesai").arg(todayDone),
                          Type::Small, QFont::DemiBold, Tok::Mint());
    listHead->addWidget(progress, 0, Qt::AlignVCenter);
    auto *listHeadHost = new QWidget();
    listHeadHost->setLayout(listHead);
    left->addWidget(listHeadHost);

    int i = 0;
    for (const Challenge &challenge : Data::challenges()) {
        left->addWidget(challengeRow(challenge, i, router));
        ++i;
    }
    left->addStretch(1);

    auto *right = new QVBoxLayout();
    right->setContentsMargins(0, 0, 0, 0);
    right->setSpacing(Theme::px(16));

    auto *calendar = plainCard(22);
    calendar->body()->setSpacing(Theme::px(12));
    auto *calHead = row(10);
    calHead->addWidget(new IconBadge(Icon::Calendar, Tok::SurfaceAlt(), Tok::InkMuted(), 30));
    auto *calCopy = new QVBoxLayout();
    calCopy->setContentsMargins(0, 0, 0, 0);
    calCopy->setSpacing(Theme::px(1));
    calCopy->addWidget(text(QStringLiteral("Desember 2026"), Type::Subhead, QFont::Bold, Tok::Ink()));
    calCopy->addWidget(meta(QStringLiteral("11 hari aktif")));
    calHead->addLayout(calCopy, 1);
    calendar->body()->addLayout(calHead);
    calendar->body()->addWidget(new MonthGrid());

    auto *legend = row(12);
    auto *legendDot = new QWidget();
    legendDot->setFixedSize(Theme::px(8), Theme::px(8));
    legendDot->setStyleSheet(QStringLiteral("background: %1; border-radius: 4px;").arg(Tok::Mint().name()));
    legendDot->setAttribute(Qt::WA_StyledBackground, true);
    legend->addWidget(legendDot, 0, Qt::AlignVCenter);
    legend->addWidget(meta(QStringLiteral("Hari dengan tantangan selesai")), 1);
    calendar->body()->addLayout(legend);
    right->addWidget(calendar);

    auto *points = plainCard(22);
    points->setTint(QColor(0xFF, 0xF9, 0xF1));
    points->setBorder(Tok::WarnLine());
    points->body()->setSpacing(Theme::px(8));
    auto *pointsTop = row(10);
    pointsTop->addWidget(new IconBadge(Icon::Coin, Tok::AccentSoft(), Tok::Peach(), 32));
    pointsTop->addWidget(labelled(QStringLiteral("Poin hari ini"), Type::Tiny, QFont::Bold,
                                  Tok::Peach()), 1);
    points->body()->addLayout(pointsTop);
    points->body()->addWidget(meta(QStringLiteral("Satu tantangan lagi bernilai +30 poin.")));
    right->addWidget(points);

    auto *history = plainCard(22);
    history->body()->setSpacing(Theme::px(12));
    history->body()->addWidget(labelled(QStringLiteral("Jejak kebiasaan"), Type::Tiny, QFont::Bold,
                                        Tok::InkMuted()));
    history->body()->addWidget(historyRow(QStringLiteral("Hari ini · 13 Des"),
                                          QStringLiteral("Tersenyum kepada lima orang"), 30));
    history->body()->addWidget(new Divider());
    history->body()->addWidget(historyRow(QStringLiteral("12 Des"),
                                          QStringLiteral("Menahan pintu lift"), 30));
    history->body()->addWidget(new Divider());
    history->body()->addWidget(historyRow(QStringLiteral("11 Des"),
                                          QStringLiteral("Memberi kabar ke teman"), 30));
    auto *allHistory = new LinkButton(QStringLiteral("Lihat semua riwayat"));
    allHistory->setColor(Tok::InkSoft());
    QObject::connect(allHistory, &QAbstractButton::clicked, allHistory, [] {
        QStringList lines;
        for (int i = 0; i < Data::challenges().size(); ++i)
            if (State::instance().challengeDone(i))
                lines << QStringLiteral("• %1 (+%2)").arg(Data::challenges().at(i).title)
                             .arg(Data::challenges().at(i).reward);
        QMessageBox::information(nullptr, QStringLiteral("Jejak kebiasaan"),
                                 lines.isEmpty() ? QStringLiteral("Belum ada tantangan selesai.")
                                                 : lines.join(QLatin1Char('\n')));
    });
    history->body()->addWidget(allHistory, 0, Qt::AlignLeft);
    right->addWidget(history);
    right->addStretch(1);

    split->addLayout(left, 7);
    split->addLayout(right, 4);

    auto *splitHost = new QWidget();
    splitHost->setLayout(split);
    col->addWidget(splitHost);

    // Closing
    auto *closing = plainCard(24);
    closing->setTint(Tok::MintSoft());
    closing->setBorder(Tok::MintLine());
    auto *closingRow = row(18);
    auto *closingCopy = new QVBoxLayout();
    closingCopy->setContentsMargins(0, 0, 0, 0);
    closingCopy->setSpacing(Theme::px(4));
    closingCopy->addWidget(text(QStringLiteral("Perjalanan baikmu, terlihat di sini."),
                                Type::Headline, QFont::Bold, Tok::Ink()));
    closingCopy->addWidget(body(QStringLiteral("Poin dan streak bukan tujuan akhir — hanya cara "
                                               "mengingat kebiasaan yang kamu bangun.")));
    closingRow->addLayout(closingCopy, 1);
    auto *toPoin = new PrimaryButton(QStringLiteral("Lihat pencapaian"));
    QObject::connect(toPoin, &QAbstractButton::clicked, toPoin, [router] { router.go(Page::Poin); });
    closingRow->addWidget(toPoin, 0, Qt::AlignVCenter);
    closing->body()->addLayout(closingRow);
    col->addWidget(closing);

    return page;
}

// ---------------------------------------------------------------- Poin

QWidget *poin(const Router &router)
{
    auto *page = new QWidget();
    auto *outer = new QHBoxLayout(page);
    outer->setContentsMargins(Theme::px(44), Theme::px(26), Theme::px(44), Theme::px(44));
    auto *holder = new QWidget();
    holder->setMaximumWidth(Theme::px(1120));
    auto *col = new QVBoxLayout(holder);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(Theme::px(20));
    outer->addStretch(1);
    outer->addWidget(holder, 200);
    outer->addStretch(1);

    col->addWidget(pageHeader(QStringLiteral("Poin & pencapaian"),
                              QStringLiteral("Perjalanan baikmu, terlihat di sini."),
                              QStringLiteral("Setiap materi, kuis, dan tantangan yang selesai menambah "
                                             "poin. Pencapaian terbuka saat kebiasaanmu menetap.")));

    // Totals
    auto *totals = plainCard(28);
    totals->setTint(QColor(0xF2, 0xFA, 0xF6));
    totals->setBorder(QColor(0xDC, 0xEF, 0xE5));
    auto *totalsRow = row(30);

    auto *big = new QVBoxLayout();
    big->setContentsMargins(0, 0, 0, 0);
    big->setSpacing(Theme::px(4));
    big->addWidget(labelled(QStringLiteral("Total poin"), Type::Tiny, QFont::Bold, Tok::Mint()));
    big->addWidget(text(QString::number(State::instance().points()), Type::Display,
                        QFont::ExtraBold, Tok::Ink()));
    big->addWidget(meta(QStringLiteral("peringkat %1 dari 240")
                            .arg(State::instance().leaderRank())));
    totalsRow->addLayout(big, 3);

    auto *level = new QVBoxLayout();
    level->setContentsMargins(0, 0, 0, 0);
    level->setSpacing(Theme::px(8));
    auto *levelTop = row(10);
    levelTop->addWidget(new IconBadge(Icon::Trophy, Tok::WarnSoft(), Tok::Gold(), 36));
    auto *levelCopy = new QVBoxLayout();
    levelCopy->setContentsMargins(0, 0, 0, 0);
    levelCopy->setSpacing(Theme::px(1));
    levelCopy->addWidget(labelled(QStringLiteral("Level %1").arg(State::instance().level()),
                                  Type::Tiny, QFont::Bold, Tok::Gold()));
    levelCopy->addWidget(text(State::instance().levelName(), Type::Headline,
                              QFont::Bold, Tok::Ink()));
    levelTop->addLayout(levelCopy, 1);
    level->addLayout(levelTop);
    auto *levelBar = new ProgressBar();
    levelBar->setValue(State::instance().points() % 400 * 100 / 400);
    levelBar->setColors(Tok::Gold(), QColor(0xF1, 0xE6, 0xCB));
    level->addWidget(levelBar);
    level->addWidget(meta(QStringLiteral("%1 poin lagi menuju Level %2")
                              .arg(400 - State::instance().points() % 400)
                              .arg(State::instance().level() + 1)));
    totalsRow->addLayout(level, 3);

    auto *statBox = new QVBoxLayout();
    statBox->setContentsMargins(0, 0, 0, 0);
    statBox->setSpacing(Theme::px(8));
    struct Mini { int value; QString label; };
    const QVector<Mini> minis = {
        {State::instance().lessonsCompleted(), QStringLiteral("Materi selesai")},
        {State::instance().quizzesCompleted(), QStringLiteral("Kuis dikerjakan")},
        {State::instance().challengesCompleted(), QStringLiteral("Tantangan")},
        };
    for (const auto &m : minis) {
        auto *line = row(10);
        line->addWidget(text(QString::number(m.value), Type::Headline, QFont::Bold, Tok::Ink()));
        line->addWidget(meta(m.label), 1);
        statBox->addLayout(line);
    }
    totalsRow->addLayout(statBox, 2);
    totals->body()->addLayout(totalsRow);
    col->addWidget(totals);

    // Achievements
    int unlocked = 0;
    for (const Achievement &a : Data::achievements())
        if (a.unlocked)
            ++unlocked;
    auto *achHead = row(12);
    achHead->addWidget(sectionTitle(QStringLiteral("Pencapaian"),
                                    QStringLiteral("Koleksi pencapaian"),
                                    QStringLiteral("%1 dari %2 sudah terbuka.")
                                        .arg(unlocked)
                                        .arg(Data::achievements().size())), 1);
    auto *filter = new GhostButton(QStringLiteral("Semua"));
    filter->setCompact(true);
    achHead->addWidget(filter, 0, Qt::AlignBottom);
    auto *achHeadHost = new QWidget();
    achHeadHost->setLayout(achHead);
    col->addWidget(achHeadHost);

    auto *grid = new QGridLayout();
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(Theme::px(16));
    grid->setVerticalSpacing(Theme::px(16));
    int index = 0;
    QVector<Card *> achievementCards;
    bool onlyUnlocked = false;
    for (const Achievement &a : Data::achievements()) {
        auto *card = plainCard(20);
        achievementCards.append(card);
        card->body()->setSpacing(Theme::px(8));
        if (!a.unlocked) {
            card->setTint(Tok::SurfaceAlt());
            card->body()->setEnabled(false);
        }
        auto *top = row(10);
        top->addWidget(new IconBadge(a.secret ? Icon::Lock : (a.unlocked ? Icon::Star : Icon::Lock),
                                     a.unlocked ? Tok::WarnSoft() : QColor(0xEC, 0xF1, 0xF6),
                                     a.unlocked ? Tok::Gold() : Tok::InkFaint(), 34));
        top->addStretch(1);
        top->addWidget(labelled(a.unlocked ? QStringLiteral("Terbuka")
                                           : QStringLiteral("Terkunci"),
                                Type::Tiny, QFont::Bold,
                                a.unlocked ? Tok::Mint() : Tok::InkFaint()), 0, Qt::AlignVCenter);
        card->body()->addLayout(top);
        QLabel *title = text(a.title, Type::Subhead, QFont::Bold,
                             a.unlocked ? Tok::Ink() : Tok::InkMuted());
        title->setWordWrap(true);
        card->body()->addWidget(title);
        QLabel *desc = text(a.description, Type::Small, QFont::Normal,
                            a.unlocked ? Tok::InkSoft() : Tok::InkFaint());
        desc->setWordWrap(true);
        card->body()->addWidget(desc);
        card->body()->addWidget(meta(a.note));
        grid->addWidget(card, index / 3, index % 3);
        ++index;
    }
    for (int c = 0; c < 3; ++c)
        grid->setColumnStretch(c, 1);
    QObject::connect(filter, &QAbstractButton::clicked, filter, [&, filter] {
        onlyUnlocked = !onlyUnlocked;
        filter->setText(onlyUnlocked ? QStringLiteral("Terbuka saja")
                                     : QStringLiteral("Semua"));
        for (int i = 0; i < achievementCards.size(); ++i)
            achievementCards.at(i)->setVisible(!onlyUnlocked
                                               || Data::achievements().at(i).unlocked);
    });
    auto *gridHost = new QWidget();
    gridHost->setLayout(grid);
    col->addWidget(gridHost);

    auto *note = plainCard(22);
    note->setTint(Tok::Ink());
    auto *noteRow = row(16);
    noteRow->addWidget(new IconBadge(Icon::Leaf, QColor(255, 255, 255, 26), Tok::Mint(), 40));
    auto *noteCopy = new QVBoxLayout();
    noteCopy->setContentsMargins(0, 0, 0, 0);
    noteCopy->setSpacing(Theme::px(3));
    noteCopy->addWidget(text(QStringLiteral("Poin datang dari proses"),
                             Type::Subhead, QFont::Bold, Qt::white));
    QLabel *noteBody = text(QStringLiteral("Tidak ada cara cepat di sini. Poin bertambah setiap kali "
                                           "kamu benar-benar membaca, mencoba, dan mengulang."),
                            Type::Small, QFont::Normal, QColor(0xC6, 0xD6, 0xE6));
    noteBody->setWordWrap(true);
    noteCopy->addWidget(noteBody);
    noteRow->addLayout(noteCopy, 1);
    note->body()->addLayout(noteRow);
    col->addWidget(note);

    col->addStretch(1);
    return page;
}

// ---------------------------------------------------------------- Leaderboard

QWidget *leaderboard(const Router &router)
{
    auto *page = new QWidget();
    auto *outer = new QHBoxLayout(page);
    outer->setContentsMargins(Theme::px(44), Theme::px(26), Theme::px(44), Theme::px(44));
    auto *holder = new QWidget();
    holder->setMaximumWidth(Theme::px(980));
    auto *col = new QVBoxLayout(holder);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(Theme::px(20));
    outer->addStretch(1);
    outer->addWidget(holder, 200);
    outer->addStretch(1);

    col->addWidget(pageHeader(QStringLiteral("Leaderboard"),
                              QStringLiteral("Daftar kebaikan bulan ini"),
                              QStringLiteral("Bukan perlombaan untuk menjadi sempurna, tetapi pengingat "
                                             "bahwa banyak orang berlatih hal yang sama."),
                              QStringLiteral("Desember 2026 · 240 peserta")));

    // Podium
    auto *podium = plainCard(28);
    podium->setTint(QColor(0xF7, 0xFB, 0xF8));
    podium->setBorder(QColor(0xE4, 0xEF, 0xE8));
    auto *podiumRow = row(20);
    const QVector<LeaderRow> &leaders = Data::leaders();

    auto *second = new QVBoxLayout();
    second->setContentsMargins(0, 0, 0, 0);
    second->setSpacing(Theme::px(8));
    auto *secondTop = row(10);
    secondTop->addWidget(new Avatar(leaders.at(1).name, 44));
    auto *secondCopy = new QVBoxLayout();
    secondCopy->setContentsMargins(0, 0, 0, 0);
    secondCopy->setSpacing(Theme::px(2));
    secondCopy->addWidget(text(leaders.at(1).name, Type::Small, QFont::Bold, Tok::Ink()));
    secondCopy->addWidget(meta(QStringLiteral("%1 poin").arg(leaders.at(1).points)));
    secondTop->addLayout(secondCopy, 1);
    second->addLayout(secondTop);
    podiumRow->addLayout(second, 1);

    auto *first = plainCard(20);
    first->setTint(QColor(0xFF, 0xF9, 0xF1));
    first->setBorder(Tok::WarnLine());
    auto *firstTop = row(12);
    firstTop->addWidget(new IconBadge(Icon::Trophy, Tok::WarnSoft(), Tok::Gold(), 38));
    auto *firstCopy = new QVBoxLayout();
    firstCopy->setContentsMargins(0, 0, 0, 0);
    firstCopy->setSpacing(Theme::px(2));
    firstCopy->addWidget(text(leaders.at(0).name, Type::Subhead, QFont::Bold, Tok::Ink()));
    firstCopy->addWidget(meta(leaders.at(0).level));
    firstCopy->addWidget(text(QStringLiteral("%1 poin").arg(leaders.at(0).points), Type::Small,
                              QFont::Bold, Tok::Gold()));
    firstTop->addLayout(firstCopy, 1);
    first->body()->addLayout(firstTop);
    podiumRow->addWidget(first, 2);

    auto *third = new QVBoxLayout();
    third->setContentsMargins(0, 0, 0, 0);
    third->setSpacing(Theme::px(8));
    auto *thirdTop = row(10);
    thirdTop->addWidget(new Avatar(leaders.at(2).name, 44));
    auto *thirdCopy = new QVBoxLayout();
    thirdCopy->setContentsMargins(0, 0, 0, 0);
    thirdCopy->setSpacing(Theme::px(2));
    thirdCopy->addWidget(text(leaders.at(2).name, Type::Small, QFont::Bold, Tok::Ink()));
    thirdCopy->addWidget(meta(QStringLiteral("%1 poin").arg(leaders.at(2).points)));
    thirdTop->addLayout(thirdCopy, 1);
    third->addLayout(thirdTop);
    podiumRow->addLayout(third, 1);

    podium->body()->addLayout(podiumRow);
    col->addWidget(podium);

    // Table
    auto *table = plainCard(24);
    table->body()->setSpacing(Theme::px(0));

    auto *header = row(12);
    header->setContentsMargins(Theme::px(12), 0, Theme::px(12), Theme::px(10));
    header->addWidget(labelled(QStringLiteral("#"), Type::Tiny, QFont::Bold, Tok::InkFaint()), 0,
                      Qt::AlignVCenter);
    auto *hName = labelled(QStringLiteral("Nama"), Type::Tiny, QFont::Bold, Tok::InkFaint());
    hName->setContentsMargins(Theme::px(52), 0, 0, 0);
    header->addWidget(hName, 1, Qt::AlignVCenter);
    header->addWidget(labelled(QStringLiteral("Poin"), Type::Tiny, QFont::Bold, Tok::InkFaint()), 0,
                      Qt::AlignVCenter);
    table->body()->addLayout(header);
    table->body()->addWidget(new Divider());

    LeaderRow mine;
    mine.rank = State::instance().leaderRank();
    mine.name = State::instance().name().isEmpty() ? QStringLiteral("Kamu")
                                                   : State::instance().name();
    mine.points = State::instance().points();
    mine.level = QStringLiteral("Level %1 · %2").arg(State::instance().level())
                     .arg(State::instance().levelName());
    mine.me = true;
    QVector<LeaderRow> rows = leaders;
    int insertAt = 0;
    while (insertAt < rows.size() && rows.at(insertAt).rank < mine.rank)
        ++insertAt;
    rows.insert(insertAt, mine);

    for (const LeaderRow &row_ : rows) {
        auto *line = row(12);
        line->setContentsMargins(Theme::px(12), Theme::px(11), Theme::px(12), Theme::px(11));
        auto *rankBox = new QLabel(row_.rank <= 3 ? QStringLiteral("★")
                                                  : QString::number(row_.rank));
        rankBox->setFont(Theme::font(Type::Small, QFont::Bold));
        rankBox->setFixedSize(Theme::px(28), Theme::px(28));
        rankBox->setAlignment(Qt::AlignCenter);
        QPalette rankPal = rankBox->palette();
        rankPal.setColor(QPalette::WindowText, row_.me ? Tok::Mint() : Tok::InkMuted());
        rankBox->setPalette(rankPal);
        line->addWidget(rankBox, 0, Qt::AlignVCenter);

        line->addWidget(new Avatar(row_.name, 34), 0, Qt::AlignVCenter);
        auto *copy = new QVBoxLayout();
        copy->setContentsMargins(0, 0, 0, 0);
        copy->setSpacing(Theme::px(1));
        auto *nameRow = row(8);
        nameRow->addWidget(text(row_.name, Type::Small, row_.me ? QFont::ExtraBold : QFont::DemiBold,
                                Tok::Ink()));
        if (row_.me) {
            auto *you = new QLabel(QStringLiteral("Kamu"));
            you->setFont(Theme::label(Type::Tiny, QFont::Bold));
            you->setStyleSheet(QStringLiteral("background: %1; color: white; border-radius: 6px;"
                                              " padding: 1px 6px;")
                                   .arg(Tok::Mint().name()));
            you->setAttribute(Qt::WA_StyledBackground, true);
            nameRow->addWidget(you, 0, Qt::AlignVCenter);
        }
        nameRow->addStretch(1);
        copy->addLayout(nameRow);
        copy->addWidget(meta(row_.level));
        line->addLayout(copy, 1);

        line->addWidget(text(QString::number(row_.points), Type::Small, QFont::Bold,
                             row_.me ? Tok::Mint() : Tok::Ink()), 0, Qt::AlignVCenter);

        auto *host = new QWidget();
        host->setLayout(line);
        if (row_.me)
            host->setStyleSheet(QStringLiteral("background: %1; border-radius: %2px;")
                                    .arg(Tok::MintSoft().name(), QString::number(Theme::px(10))));

        host->setAttribute(Qt::WA_StyledBackground, true);
        table->body()->addWidget(host);
        if (&row_ != &rows.last())
            table->body()->addWidget(new Divider());
    }
    col->addWidget(table);

    auto *note = plainCard(20);
    note->setTint(Tok::SurfaceAlt());
    auto *noteRow = row(12);
    noteRow->addWidget(new IconBadge(Icon::Info, Tok::SkySoft(), Tok::Sky(), 30));
    noteRow->addWidget(muted(QStringLiteral("Peringkat dihitung dari poin yang benar-benar "
                                            "dikerjakan bulan ini, bukan dari lama bermain.")), 1);
    note->body()->addLayout(noteRow);
    col->addWidget(note);

    col->addStretch(1);
    return page;
}

// ---------------------------------------------------------------- Profil

QWidget *profil(const Router &router)
{
    auto *page = new QWidget();
    auto *outer = new QHBoxLayout(page);
    outer->setContentsMargins(Theme::px(44), Theme::px(26), Theme::px(44), Theme::px(44));
    auto *holder = new QWidget();
    holder->setMaximumWidth(Theme::px(980));
    auto *col = new QVBoxLayout(holder);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(Theme::px(20));
    outer->addStretch(1);
    outer->addWidget(holder, 200);
    outer->addStretch(1);

    auto *hero = plainCard(28);
    auto *heroRow = row(22);
    heroRow->addWidget(new Avatar(State::instance().name().isEmpty()
                                      ? QStringLiteral("Abel")
                                      : State::instance().name(), 76),
                       0, Qt::AlignVCenter);
    auto *heroCopy = new QVBoxLayout();
    heroCopy->setContentsMargins(0, 0, 0, 0);
    heroCopy->setSpacing(Theme::px(4));
    heroCopy->addWidget(new Eyebrow(QStringLiteral("Profil"), Tok::Mint()));
    heroCopy->addWidget(text(State::instance().name().isEmpty()
                                 ? QStringLiteral("Abel")
                                 : State::instance().name(),
                             Type::Title, QFont::ExtraBold, Tok::Ink()));
    heroCopy->addWidget(meta(QStringLiteral("%1 · bergabung Agustus 2026")
                                 .arg(State::instance().email().isEmpty()
                                          ? QStringLiteral("abel@kampus.ac.id")
                                          : State::instance().email())));
    heroCopy->addWidget(body(QStringLiteral("Level %1 · %2 · %3 hari streak")
                                 .arg(State::instance().level())
                                 .arg(State::instance().levelName())
                                 .arg(State::instance().streak())));
    heroRow->addLayout(heroCopy, 1);
    auto *signOut = new GhostButton(QStringLiteral("Keluar"));
    QObject::connect(signOut, &QAbstractButton::clicked, signOut, [router] {
        router.signOut();
    });
    heroRow->addWidget(signOut, 0, Qt::AlignVCenter);
    hero->body()->addLayout(heroRow);
    col->addWidget(hero);

    auto *statsRow = row(16);
    statsRow->addWidget(new StatTile(QStringLiteral("Poin"), QString::number(State::instance().points()),
                                     QStringLiteral("Peringkat %1").arg(State::instance().leaderRank()),
                                     Tok::WarnSoft(), Tok::Peach()));
    statsRow->addWidget(new StatTile(QStringLiteral("Materi"), QString::number(State::instance().lessonsCompleted()),
                                     QStringLiteral("Dari %1 tersedia").arg(Data::lessons().size()),
                                     Tok::MintSoft(), Tok::Mint()));
    statsRow->addWidget(new StatTile(QStringLiteral("Streak"), QString::number(State::instance().streak()),
                                     QStringLiteral("Rekor 9 hari"), Tok::LilacSoft(), Tok::Lilac()));
    auto *statsHost = new QWidget();
    statsHost->setLayout(statsRow);
    col->addWidget(statsHost);

    auto *settings = plainCard(24);
    settings->body()->setSpacing(Theme::px(0));
    settings->body()->addWidget(labelled(QStringLiteral("Pengaturan"), Type::Tiny, QFont::Bold,
                                         Tok::InkMuted()));
    settings->body()->addSpacing(Theme::px(8));

    struct Item { Icon icon; const char *title; const char *note; };
    const Item items[] = {
        {Icon::Bell, "Pengingat harian", "Setiap hari pukul 07.30"},
        {Icon::Globe, "Bahasa", "Bahasa Indonesia"},
        {Icon::Shield, "Privasi & keamanan", "Kata sandi, sesi aktif"},
        {Icon::Info, "Tentang EtikaKu", "Versi 1.0.0"},
        };
    const QStringList details = {
        QStringLiteral("Pengingat harian aktif setiap pukul 07.30."),
        QStringLiteral("Bahasa yang digunakan: Bahasa Indonesia."),
        QStringLiteral("Kata sandi dan progres disimpan lokal di perangkat ini."),
        QStringLiteral("EtikaKu versi 1.0.0."),
    };
    for (int i = 0; i < int(sizeof(items) / sizeof(items[0])); ++i) {
        const Item &item = items[i];
        auto *line = row(14);
        line->setContentsMargins(0, Theme::px(12), 0, Theme::px(12));
        line->addWidget(new IconBadge(item.icon, Tok::SurfaceAlt(), Tok::InkSoft(), 32));
        auto *copy = new QVBoxLayout();
        copy->setContentsMargins(0, 0, 0, 0);
        copy->setSpacing(Theme::px(2));
        copy->addWidget(text(item.title, Type::Small, QFont::DemiBold, Tok::Ink()));
        copy->addWidget(meta(item.note));
        line->addLayout(copy, 1);
        line->addWidget(new IconBadge(Icon::ChevronRight, QColor(0, 0, 0, 0), Tok::InkFaint(), 20),
                        0, Qt::AlignVCenter);
        auto *host = new ClickableRow();
        host->setLayout(line);
        host->onClick = [title = QString::fromUtf8(item.title), message = details.at(i)] {
            QMessageBox::information(nullptr, title, message);
        };
        settings->body()->addWidget(host);
        if (i < 3)
            settings->body()->addWidget(new Divider());
    }
    col->addWidget(settings);

    col->addStretch(1);
    return page;
}

// ---------------------------------------------------------------- namespace closing

}  // namespace Pages