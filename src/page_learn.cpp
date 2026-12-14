#include "pages.h"

#include "state.h"

#include <QButtonGroup>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPainter>
#include <QScrollArea>
#include <QStackedLayout>
#include <QVBoxLayout>
#include <functional>
#include <memory>

namespace Pages {

namespace {

// Options are drawn as full-width rows so the whole line is the hit target.
class OptionRow : public QAbstractButton
{
public:
    OptionRow(const QString &letter, const QString &value, QWidget *parent = nullptr)
        : QAbstractButton(parent), m_letter(letter), m_value(value)
    {
        setText(value);
        setCheckable(true);
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::StrongFocus);
        setMinimumHeight(Theme::px(58));
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
    }

    void setState(int state)  // 0 idle, 1 chosen, 2 correct, 3 wrong
    {
        m_state = state;
        update();
    }

    QSize sizeHint() const override
    {
        return QSize(Theme::px(420), Theme::px(58));
    }

protected:
    void enterEvent(QEnterEvent *) override { m_hover = true; update(); }
    void leaveEvent(QEvent *) override { m_hover = false; update(); }

    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        QColor border = Tok::Line();
        QColor fill = m_hover ? Tok::SurfaceAlt() : Tok::Surface();
        QColor badgeFill = Tok::SurfaceAlt();
        QColor badgeInk = Tok::InkSoft();
        QColor textInk = Tok::Ink();

        if (m_state == 1) {
            border = Tok::Mint();
            fill = Tok::MintSoft();
            badgeFill = Tok::Mint();
            badgeInk = Qt::white;
        } else if (m_state == 2) {
            border = Tok::Mint();
            fill = Tok::MintSoft();
            badgeFill = Tok::Mint();
            badgeInk = Qt::white;
        } else if (m_state == 3) {
            border = QColor(0xD9, 0x5B, 0x5B);
            fill = QColor(0xFD, 0xED, 0xED);
            badgeFill = QColor(0xD9, 0x5B, 0x5B);
            badgeInk = Qt::white;
        }

        p.setPen(QPen(border, 1));
        p.setBrush(fill);
        p.drawRoundedRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), Theme::px(12),
                          Theme::px(12));

        const QRectF badge(Theme::px(14), height() / 2.0 - Theme::px(13), Theme::px(26),
                           Theme::px(26));
        p.setPen(Qt::NoPen);
        p.setBrush(badgeFill);
        p.drawEllipse(badge);
        p.setPen(badgeInk);
        p.setFont(Theme::label(Type::Tiny, QFont::Bold));
        p.drawText(badge, Qt::AlignCenter, m_letter);

        p.setPen(textInk);
        p.setFont(Theme::font(Type::Body, QFont::Medium));
        const QRectF area = QRectF(rect()).adjusted(Theme::px(52), Theme::px(10),
                                                    -Theme::px(38), -Theme::px(10));
        p.drawText(area, Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap, m_value);

        if (m_state == 2 || m_state == 3) {
            p.setPen(QPen(m_state == 2 ? Tok::Mint() : QColor(0xD9, 0x5B, 0x5B), 2.0,
                          Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            const QRectF mark(width() - Theme::px(34), height() / 2.0 - Theme::px(7),
                              Theme::px(14), Theme::px(14));
            if (m_state == 2) {
                p.drawLine(mark.left(), mark.center().y(), mark.center().x() - 1,
                           mark.bottom());
                p.drawLine(mark.center().x() - 1, mark.bottom(), mark.right(), mark.top());
            } else {
                p.drawLine(mark.topLeft(), mark.bottomRight());
                p.drawLine(mark.topRight(), mark.bottomLeft());
            }
        }
    }

private:
    QString m_letter;
    QString m_value;
    int m_state = 0;
    bool m_hover = false;
};

QWidget *noticeBanner(Icon icon, const QColor &fill, const QColor &border, const QColor &ink,
                      const QString &title, const QString &copy)
{
    auto *card = plainCard(18);
    card->setTint(fill);
    card->setBorder(border);
    auto *line = row(12);
    line->addWidget(new IconBadge(icon, QColor(255, 255, 255, 210), ink, 34), 0, Qt::AlignTop);
    auto *text_ = new QVBoxLayout();
    text_->setContentsMargins(0, 0, 0, 0);
    text_->setSpacing(Theme::px(4));
    text_->addWidget(text(title, Type::Small, QFont::Bold, ink));
    QLabel *copyLabel = text(copy, Type::Small, QFont::Normal, ink.darker(112));
    copyLabel->setWordWrap(true);
    text_->addWidget(copyLabel);
    line->addLayout(text_, 1);
    card->body()->addLayout(line);
    return card;
}

}  // namespace

