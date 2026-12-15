#include "pages.h"

#include "state.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <QPainter>
#include <QVBoxLayout>
#include <functional>
#include <memory>

namespace Pages {

namespace {

class ChoiceRow : public QAbstractButton
{
public:
    ChoiceRow(const QString &letter, const QString &value, const QString &consequence,
              QWidget *parent = nullptr)
        : QAbstractButton(parent), m_letter(letter), m_value(value), m_consequence(consequence)
    {
        setText(value);
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::StrongFocus);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
        setMinimumHeight(Theme::px(74));
    }

    void setSelected(bool selected)
    {
        m_selected = selected;
        update();
    }

    void setVerified(bool verified, bool best)
    {
        m_verified = verified;
        m_best = best;
        update();
    }

    QSize sizeHint() const override { return QSize(Theme::px(460), Theme::px(76)); }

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
        QColor badgeInk = Tok::Lilac();

        if (m_selected) {
            border = Tok::Lilac();
            fill = QColor(0xF6, 0xF2, 0xFE);
            badgeFill = Tok::Lilac();
            badgeInk = Qt::white;
        }
        if (m_verified) {
            if (m_best) {
                border = Tok::Mint();
                fill = Tok::MintSoft();
                badgeFill = Tok::Mint();
                badgeInk = Qt::white;
            } else {
                border = QColor(0xDC, 0xD8, 0xE4);
                fill = Tok::SurfaceAlt();
                badgeFill = QColor(0xDD, 0xDA, 0xE4);
                badgeInk = Tok::InkMuted();
            }
        }

        p.setPen(QPen(border, m_selected || m_verified ? 1.4 : 1));
        p.setBrush(fill);
        p.drawRoundedRect(QRectF(rect()).adjusted(0.6, 0.6, -0.6, -0.6), Theme::px(14),
                          Theme::px(14));

        const QRectF badge(Theme::px(16), Theme::px(16), Theme::px(28), Theme::px(28));
        p.setPen(Qt::NoPen);
        p.setBrush(badgeFill);
        p.drawRoundedRect(badge, Theme::px(9), Theme::px(9));
        p.setPen(badgeInk);
        p.setFont(Theme::label(Type::Tiny, QFont::Bold));
        p.drawText(badge, Qt::AlignCenter, m_letter);

        p.setPen(Tok::Ink());
        p.setFont(Theme::font(Type::Body, QFont::DemiBold));
        p.drawText(QRectF(rect()).adjusted(Theme::px(56), Theme::px(14), -Theme::px(16),
                                           -Theme::px(38)),
                   Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap, m_value);

        p.setPen(Tok::InkMuted());
        p.setFont(Theme::font(Type::Tiny, QFont::Normal));
        p.drawText(QRectF(rect()).adjusted(Theme::px(56), height() - Theme::px(32),
                                           -Theme::px(16), -Theme::px(10)),
                   Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap, m_consequence);
    }

private:
    QString m_letter;
    QString m_value;
    QString m_consequence;
    bool m_hover = false;
    bool m_selected = false;
    bool m_verified = false;
    bool m_best = false;
};

QWidget *valueCard(const Simulation &simulation)
{
    auto *card = plainCard(22);
    card->setTint(Tok::Ink());
    auto *line = row(14);
    line->addWidget(new IconBadge(Icon::Scale, QColor(255, 255, 255, 28), Tok::Mint(), 38));
    auto *copy = new QVBoxLayout();
    copy->setContentsMargins(0, 0, 0, 0);
    copy->setSpacing(Theme::px(3));
    copy->addWidget(labelled(QStringLiteral("Nilai etika"), Type::Tiny, QFont::Bold, QColor(0x5E, 0xE0, 0xB8)));
    copy->addWidget(text(simulation.valueName, Type::Headline, QFont::Bold, Qt::white));
    copy->addWidget(text(simulation.valueLine, Type::Small, QFont::Normal,
                         QColor(0xC6, 0xD6, 0xE6)));
    line->addLayout(copy, 1);
    card->body()->addLayout(line);
    return card;
}

}  // namespace

// ---------------------------------------------------------------- Simulasi catalog