// ---------------------------------------------------------------- Materi katalog

QWidget *materi(const Router &router)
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

    col->addWidget(pageHeader(QStringLiteral("Materi edukasi"),
                              QStringLiteral("Belajar etika lima menit sehari"),
                              QStringLiteral("Setiap materi terdiri dari penjelasan singkat, contoh "
                                             "situasi, dan langkah praktik yang bisa dicoba hari ini."),
                              QStringLiteral("%1 materi · %2 kategori")
                                   .arg(Data::lessons().size())
                                   .arg(Data::categories().size())));

    // Filter bar: status chips and a free-text search over title/summary.
    auto *filterCard = plainCard(16);
    auto *filterRow = row(10);
    filterRow->addWidget(new IconBadge(Icon::Filter, Tok::SurfaceAlt(), Tok::InkMuted(), 30));
    auto *chips = row(8);
    const QStringList filters = {QStringLiteral("Semua"), QStringLiteral("Belum dimulai"),
                                 QStringLiteral("Sedang dibaca"), QStringLiteral("Selesai")};
    QVector<ChipButton *> filterChips;
    for (int i = 0; i < filters.size(); ++i) {
        auto *chip = new ChipButton(filters.at(i));
        chip->setActive(i == 0);
        filterChips.append(chip);
        chips->addWidget(chip);
    }
    filterRow->addLayout(chips);
    filterRow->addStretch(1);
    auto *search = new QLineEdit();
    search->setPlaceholderText(QStringLiteral("Cari materi"));
    search->setFont(Theme::font(Type::Small));
    search->setFixedHeight(Theme::px(34));
    search->setFixedWidth(Theme::px(200));
    search->setStyleSheet(QStringLiteral(
        "QLineEdit { background: #F6F9FC; border: 1px solid #E3EAF2; border-radius: %1px;"
        " padding: 6px 12px; color: #122D4D; }"
        "QLineEdit:focus { border: 1px solid #0EA57F; background: #FFFFFF; }")
        .arg(Theme::px(9)));
    search->setAttribute(Qt::WA_StyledBackground, true);
    filterRow->addWidget(search);
    filterCard->body()->addLayout(filterRow);
    col->addWidget(filterCard);

    // Category strip — clicking a pill filters the catalogue.
    auto *catsCard = plainCard(20);
    auto *catsRow = row(12);
    const QVector<Category> categories = Data::categories();
    QVector<ChipBadge *> categoryBadges;
    auto selectedCategory = std::make_shared<int>(-1);
    for (const Category &cat : categories) {
        auto *badge = categoryChip(cat);
        categoryBadges.append(badge);
        catsRow->addWidget(badge);
    }
    catsRow->addStretch(1);
    catsCard->body()->addLayout(catsRow);
    col->addWidget(catsCard);

    struct Group {
        QString key;
        QWidget *head = nullptr;
        QWidget *grid = nullptr;
        QLabel *count = nullptr;
        QVector<QWidget *> cards;
        QVector<const Lesson *> lessons;
    };
    QVector<Group> groups;

    // Lessons grouped by category.
    for (const Category &cat : categories) {
        QVector<const Lesson *> group;
        for (const Lesson &lesson : Data::lessons())
            if (lesson.category == cat.key)
                group.append(&lesson);
        if (group.isEmpty())
            continue;

        auto *head = row(12);
        head->addWidget(new IconBadge(Icon::Book, cat.tint, cat.text, 36));
        auto *headCopy = new QVBoxLayout();
        headCopy->setContentsMargins(0, 0, 0, 0);
        headCopy->setSpacing(Theme::px(2));
        headCopy->addWidget(text(cat.name, Type::Headline, QFont::Bold, Tok::Ink()));
        headCopy->addWidget(meta(cat.note));
        head->addLayout(headCopy, 1);
        auto *count = labelled(QStringLiteral("%1 materi").arg(group.size()), Type::Tiny,
                               QFont::Medium, Tok::InkMuted());
        head->addWidget(count, 0, Qt::AlignVCenter);
        auto *headHost = new QWidget();
        headHost->setLayout(head);
        col->addWidget(headHost);

        auto *grid = new QGridLayout();
        grid->setContentsMargins(0, 0, 0, 0);
        grid->setHorizontalSpacing(Theme::px(18));
        grid->setVerticalSpacing(Theme::px(18));
        Group record;
        record.key = cat.key;
        record.head = headHost;
        record.count = count;
        record.lessons = group;
        int i = 0;
        for (const Lesson *lesson : group) {
            auto *card = lessonCard(*lesson, [router, slug = lesson->slug] {
                router.openLesson(slug);
            });
            grid->addWidget(card, i / 2, i % 2);
            record.cards.append(card);
            ++i;
        }
        grid->setColumnStretch(0, 1);
        grid->setColumnStretch(1, 1);
        auto *gridHost = new QWidget();
        gridHost->setLayout(grid);
        record.grid = gridHost;
        col->addWidget(gridHost);
        groups.append(record);
    }

    // Renderer installed on widget signals; copy everything it needs so it
    // does not capture this stack frame.
    auto refresh = std::make_shared<std::function<void()>>();
    *refresh = [filterChips, search, groups, categories, selectedCategory] {
        int status = 0;
        for (int i = 0; i < filterChips.size(); ++i)
            if (filterChips.at(i)->isActive())
                status = i;
        const QString query = search->text().trimmed();
        for (const Group &group : groups) {
            int visible = 0;
            for (int i = 0; i < group.cards.size(); ++i) {
                const Lesson &lesson = *group.lessons.at(i);
                const int progress = State::instance().lessonPercent(lesson.slug);
                bool statusOk = true;
                if (status == 1)
                    statusOk = progress == 0;
                else if (status == 2)
                    statusOk = progress > 0 && progress < 100;
                else if (status == 3)
                    statusOk = progress >= 100;
                const bool searchOk = query.isEmpty()
                    || lesson.title.contains(query, Qt::CaseInsensitive)
                    || lesson.summary.contains(query, Qt::CaseInsensitive)
                    || lesson.eyebrow.contains(query, Qt::CaseInsensitive);
                const bool categoryOk = *selectedCategory < 0
                    || lesson.category == categories.at(*selectedCategory).key;
                const bool show = statusOk && searchOk && categoryOk;
                group.cards.at(i)->setVisible(show);
                if (show)
                    ++visible;
            }
            group.head->setVisible(visible > 0);
            group.grid->setVisible(visible > 0);
            group.count->setText(QStringLiteral("%1 materi").arg(visible));
        }
    };

    QObject::connect(search, &QLineEdit::textChanged, search,
                     [refresh] { (*refresh)(); });
    for (int i = 0; i < filterChips.size(); ++i) {
        QObject::connect(filterChips.at(i), &QAbstractButton::clicked, filterChips.at(i),
                         [i, refresh, filterChips] {
                             for (int j = 0; j < filterChips.size(); ++j)
                                 filterChips.at(j)->setActive(j == i);
                             (*refresh)();
                         });
    }
    for (int i = 0; i < categoryBadges.size(); ++i) {
        categoryBadges.at(i)->onClick = [i, refresh, categoryBadges, selectedCategory] {
            *selectedCategory = *selectedCategory == i ? -1 : i;
            for (int j = 0; j < categoryBadges.size(); ++j)
                categoryBadges.at(j)->setSelected(j == *selectedCategory);
            (*refresh)();
        };
    }
    (*refresh)();

    col->addStretch(1);
    return page;
}