QWidget *simulasi(const Router &router)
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

    col->addWidget(pageHeader(QStringLiteral("Simulasi kasus"),
                              QStringLiteral("Kalau kamu di posisi ini?"),
                              QStringLiteral("Situasi nyata di kampus dengan tiga pilihan sikap. "
                                             "Setiap pilihan memperlihatkan konsekuensinya sendiri — "
                                             "tidak ada yang dinilai sebelum kamu mencoba."),
                              QStringLiteral("%1 skenario · 3 menit per kasus")
                                  .arg(Data::simulations().size())));

    auto *feature = plainCard(26);
    feature->setTint(QColor(0xF7, 0xF4, 0xFD));
    feature->setBorder(QColor(0xE9, 0xE2, 0xF6));
    auto *featureRow = row(26);

    auto *featureCopy = new QVBoxLayout();
    featureCopy->setContentsMargins(0, 0, 0, 0);
    featureCopy->setSpacing(Theme::px(10));
    featureCopy->addWidget(new Eyebrow(QStringLiteral("Paling sering dipilih"), Tok::Lilac()));
    QLabel *featureTitle = text(QStringLiteral("Jujur, meski tak ada yang melihat."),
                                Type::Title, QFont::ExtraBold, Tok::Ink());
    featureTitle->setWordWrap(true);
    featureCopy->addWidget(featureTitle);
    featureCopy->addWidget(body(QStringLiteral("Ujian tanpa pengawasan dosen, teman di sebelahmu "
                                               "menawarkan jawaban. Apa yang kamu lakukan?")));
    auto *featureAction = new PrimaryButton(QStringLiteral("Coba simulasi"));
    QObject::connect(featureAction, &QAbstractButton::clicked, featureAction, [router] {
        router.openSimulation(QStringLiteral("ujian-tanpa-pengawasan"));
    });
    featureCopy->addWidget(featureAction, 0, Qt::AlignLeft);
    featureCopy->addStretch(1);
    featureRow->addLayout(featureCopy, 5);

    auto *featureArt = new Illustration(Illustration::Exam);
    featureArt->setHeight(190);
    featureRow->addWidget(featureArt, 4, Qt::AlignVCenter);
    feature->body()->addLayout(featureRow);
    col->addWidget(feature);

    auto *grid = new QGridLayout();
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(Theme::px(18));
    grid->setVerticalSpacing(Theme::px(18));
    int i = 0;
    for (const Simulation &sim : Data::simulations()) {
        if (sim.slug == QStringLiteral("ujian-tanpa-pengawasan"))
            continue;
        grid->addWidget(simulationCard(sim, [router, slug = sim.slug] {
                            router.openSimulation(slug);
                        }),
                        i / 2, i % 2);
        ++i;
    }
    grid->setColumnStretch(0, 1);
    grid->setColumnStretch(1, 1);
    auto *gridHost = new QWidget();
    gridHost->setLayout(grid);
    col->addWidget(gridHost);

    auto *footnote = plainCard(20);
    footnote->setTint(Tok::SurfaceAlt());
    auto *footLine = row(12);
    footLine->addWidget(new IconBadge(Icon::Info, Tok::SkySoft(), Tok::Sky(), 32));
    footLine->addWidget(muted(QStringLiteral("Simulasi tidak memberi nilai benar atau salah. "
                                             "Kamu memilih, lalu membaca apa yang mungkin terjadi "
                                             "setelahnya.")), 1);
    footnote->body()->addLayout(footLine);
    col->addWidget(footnote);

    col->addStretch(1);
    return page;
}

// ---------------------------------------------------------------- Simulasi detail