// ---------------------------------------------------------------- Detail materi

QWidget *materiDetail(const Router &router)
{
    const Lesson &lesson = Data::lesson(router.currentLesson());
    const Category cat = categoryFor(lesson.category);

    auto *page = new QWidget();
    auto *outer = new QHBoxLayout(page);
    outer->setContentsMargins(Theme::px(44), Theme::px(24), Theme::px(44), Theme::px(40));

    auto *holder = new QWidget();
    holder->setMaximumWidth(Theme::px(1120));
    auto *col = new QVBoxLayout(holder);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(Theme::px(20));
    outer->addStretch(1);
    outer->addWidget(holder, 200);
    outer->addStretch(1);

    // Breadcrumb
    auto *crumb = row(8);
    auto *back = new LinkButton(QStringLiteral("Materi"), false);
    back->setColor(Tok::InkMuted());
    QObject::connect(back, &QAbstractButton::clicked, back, [router] { router.go(Page::Materi); });
    crumb->addWidget(back);
    crumb->addWidget(meta(QStringLiteral("/")));
    crumb->addWidget(meta(cat.name));
    crumb->addStretch(1);
    crumb->addWidget(meta(QStringLiteral("%1 menit baca · %2% selesai")
                              .arg(lesson.minutes)
                              .arg(State::instance().lessonPercent(lesson.slug))));
    auto *crumbHost = new QWidget();
    crumbHost->setLayout(crumb);
    col->addWidget(crumbHost);

    auto *split = row(24);

    // Article
    auto *article = new QVBoxLayout();
    article->setContentsMargins(0, 0, 0, 0);
    article->setSpacing(Theme::px(18));

    auto *headCard = plainCard(28);
    headCard->body()->setSpacing(Theme::px(12));
    auto *tagRow = row(10);
    tagRow->addWidget(categoryChip(cat));
    tagRow->addWidget(meta(QStringLiteral("·")));
    tagRow->addWidget(meta(QStringLiteral("Tingkat dasar")));
    tagRow->addStretch(1);
    headCard->body()->addLayout(tagRow);
    headCard->body()->addWidget(h1(lesson.title));
    headCard->body()->addWidget(body(lesson.summary));
    article->addWidget(headCard);

    int sectionNo = 0;
    for (const LessonSection &section : lesson.sections) {
        ++sectionNo;
        switch (section.kind) {
        case LessonSection::Callout: {
            auto *card = plainCard(22);
            card->setTint(QColor(0xF7, 0xF4, 0xFD));
            card->setBorder(QColor(0xE9, 0xE2, 0xF6));
            auto *line = row(12);
            line->addWidget(new IconBadge(Icon::Chat, Tok::LilacSoft(), Tok::Lilac(), 32),
                            0, Qt::AlignTop);
            auto *copy = new QVBoxLayout();
            copy->setContentsMargins(0, 0, 0, 0);
            copy->setSpacing(Theme::px(6));
            if (!section.caption.isEmpty())
                copy->addWidget(labelled(section.caption, Type::Tiny, QFont::Bold, Tok::Lilac()));
            QLabel *value = text(section.body, Type::Body, QFont::Medium, Tok::Ink());
            value->setWordWrap(true);
            copy->addWidget(value);
            line->addLayout(copy, 1);
            card->body()->addLayout(line);
            article->addWidget(card);
            break;
        }
        case LessonSection::Positive:
        case LessonSection::Negative: {
            const bool positive = section.kind == LessonSection::Positive;
            auto *card = plainCard(22);
            card->setTint(positive ? Tok::MintSoft() : QColor(0xFD, 0xF0, 0xF0));
            card->setBorder(positive ? Tok::MintLine() : QColor(0xF3, 0xD5, 0xD5));
            card->body()->setSpacing(Theme::px(10));
            auto *head = row(10);
            head->addWidget(new IconBadge(positive ? Icon::Check : Icon::Info,
                                          QColor(255, 255, 255, 200),
                                          positive ? Tok::Mint() : QColor(0xC0, 0x4A, 0x4A), 30));
            head->addWidget(labelled(section.caption.isEmpty()
                                         ? (positive ? QStringLiteral("Perilaku baik")
                                                     : QStringLiteral("Kurang tepat"))
                                         : section.caption,
                                     Type::Tiny, QFont::Bold,
                                     positive ? Tok::Mint() : QColor(0xC0, 0x4A, 0x4A)),
                            0, Qt::AlignVCenter);
            head->addStretch(1);
            card->body()->addLayout(head);
            card->body()->addWidget(text(section.heading, Type::Subhead, QFont::Bold, Tok::Ink()));
            for (const QString &bullet : section.bullets) {
                auto *line = row(10);
                auto *dot = new QWidget();
                dot->setFixedSize(Theme::px(6), Theme::px(6));
                dot->setStyleSheet(QStringLiteral("background: %1; border-radius: %2px;")
                                       .arg((positive ? Tok::Mint() : QColor(0xC0, 0x4A, 0x4A)).name(),
                                            QString::number(Theme::px(3))));

    dot->setAttribute(Qt::WA_StyledBackground, true);
                line->addWidget(dot, 0, Qt::AlignTop);
                QLabel *value = text(bullet, Type::Body, QFont::Normal, Tok::InkSoft());
                value->setWordWrap(true);
                line->addWidget(value, 1);
                card->body()->addLayout(line);
            }
            article->addWidget(card);
            break;
        }
        case LessonSection::Numbered: {
            auto *card = plainCard(22);
            card->body()->setSpacing(Theme::px(14));
            card->body()->addWidget(text(section.heading, Type::Subhead, QFont::Bold, Tok::Ink()));
            int n = 0;
            for (const QString &bullet : section.bullets) {
                ++n;
                auto *line = row(12);
                auto *num = new QWidget();
                num->setFixedSize(Theme::px(26), Theme::px(26));
                num->setStyleSheet(QStringLiteral(
                    "background: %1; border-radius: %2px; color: %3; font-weight: 700;")
                                       .arg(Tok::MintSoft().name(),
                                            QString::number(Theme::px(8)),
                                            Tok::Mint().name()));

                num->setAttribute(Qt::WA_StyledBackground, true);
                auto *numLabel = new QLabel(QString::number(n), num);
                numLabel->setFont(Theme::label(Type::Tiny, QFont::Bold));
                numLabel->setAlignment(Qt::AlignCenter);
                numLabel->setGeometry(0, 0, Theme::px(26), Theme::px(26));
                QPalette pal = numLabel->palette();
                pal.setColor(QPalette::WindowText, Tok::Mint());
                numLabel->setPalette(pal);
                num->setStyleSheet(QStringLiteral("background: %1; border-radius: %2px;")
                                       .arg(Tok::MintSoft().name(), QString::number(Theme::px(8))));

                num->setAttribute(Qt::WA_StyledBackground, true);
                line->addWidget(num, 0, Qt::AlignTop);
                QLabel *value = text(bullet, Type::Body, QFont::Normal, Tok::InkSoft());
                value->setWordWrap(true);
                line->addWidget(value, 1);
                card->body()->addLayout(line);
            }
            article->addWidget(card);
            break;
        }
        case LessonSection::Paragraph:
            if (!section.heading.isEmpty() && sectionNo > 1)
                article->addWidget(text(section.heading, Type::Headline, QFont::Bold, Tok::Ink()));
            else if (!section.heading.isEmpty())
                article->addWidget(text(section.heading, Type::Headline, QFont::Bold, Tok::Ink()));
            {
                QLabel *value = text(section.body, Type::Body, QFont::Normal, Tok::InkSoft());
                value->setWordWrap(true);
                value->setTextInteractionFlags(Qt::TextSelectableByMouse);
                article->addWidget(value);
            }
            break;
        }
    }

    // Takeaway
    auto *takeaway = plainCard(26);
    takeaway->setTint(Tok::Ink());
    takeaway->body()->setSpacing(Theme::px(8));
    takeaway->body()->addWidget(labelled(QStringLiteral("Inti materi"), Type::Tiny, QFont::Bold,
                                         Tok::Mint()));
    QLabel *takeTitle = text(lesson.takeawayTitle, Type::Headline, QFont::Bold, Qt::white);
    takeTitle->setWordWrap(true);
    takeaway->body()->addWidget(takeTitle);
    QLabel *takeBody = text(lesson.takeawayBody, Type::Body, QFont::Normal,
                            QColor(0xC6, 0xD6, 0xE6));
    takeBody->setWordWrap(true);
    takeaway->body()->addWidget(takeBody);
    article->addWidget(takeaway);

    split->addLayout(article, 7);

    // Sidebar
    auto *side = new QVBoxLayout();
    side->setContentsMargins(0, 0, 0, 0);
    side->setSpacing(Theme::px(16));

    auto *progressCard = plainCard(22);
    progressCard->body()->setSpacing(Theme::px(12));
    progressCard->body()->addWidget(labelled(QStringLiteral("Progres materi"), Type::Tiny,
                                             QFont::Bold, Tok::Mint()));
    const int progress = State::instance().lessonPercent(lesson.slug);
    auto *bigPct = text(QString::number(progress) + "%", Type::Display, QFont::ExtraBold,
                        Tok::Ink());
    progressCard->body()->addWidget(bigPct);
    auto *pbar = new ProgressBar();
    pbar->setValue(progress);
    progressCard->body()->addWidget(pbar);
    progressCard->body()->addWidget(meta(QStringLiteral("%1 dari %2 bagian · %3 menit tersisa")
                                             .arg(progress * lesson.totalSections / 100)
                                             .arg(lesson.totalSections)
                                             .arg(lesson.minutes)));
    auto *resume = new PrimaryButton(progress >= 100 ? QStringLiteral("Baca ulang")
                                                     : QStringLiteral("Tandai selesai"));
    resume->setCompact(true);
    QObject::connect(resume, &QAbstractButton::clicked, resume, [router, slug = lesson.slug] {
        State::instance().markLesson(slug, 100);
        router.go(Page::Kuis);
    });
    progressCard->body()->addWidget(resume, 0, Qt::AlignLeft);
    side->addWidget(progressCard);

    auto *pointsCard = plainCard(22);
    pointsCard->setTint(QColor(0xFF, 0xF9, 0xF1));
    pointsCard->setBorder(Tok::WarnLine());
    auto *pointsLine = row(12);
    pointsLine->addWidget(new IconBadge(Icon::Star, Tok::AccentSoft(), Tok::Peach(), 36));
    auto *pointsCopy = new QVBoxLayout();
    pointsCopy->setContentsMargins(0, 0, 0, 0);
    pointsCopy->setSpacing(Theme::px(2));
    pointsCopy->addWidget(text(QStringLiteral("+30 poin"), Type::Headline, QFont::Bold, Tok::Ink()));
    pointsCopy->addWidget(meta(QStringLiteral("Setelah menyelesaikan materi")));
    pointsLine->addLayout(pointsCopy, 1);
    pointsCard->body()->addLayout(pointsLine);
    side->addWidget(pointsCard);

    auto *outline = plainCard(22);
    outline->body()->setSpacing(Theme::px(10));
    outline->body()->addWidget(labelled(QStringLiteral("Isi materi"), Type::Tiny, QFont::Bold,
                                        Tok::InkMuted()));
    for (const LessonSection &section : lesson.sections) {
        auto *line = row(9);
        auto *dot = new QWidget();
        dot->setFixedSize(Theme::px(5), Theme::px(5));
        dot->setStyleSheet(QStringLiteral("background: %1; border-radius: 2px;")
                               .arg(Tok::InkFaint().name()));

                dot->setAttribute(Qt::WA_StyledBackground, true);
        line->addWidget(dot, 0, Qt::AlignVCenter);
        QString label = section.heading;
        if (label.isEmpty())
            label = section.caption;
        QLabel *value = text(label, Type::Small, QFont::Normal, Tok::InkSoft());
        value->setWordWrap(true);
        line->addWidget(value, 1);
        outline->body()->addLayout(line);
    }
    side->addWidget(outline);

    auto *nextCard = plainCard(22);
    nextCard->setTint(Tok::SurfaceAlt());
    nextCard->body()->setSpacing(Theme::px(8));
    nextCard->body()->addWidget(labelled(QStringLiteral("Materi berikutnya"), Type::Tiny,
                                         QFont::Bold, Tok::InkMuted()));
    nextCard->body()->addWidget(text(QStringLiteral("Pikir Dulu Sebelum Berbagi"),
                                     Type::Subhead, QFont::Bold, Tok::Ink()));
    auto *nextLink = new LinkButton(QStringLiteral("Buka materi"));
    nextLink->setColor(Tok::Ink());
    QObject::connect(nextLink, &QAbstractButton::clicked, nextLink,
                     [router] { router.openLesson(QStringLiteral("pikir-dulu")); });
    nextCard->body()->addWidget(nextLink, 0, Qt::AlignLeft);
    side->addWidget(nextCard);
    side->addStretch(1);

    split->addLayout(side, 3);

    auto *splitHost = new QWidget();
    splitHost->setLayout(split);
    col->addWidget(splitHost);

    // Bottom bar
    auto *bottom = plainCard(20);
    bottom->setTint(Tok::MintSoft());
    bottom->setBorder(Tok::MintLine());
    auto *bottomRow = row(16);
    auto *bottomCopy = new QVBoxLayout();
    bottomCopy->setContentsMargins(0, 0, 0, 0);
    bottomCopy->setSpacing(Theme::px(4));
    bottomCopy->addWidget(text(QStringLiteral("Sudah selesai membaca?"), Type::Subhead,
                               QFont::Bold, Tok::Ink()));
    bottomCopy->addWidget(meta(QStringLiteral("Uji pemahamanmu dengan lima soal singkat.")));
    bottomRow->addLayout(bottomCopy, 1);
    auto *toQuiz = new PrimaryButton(QStringLiteral("Kerjakan kuis"));
    QObject::connect(toQuiz, &QAbstractButton::clicked, toQuiz, [router] { router.go(Page::Kuis); });
    bottomRow->addWidget(toQuiz);
    bottom->body()->addLayout(bottomRow);
    col->addWidget(bottom);

    return page;
}