QWidget *simulasiDetail(const Router &router)
{
    const Simulation &sim = Data::simulation(router.currentSimulation());
    auto chosen = std::make_shared<int>(-1);
    auto verified = std::make_shared<bool>(false);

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

    auto *crumb = row(8);
    auto *back = new LinkButton(QStringLiteral("Simulasi"), false);
    back->setColor(Tok::InkMuted());
    QObject::connect(back, &QAbstractButton::clicked, back, [router] { router.go(Page::Simulasi); });
    crumb->addWidget(back);
    crumb->addWidget(meta(QStringLiteral("/")));
    crumb->addWidget(meta(sim.category));
    crumb->addStretch(1);
    crumb->addWidget(meta(QStringLiteral("%1 menit · 3 pilihan").arg(sim.minutes)));
    auto *crumbHost = new QWidget();
    crumbHost->setLayout(crumb);
    col->addWidget(crumbHost);

    auto *split = row(24);

    auto *main = new QVBoxLayout();
    main->setContentsMargins(0, 0, 0, 0);
    main->setSpacing(Theme::px(18));

    auto *situation = plainCard(28);
    situation->body()->setSpacing(Theme::px(14));
    auto *sitTop = row(12);
    sitTop->addWidget(new IconBadge(Icon::Compass, Tok::LilacSoft(), Tok::Lilac(), 38));
    auto *sitCopy = new QVBoxLayout();
    sitCopy->setContentsMargins(0, 0, 0, 0);
    sitCopy->setSpacing(Theme::px(2));
    sitCopy->addWidget(labelled(sim.category, Type::Tiny, QFont::Bold, Tok::Lilac()));
    sitCopy->addWidget(meta(QStringLiteral("Ujian tanpa pengawasan")));
    sitTop->addLayout(sitCopy, 1);
    sitTop->addWidget(meta(QStringLiteral("Kasus %1").arg(QStringLiteral("01"))), 0,
                      Qt::AlignVCenter);
    situation->body()->addLayout(sitTop);
    QLabel *headline = text(sim.title, Type::Title, QFont::ExtraBold, Tok::Ink());
    headline->setWordWrap(true);
    situation->body()->addWidget(headline);
    situation->body()->addWidget(body(sim.situation));
    main->addWidget(situation);

    auto *art = new Illustration(Illustration::Exam);
    art->setHeight(210);
    main->addWidget(art);

    auto *promptCard = plainCard(26);
    promptCard->body()->setSpacing(Theme::px(12));
    promptCard->body()->addWidget(new Eyebrow(QStringLiteral("Situasi"), Tok::Mint()));
    QLabel *promptLabel = text(sim.prompt, Type::Body, QFont::Normal, Tok::InkSoft());
    promptLabel->setWordWrap(true);
    promptCard->body()->addWidget(promptLabel);
    promptCard->body()->addWidget(new Divider());
    promptCard->body()->addWidget(labelled(QStringLiteral("Apa yang kamu lakukan?"), Type::Tiny,
                                           QFont::Bold, Tok::InkMuted()));
    main->addWidget(promptCard);

    QVector<ChoiceRow *> rows;
    for (const SimulationChoice &choice : sim.choices) {
        auto *row_ = new ChoiceRow(choice.letter, choice.label, QString());
        rows.append(row_);
        main->addWidget(row_);
    }

    auto *feedbackHost = new QWidget();
    auto *feedbackBox = new QVBoxLayout(feedbackHost);
    feedbackBox->setContentsMargins(0, 0, 0, 0);
    feedbackBox->setSpacing(Theme::px(14));
    main->addWidget(feedbackHost);

    auto *actions = row(12);
    actions->addStretch(1);
    main->addLayout(actions);

    auto *verify = new PrimaryButton(QStringLiteral("Lihat konsekuensi"));
    verify->setEnabled(false);
    actions->insertWidget(0, verify);

    auto *continueBtn = new PrimaryButton(QStringLiteral("Baca hasil lengkap"));
    continueBtn->setVisible(false);
    actions->insertWidget(1, continueBtn);

    // Rebuilds the feedback block in place; shared so click handlers outlive
    // this stack frame.
    auto paintFeedback = std::make_shared<std::function<void()>>();
    *paintFeedback = [verified, chosen, sim, feedbackBox, continueBtn, verify, rows,
                      paintFeedback] {
        QLayoutItem *item = nullptr;
        while ((item = feedbackBox->takeAt(0)) != nullptr) {
            if (item->widget())
                item->widget()->deleteLater();
            delete item;
        }
        if (!*verified || *chosen < 0)
            return;

        const SimulationChoice &choice = sim.choices.at(*chosen);
        for (int i = 0; i < rows.size(); ++i) {
            rows[i]->setEnabled(false);
            rows[i]->setSelected(i == *chosen);
            rows[i]->setVerified(true, sim.choices.at(i).best);
        }

        auto *card = plainCard(24);
        card->setTint(choice.best ? Tok::MintSoft() : QColor(0xFF, 0xF9, 0xF1));
        card->setBorder(choice.best ? Tok::MintLine() : Tok::WarnLine());
        card->body()->setSpacing(Theme::px(10));
        auto *top = row(12);
        top->addWidget(new IconBadge(choice.best ? Icon::Check : Icon::Info,
                                     QColor(255, 255, 255, 210),
                                     choice.best ? Tok::Mint() : Tok::Warn(), 34));
        auto *copy = new QVBoxLayout();
        copy->setContentsMargins(0, 0, 0, 0);
        copy->setSpacing(Theme::px(2));
        copy->addWidget(labelled(choice.best ? QStringLiteral("Pilihan yang paling menjaga nilai")
                                             : QStringLiteral("Pilihan ini punya risiko"),
                                 Type::Tiny, QFont::Bold,
                                 choice.best ? Tok::Mint() : Tok::Warn()));
        copy->addWidget(text(QStringLiteral("Pilihan %1").arg(choice.letter), Type::Subhead,
                             QFont::Bold, Tok::Ink()));
        top->addLayout(copy, 1);
        card->body()->addLayout(top);
        QLabel *c1 = text(choice.consequence, Type::Body, QFont::Normal, Tok::InkSoft());
        c1->setWordWrap(true);
        card->body()->addWidget(c1);
        QLabel *c2 = text(choice.feedback, Type::Small, QFont::Medium, Tok::InkMuted());
        c2->setWordWrap(true);
        card->body()->addWidget(c2);
        feedbackBox->addWidget(card);

        verify->setVisible(false);
        continueBtn->setVisible(true);
    };

    for (int i = 0; i < rows.size(); ++i) {
        QObject::connect(rows[i], &QAbstractButton::clicked, rows[i],
                         [chosen, verified, rows, i, verify, paintFeedback] {
                             if (*verified)
                                 return;
                             *chosen = i;
                             for (int j = 0; j < rows.size(); ++j)
                                 rows[j]->setSelected(j == i);
                             verify->setEnabled(true);
                         });
    }

    QObject::connect(verify, &QAbstractButton::clicked, verify,
                     [verified, chosen, paintFeedback] {
                         if (*chosen < 0)
                             return;
                         *verified = true;
                         (*paintFeedback)();
                     });
    QObject::connect(continueBtn, &QAbstractButton::clicked, continueBtn,
                     [router, sim, chosen, continueBtn] {
                         continueBtn->setEnabled(false);
                         router.finishSimulation(sim.slug, *chosen);
                     });

    split->addLayout(main, 7);

    auto *side = new QVBoxLayout();
    side->setContentsMargins(0, 0, 0, 0);
    side->setSpacing(Theme::px(16));
    side->addWidget(valueCard(sim));

    auto *howCard = plainCard(22);
    howCard->body()->setSpacing(Theme::px(10));
    howCard->body()->addWidget(labelled(QStringLiteral("Cara memakai"), Type::Tiny, QFont::Bold,
                                        Tok::InkMuted()));
    const QStringList steps = {
        QStringLiteral("Baca situasinya sampai selesai."),
        QStringLiteral("Pilih satu sikap yang paling mungkin kamu ambil."),
        QStringLiteral("Lihat konsekuensi sebelum menilai pilihanmu."),
    };
    int n = 0;
    for (const QString &step : steps) {
        ++n;
        auto *line = row(10);
        auto *num = new QLabel(QString::number(n));
        num->setFont(Theme::label(Type::Tiny, QFont::Bold));
        num->setFixedSize(Theme::px(22), Theme::px(22));
        num->setAlignment(Qt::AlignCenter);
        num->setStyleSheet(QStringLiteral("background: %1; color: %2; border-radius: %3px;")
                               .arg(Tok::SurfaceAlt().name(), Tok::Lilac().name(),
                                    QString::number(Theme::px(7))));
        num->setAttribute(Qt::WA_StyledBackground, true);
        line->addWidget(num, 0, Qt::AlignTop);
        QLabel *value = text(step, Type::Small, QFont::Normal, Tok::InkSoft());
        value->setWordWrap(true);
        line->addWidget(value, 1);
        howCard->body()->addLayout(line);
    }
    side->addWidget(howCard);

    auto *otherCard = plainCard(22);
    otherCard->setTint(Tok::SurfaceAlt());
    otherCard->body()->setSpacing(Theme::px(8));
    otherCard->body()->addWidget(labelled(QStringLiteral("Kasus lain"), Type::Tiny, QFont::Bold,
                                          Tok::InkMuted()));
    otherCard->body()->addWidget(text(QStringLiteral("Satu kelompok, satu komitmen."), Type::Small,
                                      QFont::Bold, Tok::Ink()));
    otherCard->body()->addWidget(meta(QStringLiteral("Tanggung Jawab · 4 menit")));
    auto *otherLink = new LinkButton(QStringLiteral("Buka kasus"));
    otherLink->setColor(Tok::Ink());
    QObject::connect(otherLink, &QAbstractButton::clicked, otherLink, [router] {
        router.openSimulation(QStringLiteral("satu-kelompok"));
    });
    otherCard->body()->addWidget(otherLink, 0, Qt::AlignLeft);
    side->addWidget(otherCard);
    side->addStretch(1);

    split->addLayout(side, 3);

    auto *splitHost = new QWidget();
    splitHost->setLayout(split);
    col->addWidget(splitHost);

    return page;
}