// ---------------------------------------------------------------- Kuis

namespace {

struct QuizState {
    int index = 0;
    int chosen = -1;
    int answered = 0;
    int correct = 0;
    bool reported = false;
    QVector<int> picked;
};

}  // namespace

QWidget *kuis(const Router &router)
{
    const Quiz &quiz = Data::quizzes().first();
    auto state = std::make_shared<QuizState>();
    state->picked.fill(-1, quiz.questions.size());

    auto *page = new QWidget();
    auto *outer = new QHBoxLayout(page);
    outer->setContentsMargins(Theme::px(44), Theme::px(26), Theme::px(44), Theme::px(40));
    auto *holder = new QWidget();
    holder->setMaximumWidth(Theme::px(820));
    auto *col = new QVBoxLayout(holder);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(Theme::px(18));
    outer->addStretch(1);
    outer->addWidget(holder, 200);
    outer->addStretch(1);

    auto *crumb = row(8);
    auto *back = new LinkButton(QStringLiteral("Materi"), false);
    back->setColor(Tok::InkMuted());
    QObject::connect(back, &QAbstractButton::clicked, back, [router] { router.go(Page::Materi); });
    crumb->addWidget(back);
    crumb->addWidget(meta(QStringLiteral("/")));
    crumb->addWidget(meta(QStringLiteral("Kuis interaktif")));
    crumb->addStretch(1);
    crumb->addWidget(meta(QStringLiteral("3 menit · 5 soal · +30 poin")));
    auto *crumbHost = new QWidget();
    crumbHost->setLayout(crumb);
    col->addWidget(crumbHost);

    // Static shell, dynamic body swapped by refresh().
    auto *stage = new QWidget();
    auto *stageBox = new QVBoxLayout(stage);
    stageBox->setContentsMargins(0, 0, 0, 0);
    stageBox->setSpacing(Theme::px(18));
    col->addWidget(stage);
    col->addStretch(1);

    // The renderer re-installs itself as the quiz advances, so every callback
    // holds a shared copy instead of a reference to this stack frame.
    auto refresh = std::make_shared<std::function<void()>>();
    *refresh = [state, stage, stageBox, quiz, router, refresh] {
        QLayoutItem *item = nullptr;
        while ((item = stageBox->takeAt(0)) != nullptr) {
            if (item->widget())
                item->widget()->deleteLater();
            delete item;
        }

        auto *headCard = plainCard(26);
        headCard->body()->setSpacing(Theme::px(10));
        auto *headTop = row(12);
        headTop->addWidget(labelled(quiz.category, Type::Tiny, QFont::Bold, Tok::Mint()));
        headTop->addStretch(1);
        headTop->addWidget(meta(QStringLiteral("Soal %1 dari %2")
                                    .arg(qMin(state->index + 1, quiz.questions.size()))
                                    .arg(quiz.questions.size())));
        headCard->body()->addLayout(headTop);
        auto *bar = new ProgressBar();
        bar->setValue(int(100.0 * state->index / quiz.questions.size()));
        bar->setColors(Tok::Mint(), QColor(0xE7, 0xEE, 0xF5));
        headCard->body()->addWidget(bar);

        if (state->index >= quiz.questions.size()) {
            stageBox->addWidget(headCard);
            int pct = quiz.questions.isEmpty() ? 0
                                               : qRound(100.0 * state->correct / quiz.questions.size());
            auto *result = plainCard(30);
            result->body()->setSpacing(Theme::px(14));
            result->body()->addWidget(new Eyebrow(QStringLiteral("Kuis selesai"), Tok::Mint()));
            auto *scoreRow = row(18);
            auto *scoreBox = new QVBoxLayout();
            scoreBox->setContentsMargins(0, 0, 0, 0);
            scoreBox->setSpacing(0);
            scoreBox->addWidget(text(QStringLiteral("%1").arg(pct), Type::Display, QFont::ExtraBold,
                                     Tok::Ink()));
            scoreBox->addWidget(meta(QStringLiteral("dari 100")));
            scoreRow->addLayout(scoreBox);
            scoreRow->addSpacing(Theme::px(10));
            auto *verdict = new QVBoxLayout();
            verdict->setContentsMargins(0, 0, 0, 0);
            verdict->setSpacing(Theme::px(4));
            verdict->addWidget(text(pct >= 80 ? QStringLiteral("Pemahamanmu kuat")
                                               : QStringLiteral("Bagus, terus berlatih"),
                                     Type::Headline, QFont::Bold, Tok::Ink()));
            QLabel *verdictCopy = text(
                QStringLiteral("%1 dari %2 jawaban benar. Kamu mendapat +%3 poin untuk sesi ini.")
                    .arg(state->correct)
                    .arg(quiz.questions.size())
                    .arg(quiz.points),
                Type::Body, QFont::Normal, Tok::InkSoft());
            verdictCopy->setWordWrap(true);
            verdict->addWidget(verdictCopy);
            scoreRow->addLayout(verdict, 1);
            result->body()->addLayout(scoreRow);

            result->body()->addWidget(new Divider());
            result->body()->addWidget(labelled(QStringLiteral("Tinjau jawaban"), Type::Tiny,
                                               QFont::Bold, Tok::InkMuted()));
            for (int i = 0; i < quiz.questions.size(); ++i) {
                const QuizQuestion &q = quiz.questions.at(i);
                const bool ok = state->picked.value(i, -1) == q.answer;
                auto *line = row(10);
                line->addWidget(new IconBadge(ok ? Icon::Check : Icon::Info,
                                              ok ? Tok::MintSoft() : QColor(0xFD, 0xED, 0xED),
                                              ok ? Tok::Mint() : QColor(0xC0, 0x4A, 0x4A), 26));
                QLabel *value = text(QStringLiteral("Soal %1 · %2").arg(i + 1).arg(
                                         ok ? QStringLiteral("Benar")
                                            : QStringLiteral("Jawaban tepat: %1")
                                                  .arg(q.options.at(q.answer).letter)),
                                     Type::Small, QFont::Medium, Tok::InkSoft());
                value->setWordWrap(true);
                line->addWidget(value, 1);
                result->body()->addLayout(line);
            }

            auto *actions = row(12);
            auto *retry = new GhostButton(QStringLiteral("Ulangi kuis"));
            QObject::connect(retry, &QAbstractButton::clicked, retry, [router] { router.go(Page::Kuis); });
            auto *next = new PrimaryButton(QStringLiteral("Lanjut belajar"));
            QObject::connect(next, &QAbstractButton::clicked, next, [router] {
                router.go(Page::Simulasi);
            });
            actions->addWidget(retry);
            actions->addWidget(next);
            actions->addStretch(1);
            result->body()->addLayout(actions);
            stageBox->addWidget(result);
            stageBox->addStretch(1);
            if (!state->reported) {
                state->reported = true;
                router.finishQuiz(state->correct, quiz.questions.size());
            }
            return;
        }

        const QuizQuestion &q = quiz.questions.at(state->index);
        auto *question = plainCard(28);
        question->body()->setSpacing(Theme::px(16));
        question->body()->addWidget(new Eyebrow(QStringLiteral("Pertanyaan %1").arg(state->index + 1),
                                                Tok::Mint()));
        QLabel *prompt = text(q.prompt, Type::Title, QFont::Bold, Tok::Ink());
        prompt->setWordWrap(true);
        question->body()->addWidget(prompt);

        QVector<OptionRow *> rows;
        for (const QuizOption &option : q.options) {
            auto *option_ = new OptionRow(option.letter, option.text);
            rows.append(option_);
            question->body()->addWidget(option_);
        }

        bool answered = state->answered > state->index;
        if (answered) {
            for (int i = 0; i < rows.size(); ++i) {
                if (i == q.answer)
                    rows[i]->setState(2);
                else if (i == state->picked.value(state->index, -1))
                    rows[i]->setState(3);
                else
                    rows[i]->setState(0);
                rows[i]->setEnabled(false);
            }
            const bool ok = state->picked.value(state->index, -1) == q.answer;
            question->body()->addWidget(noticeBanner(
                ok ? Icon::Check : Icon::Info,
                ok ? Tok::MintSoft() : QColor(0xFF, 0xF6, 0xE8),
                ok ? Tok::MintLine() : Tok::WarnLine(),
                ok ? Tok::Mint() : Tok::Warn(), ok ? QStringLiteral("Jawaban benar")
                                                   : QStringLiteral("Belum tepat"),
                q.explanation));
        }

        auto *actions = row(12);
        actions->addStretch(1);
        if (!answered) {
            auto *submit = new PrimaryButton(QStringLiteral("Kirim jawaban"));
            submit->setEnabled(state->chosen >= 0);
            QObject::connect(submit, &QAbstractButton::clicked, submit, [state, refresh, q] {
                if (state->chosen < 0)
                    return;
                state->picked[state->index] = state->chosen;
                if (state->chosen == q.answer)
                    ++state->correct;
                ++state->answered;
                (*refresh)();
            });
            actions->insertWidget(0, submit);
            for (int i = 0; i < rows.size(); ++i) {
                rows[i]->setState(0);
                QObject::connect(rows[i], &QAbstractButton::clicked, rows[i],
                                 [state, rows, i, refresh] {
                                     state->chosen = i;
                                     for (int j = 0; j < rows.size(); ++j)
                                         rows[j]->setState(j == i ? 1 : 0);
                                     (*refresh)();
                                 });
            }
            if (state->chosen >= 0)
                rows[state->chosen]->setState(1);
        } else {
            auto *next = new PrimaryButton(state->index + 1 >= quiz.questions.size()
                                               ? QStringLiteral("Lihat hasil")
                                               : QStringLiteral("Soal berikutnya"));
            QObject::connect(next, &QAbstractButton::clicked, next, [state, refresh] {
                ++state->index;
                state->chosen = -1;
                (*refresh)();
            });
            actions->insertWidget(0, next);
        }
        question->body()->addLayout(actions);
        stageBox->addWidget(question);
        stageBox->addStretch(1);
    };

    // Count correct answers as soon as a question is graded.
    Q_UNUSED(state)
    (*refresh)();
    return page;
}

QWidget *kuisHasil(const Router &router)
{
    // The quiz page renders its own result sheet; this route exists so a
    // persisted score can be reopened later from the dashboard.
    return kuis(router);
}

}  // namespace Pages