// ---------------------------------------------------------------- Simulasi result

QWidget *simulasiHasil(const Router &router)
{
    const Simulation &sim = Data::simulation(router.currentSimulation());
    const int index = qBound(0, router.lastSimulationChoice(), sim.choices.size() - 1);
    const SimulationChoice &choice = sim.choices.at(index);
    const bool best = choice.best;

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

    auto *hero = plainCard(30);
    hero->setTint(best ? QColor(0xF2, 0xFA, 0xF6) : QColor(0xFF, 0xF9, 0xF1));
    hero->setBorder(best ? QColor(0xDC, 0xEF, 0xE5) : Tok::WarnLine());
    auto *heroRow = row(26);
    auto *heroCopy = new QVBoxLayout();
    heroCopy->setContentsMargins(0, 0, 0, 0);
    heroCopy->setSpacing(Theme::px(10));
    heroCopy->addWidget(new Eyebrow(QStringLiteral("Hasil simulasi"), best ? Tok::Mint() : Tok::Warn()));
    QLabel *title = text(best ? QStringLiteral("Kamu memilih untuk jujur")
                              : QStringLiteral("Pilihan itu menyisakan risiko"),
                         Type::Title, QFont::ExtraBold, Tok::Ink());
    title->setWordWrap(true);
    heroCopy->addWidget(title);
    QLabel *leadCopy = text(choice.feedback, Type::Body, QFont::Normal, Tok::InkSoft());
    leadCopy->setWordWrap(true);
    heroCopy->addWidget(leadCopy);

    auto *chips = row(10);
    auto *points = new QWidget();
    points->setFixedHeight(Theme::px(32));
    auto *pointsRow = row(8);
    pointsRow->setContentsMargins(Theme::px(12), 0, Theme::px(14), 0);
    pointsRow->addWidget(new IconBadge(Icon::Star, Tok::AccentSoft(), Tok::Peach(), 22));
    pointsRow->addWidget(text(QStringLiteral("+40 poin"), Type::Small, QFont::Bold, Tok::Peach()));
    points->setLayout(pointsRow);
    points->setStyleSheet(QStringLiteral("background: %1; border-radius: %2px;")
                              .arg(Tok::AccentSoft().name(), QString::number(Theme::px(16))));

    points->setAttribute(Qt::WA_StyledBackground, true);
    chips->addWidget(points);
    chips->addWidget(new SparkleChip(QStringLiteral("Simulasi selesai")));
    chips->addStretch(1);
    heroCopy->addLayout(chips);
    heroRow->addLayout(heroCopy, 1);
    hero->body()->addLayout(heroRow);
    col->addWidget(hero);

    // Chosen answer recap
    auto *recap = plainCard(24);
    recap->body()->setSpacing(Theme::px(12));
    auto *recapTop = row(12);
    recapTop->addWidget(new IconBadge(Icon::Compass, Tok::LilacSoft(), Tok::Lilac(), 36));
    auto *recapCopy = new QVBoxLayout();
    recapCopy->setContentsMargins(0, 0, 0, 0);
    recapCopy->setSpacing(Theme::px(2));
    recapCopy->addWidget(labelled(QStringLiteral("Jawabanmu"), Type::Tiny, QFont::Bold,
                                  Tok::Lilac()));
    recapCopy->addWidget(text(QStringLiteral("Pilihan %1").arg(choice.letter), Type::Small,
                              QFont::Bold, Tok::Ink()));
    recapTop->addLayout(recapCopy, 1);
    recap->body()->addLayout(recapTop);
    QLabel *answer = text(choice.label, Type::Headline, QFont::Bold, Tok::Ink());
    answer->setWordWrap(true);
    recap->body()->addWidget(answer);
    QLabel *consequence = text(choice.consequence, Type::Body, QFont::Normal, Tok::InkSoft());
    consequence->setWordWrap(true);
    recap->body()->addWidget(consequence);
    recap->body()->addWidget(new Divider());
    auto *bestLine = row(10);
    bestLine->addWidget(new IconBadge(Icon::Check, Tok::MintSoft(), Tok::Mint(), 26));
    QLabel *bestCopy = text(QStringLiteral("Pilihan yang paling menjaga nilai: %1. %2")
                                .arg(sim.choices.at(0).letter, sim.choices.at(0).label),
                            Type::Small, QFont::Medium, Tok::InkSoft());
    bestCopy->setWordWrap(true);
    bestLine->addWidget(bestCopy, 1);
    recap->body()->addLayout(bestLine);
    col->addWidget(recap);

    // Outcomes
    auto *outcomes = plainCard(26);
    outcomes->body()->setSpacing(Theme::px(14));
    outcomes->body()->addWidget(text(QStringLiteral("Apa yang terjadi setelahnya?"), Type::Headline,
                                     QFont::Bold, Tok::Ink()));
    int n = 0;
    for (const QString &outcome : sim.outcomes) {
        ++n;
        auto *line = row(14);
        auto *num = new QLabel(QStringLiteral("%1").arg(n, 2, 10, QLatin1Char('0')));
        num->setFont(Theme::label(Type::Tiny, QFont::Bold));
        num->setFixedSize(Theme::px(30), Theme::px(30));
        num->setAlignment(Qt::AlignCenter);
        num->setStyleSheet(QStringLiteral("background: %1; color: %2; border-radius: %3px;")
                               .arg(Tok::MintSoft().name(), Tok::Mint().name(),
                                    QString::number(Theme::px(9))));

        num->setAttribute(Qt::WA_StyledBackground, true);
        line->addWidget(num, 0, Qt::AlignTop);
        auto *copy = new QVBoxLayout();
        copy->setContentsMargins(0, 0, 0, 0);
        copy->setSpacing(Theme::px(2));
        const QStringList parts = outcome.split(QStringLiteral(". "));
        copy->addWidget(text(parts.value(0), Type::Body, QFont::DemiBold, Tok::Ink()));
        if (parts.size() > 1)
            copy->addWidget(body(parts.mid(1).join(QStringLiteral(". "))));
        line->addLayout(copy, 1);
        outcomes->body()->addLayout(line);
        if (n < sim.outcomes.size())
            outcomes->body()->addWidget(new Divider());
    }
    col->addWidget(outcomes);

    // Value card + reflection
    auto *split = row(20);
    split->addWidget(valueCard(sim), 2);

    auto *reflect = plainCard(24);
    reflect->setTint(Tok::SurfaceAlt());
    reflect->body()->setSpacing(Theme::px(8));
    reflect->body()->addWidget(labelled(QStringLiteral("Refleksi"), Type::Tiny, QFont::Bold,
                                        Tok::InkMuted()));
    reflect->body()->addWidget(text(sim.reflectionLead, Type::Subhead, QFont::Bold, Tok::Ink()));
    QLabel *reflectCopy = text(sim.reflectionBody, Type::Small, QFont::Normal, Tok::InkSoft());
    reflectCopy->setWordWrap(true);
    reflect->body()->addWidget(reflectCopy);
    split->addWidget(reflect, 3);

    auto *splitHost = new QWidget();
    splitHost->setLayout(split);
    col->addWidget(splitHost);

    auto *actions = row(12);
    auto *retry = new GhostButton(QStringLiteral("Coba pilihan lain"));
    QObject::connect(retry, &QAbstractButton::clicked, retry, [router, sim] {
        router.openSimulation(sim.slug);
    });
    auto *next = new PrimaryButton(QStringLiteral("Lanjut ke kasus berikutnya"));
    QObject::connect(next, &QAbstractButton::clicked, next, [router] { router.go(Page::Simulasi); });
    auto *home = new LinkButton(QStringLiteral("Kembali ke dasbor"));
    home->setColor(Tok::InkMuted());
    QObject::connect(home, &QAbstractButton::clicked, home, [router] { router.go(Page::Dasbor); });
    actions->addWidget(retry);
    actions->addWidget(next);
    actions->addStretch(1);
    actions->addWidget(home, 0, Qt::AlignVCenter);
    auto *actionsHost = new QWidget();
    actionsHost->setLayout(actions);
    col->addWidget(actionsHost);

    col->addStretch(1);
    return page;
}

}  // namespace Pages