#include "pages.h"

#include "state.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>

// ---------------------------------------------------------------- ClickCard

void ClickCard::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_pressed = true;
        setCursor(Qt::PointingHandCursor);
    }
    Card::mousePressEvent(event);
}

void ClickCard::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_pressed && rect().contains(event->pos()) && onClick)
        onClick();
    m_pressed = false;
    Card::mouseReleaseEvent(event);
}

void ClickCard::enterEvent(QEnterEvent *event)
{
    setCursor(Qt::PointingHandCursor);
    Card::enterEvent(event);
}

void ClickCard::leaveEvent(QEvent *event)
{
    unsetCursor();
    Card::leaveEvent(event);
}

namespace Pages {

// ---------------------------------------------------------------- text helpers

QLabel *h1(const QString &value)
{
    QLabel *l = text(value, Type::Display, QFont::ExtraBold, Tok::Ink());
    l->setWordWrap(true);
    return l;
}

QLabel *h2(const QString &value)
{
    QLabel *l = text(value, Type::Title, QFont::Bold, Tok::Ink());
    l->setWordWrap(true);
    return l;
}

QLabel *h3(const QString &value)
{
    QLabel *l = text(value, Type::Headline, QFont::Bold, Tok::Ink());
    l->setWordWrap(true);
    return l;
}

QLabel *body(const QString &value)
{
    QLabel *l = text(value, Type::Body, QFont::Normal, Tok::InkSoft());
    l->setWordWrap(true);
    return l;
}

QLabel *muted(const QString &value)
{
    QLabel *l = text(value, Type::Small, QFont::Normal, Tok::InkMuted());
    l->setWordWrap(true);
    return l;
}

QLabel *meta(const QString &value)
{
    QLabel *l = text(value, Type::Tiny, QFont::Medium, Tok::InkMuted());
    l->setWordWrap(true);
    return l;
}

// ---------------------------------------------------------------- containers

namespace {

QVBoxLayout *column(QWidget *page, int maxWidth = 1120, int top = 30, int bottom = 40)
{
    auto *outer = new QHBoxLayout(page);
    outer->setContentsMargins(Theme::px(44), Theme::px(top), Theme::px(44), Theme::px(bottom));
    outer->setSpacing(0);

    auto *holder = new QWidget(page);
    holder->setMaximumWidth(Theme::px(maxWidth));
    holder->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    auto *col = new QVBoxLayout(holder);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(Theme::px(20));

    outer->addStretch(1);
    outer->addWidget(holder, 200);
    outer->addStretch(1);
    return col;
}

}  // namespace

Card *plainCard(int padding)
{
    auto *card = new Card();
    card->setPadding(padding);
    card->body()->setSpacing(Theme::px(12));
    return card;
}

Card *tintCard(const QColor &tint, int padding)
{
    Card *card = plainCard(padding);
    card->setTint(tint);
    return card;
}

Category categoryFor(const QString &key)
{
    for (const Category &c : Data::categories())
        if (c.key == key)
            return c;
    return Data::categories().first();
}

}  // namespace Pages

ChipBadge::ChipBadge(const Category &category, QWidget *parent)
    : QWidget(parent), m_category(category)
{
    setFont(Theme::font(Type::Tiny, QFont::DemiBold));
    const QFontMetrics fm(font());
    const int dot = Theme::px(6);
    const int padLeft = Theme::px(13);
    const int padBetween = Theme::px(7);
    const int padRight = Theme::px(14);
    const int w = padLeft + dot + padBetween + fm.horizontalAdvance(category.name) + padRight;
    setFixedSize(w, Theme::px(30));
    setCursor(Qt::PointingHandCursor);
    setAttribute(Qt::WA_StyledBackground, true);

    auto *mark = new QWidget(this);
    mark->setFixedSize(dot, dot);
    mark->setObjectName(QStringLiteral("chipDot"));
    mark->setStyleSheet(QStringLiteral("QWidget#chipDot { background: %1; border-radius: %2px; }")
                            .arg(category.text.name(), QString::number(dot / 2)));
    mark->setAttribute(Qt::WA_StyledBackground, true);
    mark->move(padLeft, (Theme::px(30) - dot) / 2);
    mark->setAttribute(Qt::WA_TransparentForMouseEvents, true);

    auto *label = new QLabel(category.name, this);
    label->setFont(font());
    QPalette pal = label->palette();
    pal.setColor(QPalette::WindowText, category.text);
    label->setPalette(pal);
    label->setGeometry(padLeft + dot + padBetween, 0, w - padLeft - dot - padBetween,
                       Theme::px(30));
    label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    label->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    refresh();
}

void ChipBadge::setSelected(bool selected)
{
    m_selected = selected;
    refresh();
}

void ChipBadge::refresh()
{
    // Scoped so the tint does not cascade onto the dot (a bare selector would
    // match every child too, painting the dot the same colour as the chip).
    setObjectName(QStringLiteral("categoryChip"));
    const QString border = m_selected
        ? QStringLiteral("border: 1px solid %1;").arg(m_category.text.name())
        : QStringLiteral("border: 1px solid transparent;");
    setStyleSheet(QStringLiteral("QWidget#categoryChip { background: %1; border-radius: %2px; %3 }")
                      .arg(m_category.tint.name(), QString::number(Theme::px(15)), border));
}

void ChipBadge::mousePressEvent(QMouseEvent *)
{
    if (onClick)
        onClick();
}

namespace Pages {

ChipBadge *categoryChip(const Category &category)
{
    return new ChipBadge(category);
}

QWidget *sectionTitle(const QString &eyebrow, const QString &title, const QString &subtitle)
{
    auto *wrap = new QWidget();
    auto *box = new QVBoxLayout(wrap);
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(Theme::px(8));
    box->addWidget(new Eyebrow(eyebrow, Tok::Mint()));
    box->addWidget(h2(title));
    if (!subtitle.isEmpty())
        box->addWidget(body(subtitle));
    return wrap;
}

QWidget *pageHeader(const QString &eyebrow, const QString &title, const QString &subtitle,
                    const QString &metaLine)
{
    auto *wrap = new QWidget();
    auto *box = new QVBoxLayout(wrap);
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(Theme::px(10));
    box->addWidget(new Eyebrow(eyebrow, Tok::Mint()));
    box->addWidget(h1(title));
    if (!subtitle.isEmpty()) {
        QLabel *sub = text(subtitle, Type::Subhead, QFont::Normal, Tok::InkSoft());
        sub->setWordWrap(true);
        box->addWidget(sub);
    }
    if (!metaLine.isEmpty())
        box->addWidget(meta(metaLine));
    return wrap;
}

ClickCard *lessonCard(const Lesson &lesson, std::function<void()> open)
{
    const Category cat = categoryFor(lesson.category);
    auto *card = new ClickCard();
    card->setObjectName(QStringLiteral("lessonCard"));
    card->setPadding(22);
    card->onClick = open;
    card->body()->setSpacing(Theme::px(10));

    const int progress = State::instance().lessonPercent(lesson.slug);
    auto *top = row(12);
    top->addWidget(new IconBadge(progress >= 100 ? Icon::Check : Icon::Book, cat.tint,
                                 cat.text, 40));
    auto *heading = new QVBoxLayout();
    heading->setContentsMargins(0, 0, 0, 0);
    heading->setSpacing(Theme::px(3));
    heading->addWidget(labelled(lesson.eyebrow, Type::Tiny, QFont::Bold, cat.text));
    QLabel *title = text(lesson.title, Type::Subhead, QFont::Bold, Tok::Ink());
    title->setWordWrap(true);
    heading->addWidget(title);
    top->addLayout(heading, 1);
    if (progress > 0) {
        QLabel *pct = text(QString::number(progress) + "%", Type::Tiny, QFont::Bold,
                           progress >= 100 ? Tok::Mint() : Tok::InkMuted());
        top->addWidget(pct, 0, Qt::AlignTop);
    }
    card->body()->addLayout(top);
    card->body()->addWidget(body(lesson.summary));

    auto *footer = row(10);
    footer->addWidget(meta(QString::number(lesson.minutes) + " menit baca"));
    footer->addStretch(1);
    auto *link = new LinkButton(progress >= 100 ? QStringLiteral("Baca ulang")
                                                       : (progress > 0 ? QStringLiteral("Lanjutkan")
                                                                              : QStringLiteral("Baca materi")));
    link->setColor(cat.text);
    footer->addWidget(link, 0, Qt::AlignVCenter);
    QObject::connect(link, &QAbstractButton::clicked, link, [open] { if (open) open(); });
    card->body()->addLayout(footer);
    return card;
}

ClickCard *simulationCard(const Simulation &simulation, std::function<void()> open)
{
    auto *card = new ClickCard();
    card->setPadding(22);
    card->onClick = open;
    card->body()->setSpacing(Theme::px(10));

    auto *top = row(12);
    top->addWidget(new IconBadge(Icon::Compass, Tok::LilacSoft(), Tok::Lilac(), 40));
    auto *heading = new QVBoxLayout();
    heading->setContentsMargins(0, 0, 0, 0);
    heading->setSpacing(Theme::px(3));
    heading->addWidget(labelled(simulation.category, Type::Tiny, QFont::Bold, Tok::Lilac()));
    QLabel *title = text(simulation.title, Type::Subhead, QFont::Bold, Tok::Ink());
    title->setWordWrap(true);
    heading->addWidget(title);
    top->addLayout(heading, 1);
    card->body()->addLayout(top);

    card->body()->addWidget(body(simulation.situation));

    auto *footer = row(10);
    footer->addWidget(meta(QString::number(simulation.minutes) + " menit · 3 pilihan"));
    footer->addStretch(1);
    auto *link = new LinkButton(QStringLiteral("Coba simulasi"));
    link->setColor(Tok::Lilac());
    QObject::connect(link, &QAbstractButton::clicked, link, [open] { if (open) open(); });
    footer->addWidget(link, 0, Qt::AlignVCenter);
    card->body()->addLayout(footer);
    return card;
}

// ---------------------------------------------------------------- Beranda

QWidget *beranda(const Router &router)
{
    auto *page = new QWidget();
    page->setAutoFillBackground(false);
    QVBoxLayout *col = column(page, 1120, 26, 44);

    // Hero
    auto *hero = plainCard(34);
    hero->setTint(QColor(0xF7, 0xFB, 0xF8));
    hero->setBorder(QColor(0xE4, 0xEF, 0xE8));
    hero->body()->setSpacing(Theme::px(18));

    auto *heroRow = row(34);
    auto *copy = new QVBoxLayout();
    copy->setContentsMargins(0, 0, 0, 0);
    copy->setSpacing(Theme::px(14));
    copy->addWidget(new SparkleChip(QStringLiteral("Langkah kecil, wawasan baru.")));
    QLabel *headline = text(
        QStringLiteral("Etika Dimulai dari Hal Kecil\ndi Kehidupan Sehari-hari"),
        Type::Display, QFont::ExtraBold, Tok::Ink());
    headline->setWordWrap(true);
    copy->addWidget(headline);
    QLabel *lead = text(
        QStringLiteral("Belajar sopan santun, kejujuran, dan kepedulian lewat materi singkat, "
                       "kuis ringan, dan simulasi situasi nyata di kampus."),
        Type::Subhead, QFont::Normal, Tok::InkSoft());
    lead->setWordWrap(true);
    lead->setMinimumWidth(Theme::px(320));
    copy->addWidget(lead);

    auto *cta = row(12);
    auto *daftar = new PrimaryButton(QStringLiteral("Daftar"));
    auto *masuk = new GhostButton(QStringLiteral("Masuk"));
    QObject::connect(daftar, &QAbstractButton::clicked, daftar, [router] { router.go(Page::Daftar); });
    QObject::connect(masuk, &QAbstractButton::clicked, masuk, [router] { router.go(Page::Masuk); });
    cta->addWidget(daftar);
    cta->addWidget(masuk);
    cta->addStretch(1);
    copy->addLayout(cta);
    copy->addStretch(1);
    heroRow->addLayout(copy, 5);

    auto *scene = new Illustration(Illustration::Study);
    scene->setHeight(232);
    heroRow->addWidget(scene, 4, Qt::AlignVCenter);
    hero->body()->addLayout(heroRow);
    col->addWidget(hero);

    // Numbers
    auto *stats = new QWidget();
    auto *statsRow = row(16);
    statsRow->setContentsMargins(0, 0, 0, 0);
    statsRow->addWidget(new StatTile(QStringLiteral("Materi"), QString::number(Data::lessons().size()),
                                     QStringLiteral("Bacaan 4–6 menit"), Tok::MintSoft(), Tok::Mint()));
    statsRow->addWidget(new StatTile(QStringLiteral("Simulasi"), QString::number(Data::simulations().size()),
                                     QStringLiteral("Situasi nyata"), Tok::LilacSoft(), Tok::Lilac()));
    statsRow->addWidget(new StatTile(QStringLiteral("Tantangan"), QString::number(Data::challenges().size()),
                                     QStringLiteral("Kebiasaan harian"), Tok::AccentSoft(), Tok::Peach()));
    stats->setLayout(statsRow);
    col->addWidget(stats);

    // How it works
    col->addSpacing(Theme::px(12));
    col->addWidget(sectionTitle(QStringLiteral("Cara belajar"), QStringLiteral("Tiga langkah, satu kebiasaan"),
                                QStringLiteral("Setiap bagian dirancang singkat supaya bisa diselesaikan "
                                               "di sela jadwal kuliah.")));

    auto *steps = new QWidget();
    auto *stepsRow = row(16);
    stepsRow->setContentsMargins(0, 0, 0, 0);
    struct Step { Icon icon; const char *no; const char *title; const char *copy; QColor tint; QColor ink; };
    const Step items[] = {
        {Icon::Book, "01", "Baca materi", "Penjelasan singkat dengan contoh yang dekat dengan keseharian.",
         Tok::MintSoft(), Tok::Mint()},
        {Icon::Quiz, "02", "Uji pemahaman", "Kuis tiga menit dengan pembahasan tiap jawaban.",
         Tok::SkySoft(), Tok::Sky()},
        {Icon::Compass, "03", "Coba simulasi", "Pilih sikapmu dalam situasi nyata, lalu lihat konsekuensinya.",
         Tok::LilacSoft(), Tok::Lilac()},
    };
    for (const Step &step : items) {
        auto *card = plainCard(22);
        card->body()->setSpacing(Theme::px(10));
        auto *head = row(12);
        head->addWidget(new IconBadge(step.icon, step.tint, step.ink, 40));
        head->addStretch(1);
        head->addWidget(labelled(step.no, Type::Tiny, QFont::Bold, Tok::InkFaint()), 0, Qt::AlignTop);
        card->body()->addLayout(head);
        card->body()->addWidget(text(step.title, Type::Headline, QFont::Bold, Tok::Ink()));
        card->body()->addWidget(body(step.copy));
        stepsRow->addWidget(card, 1);
    }
    steps->setLayout(stepsRow);
    col->addWidget(steps);

    // Categories
    col->addSpacing(Theme::px(12));
    col->addWidget(sectionTitle(QStringLiteral("Topik"), QStringLiteral("Enam ruang lingkup etika")));
    auto *chipsCard = plainCard(22);
    auto *chipGrid = new QGridLayout();
    chipGrid->setContentsMargins(0, 0, 0, 0);
    chipGrid->setHorizontalSpacing(Theme::px(10));
    chipGrid->setVerticalSpacing(Theme::px(10));
    int i = 0;
    for (const Category &cat : Data::categories()) {
        auto *line = new QWidget();
        auto *lineRow = row(12);
        lineRow->setContentsMargins(0, 0, 0, 0);
        lineRow->addWidget(categoryChip(cat), 0, Qt::AlignVCenter);
        lineRow->addWidget(muted(cat.note), 1);
        line->setLayout(lineRow);
        chipGrid->addWidget(line, i / 2, i % 2);
        ++i;
    }
    chipGrid->setColumnStretch(0, 1);
    chipGrid->setColumnStretch(1, 1);
    chipsCard->body()->addLayout(chipGrid);
    col->addWidget(chipsCard);

    // Quote
    auto *quote = plainCard(32);
    quote->setTint(Tok::Ink());
    quote->body()->setSpacing(Theme::px(12));
    QLabel *q = text(QStringLiteral("“Jujur, meski tak ada yang melihat.”"), Type::Title,
                     QFont::ExtraBold, Qt::white);
    q->setWordWrap(true);
    quote->body()->addWidget(q);
    QLabel *qsub = text(
        QStringLiteral("Kalimat yang terdengar sederhana, tetapi paling sulit dijalankan saat "
                       "tidak ada yang mengawasi. Di sinilah etika diuji."),
        Type::Body, QFont::Normal, QColor(0xC6, 0xD6, 0xE6));
    qsub->setWordWrap(true);
    quote->body()->addWidget(qsub);
    col->addWidget(quote);

    // Closing CTA
    auto *closing = plainCard(28);
    closing->setTint(Tok::MintSoft());
    closing->setBorder(Tok::MintLine());
    auto *closingRow = row(24);
    auto *closingCopy = new QVBoxLayout();
    closingCopy->setContentsMargins(0, 0, 0, 0);
    closingCopy->setSpacing(Theme::px(8));
    closingCopy->addWidget(text(QStringLiteral("Hal baik hari ini, kebiasaan baik esok."),
                                Type::Headline, QFont::Bold, Tok::Ink()));
    closingCopy->addWidget(body(QStringLiteral("Mulai dari satu materi. Tidak perlu menunggu waktu "
                                               "yang tepat.")));
    closingRow->addLayout(closingCopy, 1);
    auto *start = new PrimaryButton(QStringLiteral("Mulai belajar"));
    QObject::connect(start, &QAbstractButton::clicked, start, [router] { router.go(Page::Materi); });
    closingRow->addWidget(start, 0, Qt::AlignVCenter);
    closing->body()->addLayout(closingRow);
    col->addWidget(closing);

    col->addStretch(1);
    return page;
}

// ---------------------------------------------------------------- Form pages

namespace {

QLineEdit *field(const QString &label, const QString &placeholder, bool password = false)
{
    auto *edit = new QLineEdit();
    edit->setPlaceholderText(placeholder);
    edit->setFont(Theme::font(Type::Body));
    edit->setMinimumHeight(Theme::px(44));
    edit->setEchoMode(password ? QLineEdit::Password : QLineEdit::Normal);
    edit->setStyleSheet(QStringLiteral(
        "QLineEdit { background: #FFFFFF; border: 1px solid #E3EAF2; border-radius: %1px;"
        " padding: 10px 14px; color: #122D4D; selection-background-color: #0EA57F; }"
        "QLineEdit:focus { border: 1px solid #0EA57F; }"
        "QLineEdit::placeholder { color: #96A4B4; }")
        .arg(Theme::px(10)));

    edit->setAttribute(Qt::WA_StyledBackground, true);
    Q_UNUSED(label)
    return edit;
}

QWidget *formRow(const QString &label, QLineEdit *edit)
{
    auto *wrap = new QWidget();
    auto *box = new QVBoxLayout(wrap);
    box->setContentsMargins(0, 0, 0, 0);
    box->setSpacing(Theme::px(6));
    box->addWidget(labelled(label, Type::Tiny, QFont::Bold, Tok::InkMuted()));
    box->addWidget(edit);
    return wrap;
}

QLabel *formError(QVBoxLayout *box)
{
    auto *label = new QLabel();
    label->setFont(Theme::font(Type::Small, QFont::DemiBold));
    QPalette pal = label->palette();
    pal.setColor(QPalette::WindowText, QColor(0xC2, 0x4A, 0x4A));
    label->setPalette(pal);
    label->setWordWrap(true);
    label->setVisible(false);
    box->addWidget(label);
    return label;
}

QWidget *formShell(const QString &eyebrow, const QString &title, const QString &subtitle,
                   const QString &note)
{
    auto *page = new QWidget();
    auto *outer = new QHBoxLayout(page);
    outer->setContentsMargins(Theme::px(44), Theme::px(50), Theme::px(44), Theme::px(60));
    outer->addStretch(1);

    auto *card = plainCard(34);
    card->setMaximumWidth(Theme::px(520));
    card->setMinimumWidth(Theme::px(420));
    card->body()->setSpacing(Theme::px(14));
    card->body()->addWidget(new Eyebrow(eyebrow, Tok::Mint()));
    card->body()->addWidget(h2(title));
    QLabel *sub = body(subtitle);
    card->body()->addWidget(sub);
    card->body()->addSpacing(Theme::px(4));
    Q_UNUSED(note)

    outer->addWidget(card, 0, Qt::AlignTop);
    outer->addStretch(1);
    return page;
}

QVBoxLayout *shellBody(QWidget *page)
{
    auto *outer = qobject_cast<QHBoxLayout *>(page->layout());
    auto *card = qobject_cast<Card *>(outer->itemAt(1)->widget());
    return card->body();
}

}  // namespace

QWidget *masuk(const Router &router)
{
    QWidget *page = formShell(QStringLiteral("Selamat datang kembali"),
                              QStringLiteral("Masuk ke EtikaKu"),
                              QStringLiteral("Lanjutkan perjalanan baikmu dari tempat terakhir."),
                              QString());
    QVBoxLayout *box = shellBody(page);

    auto *email = field(QStringLiteral("Email"), QStringLiteral("nama@kampus.ac.id"));
    auto *password = field(QStringLiteral("Kata sandi"), QStringLiteral("Minimal 8 karakter"), true);
    box->addWidget(formRow(QStringLiteral("Email"), email));
    box->addWidget(formRow(QStringLiteral("Kata sandi"), password));

    auto *remember = row(8);
    auto *check = new QLabel(QStringLiteral("Dengan masuk, kamu menyetujui Panduan dan Kebijakan Privasi."));
    check->setFont(Theme::font(Type::Tiny, QFont::Normal));
    QPalette pal = check->palette();
    pal.setColor(QPalette::WindowText, Tok::InkMuted());
    check->setPalette(pal);
    check->setWordWrap(true);
    remember->addWidget(check, 1);
    box->addLayout(remember);

    auto *error = formError(box);

    auto *submit = new PrimaryButton(QStringLiteral("Masuk"));
    submit->setMinimumHeight(Theme::px(44));
    QObject::connect(submit, &QAbstractButton::clicked, submit,
                     [router, email, password, error] {
                         QString message;
                         if (State::instance().signIn(email->text(), password->text(), false,
                                                      QString(), QString(), &message)) {
                             error->setVisible(false);
                             router.signIn();
                             router.go(Page::Dasbor);
                         } else {
                             error->setText(message);
                             error->setVisible(true);
                         }
                     });
    box->addWidget(submit);

    auto *alt = row(6);
    alt->addStretch(1);
    alt->addWidget(meta(QStringLiteral("Belum punya akun?")), 0, Qt::AlignVCenter);
    auto *link = new LinkButton(QStringLiteral("Daftar sekarang"), false);
    link->setColor(Tok::Mint());
    QObject::connect(link, &QAbstractButton::clicked, link, [router] { router.go(Page::Daftar); });
    alt->addWidget(link, 0, Qt::AlignVCenter);
    alt->addStretch(1);
    box->addLayout(alt);

    auto *demo = plainCard(16);
    demo->setTint(Tok::SurfaceAlt());
    auto *demoRow = row(12);
    demoRow->addWidget(new IconBadge(Icon::Info, Tok::SkySoft(), Tok::Sky(), 32));
    demoRow->addWidget(muted(QStringLiteral("Mode demo: gunakan email valid dan kata sandi minimal "
                                            "8 karakter. Progres tersimpan di perangkat ini.")), 1);
    demo->body()->addLayout(demoRow);
    box->addWidget(demo);

    return page;
}

QWidget *daftar(const Router &router)
{
    QWidget *page = formShell(QStringLiteral("Akun baru"),
                              QStringLiteral("Buat akun EtikaKu"),
                              QStringLiteral("Butuh kurang dari satu menit. Setelah itu kamu bisa "
                                             "langsung mulai dari materi pertama."),
                              QString());
    QVBoxLayout *box = shellBody(page);

    auto *name = field(QStringLiteral("Nama"), QStringLiteral("Nama lengkap"));
    auto *email = field(QStringLiteral("Email"), QStringLiteral("nama@kampus.ac.id"));
    auto *password = field(QStringLiteral("Kata sandi"), QStringLiteral("Minimal 8 karakter"), true);
    auto *confirm = field(QStringLiteral("Ulangi kata sandi"), QStringLiteral("Ketik ulang kata sandi"), true);

    box->addWidget(formRow(QStringLiteral("Nama"), name));
    box->addWidget(formRow(QStringLiteral("Email"), email));
    box->addWidget(formRow(QStringLiteral("Kata sandi"), password));
    box->addWidget(formRow(QStringLiteral("Ulangi kata sandi"), confirm));

    auto *error = formError(box);

    auto *submit = new PrimaryButton(QStringLiteral("Daftar"));
    submit->setMinimumHeight(Theme::px(44));
    QObject::connect(submit, &QAbstractButton::clicked, submit,
                     [router, name, email, password, confirm, error] {
                         QString message;
                         if (State::instance().signIn(email->text(), password->text(), true,
                                                      name->text(), confirm->text(), &message)) {
                             error->setVisible(false);
                             router.signIn();
                             router.go(Page::Dasbor);
                         } else {
                             error->setText(message);
                             error->setVisible(true);
                         }
                     });
    box->addWidget(submit);

    auto *alt = row(6);
    alt->addStretch(1);
    alt->addWidget(meta(QStringLiteral("Sudah punya akun?")), 0, Qt::AlignVCenter);
    auto *link = new LinkButton(QStringLiteral("Masuk"), false);
    link->setColor(Tok::Mint());
    QObject::connect(link, &QAbstractButton::clicked, link, [router] { router.go(Page::Masuk); });
    alt->addWidget(link, 0, Qt::AlignVCenter);
    alt->addStretch(1);
    box->addLayout(alt);

    return page;
}

// ---------------------------------------------------------------- Dasbor

QWidget *dasbor(const Router &router)
{
    auto *page = new QWidget();
    QVBoxLayout *col = column(page, 1120, 26, 44);

    // Greeting banner
    auto *hero = plainCard(28);
    hero->setTint(QColor(0xF2, 0xFA, 0xF6));
    hero->setBorder(QColor(0xDC, 0xEF, 0xE5));
    auto *heroRow = row(28);
    auto *greet = new QVBoxLayout();
    greet->setContentsMargins(0, 0, 0, 0);
    greet->setSpacing(Theme::px(10));
    greet->addWidget(new Eyebrow(QStringLiteral("Dasbor"), Tok::Mint()));
    greet->addWidget(text(QStringLiteral("Halo, %1! Siap bertemu baik?")
                          .arg(State::instance().name().isEmpty()
                                   ? QStringLiteral("teman") : State::instance().name()),
                          Type::Title, QFont::ExtraBold, Tok::Ink()));
    greet->addWidget(body(QStringLiteral("Kamu punya satu materi yang belum selesai dan tiga "
                                         "tantangan hari ini. Mulai dari yang paling ringan.")));
    auto *greetActions = row(12);
    auto *continueBtn = new PrimaryButton(QStringLiteral("Lanjutkan belajar"));
    QObject::connect(continueBtn, &QAbstractButton::clicked, continueBtn, [router] {
        QString slug = QStringLiteral("tepat-waktu");
        for (const Lesson &lesson : Data::lessons())
            if (State::instance().lessonPercent(lesson.slug) < 100) {
                slug = lesson.slug;
                break;
            }
        router.openLesson(slug);
    });
    auto *todayBtn = new GhostButton(QStringLiteral("Lihat tantangan"));
    QObject::connect(todayBtn, &QAbstractButton::clicked, todayBtn,
                     [router] { router.go(Page::Tantangan); });
    greetActions->addWidget(continueBtn);
    greetActions->addWidget(todayBtn);
    greetActions->addStretch(1);
    greet->addLayout(greetActions);
    heroRow->addLayout(greet, 6);

    auto *ringCard = new QWidget();
    auto *ringBox = new QVBoxLayout(ringCard);
    ringBox->setContentsMargins(0, 0, 0, 0);
    ringBox->setSpacing(Theme::px(6));
    auto *ring = new Ring();
    const int totalLessons = Data::lessons().size();
    const int doneLessons = State::instance().lessonsCompleted();
    ring->setValue(totalLessons ? doneLessons * 100 / totalLessons : 0);
    ringBox->addWidget(ring, 0, Qt::AlignHCenter);
    ringBox->addWidget(labelled(QStringLiteral("Minggu ini"), Type::Tiny, QFont::Bold, Tok::InkMuted()),
                       0, Qt::AlignHCenter);
    ringBox->addWidget(text(QStringLiteral("%1 dari %2 materi").arg(doneLessons).arg(totalLessons),
                           Type::Small, QFont::DemiBold, Tok::Ink()),
                       0, Qt::AlignHCenter);
    heroRow->addWidget(ringCard, 0, Qt::AlignVCenter);
    hero->body()->addLayout(heroRow);
    col->addWidget(hero);

    // Stats
    auto *statsRow = row(16);
    statsRow->addWidget(new StatTile(QStringLiteral("Poin"),
                                    QString::number(State::instance().points()),
                                    QStringLiteral("+ poin dari kegiatanmu"),
                                    Tok::WarnSoft(), Tok::Peach()));
    statsRow->addWidget(new StatTile(QStringLiteral("Level"), QString::number(State::instance().level()),
                                    State::instance().levelName(), Tok::MintSoft(), Tok::Mint()));
    statsRow->addWidget(new StatTile(QStringLiteral("Streak"),
                                    QStringLiteral("%1 hari").arg(State::instance().streak()),
                                    QStringLiteral("Terbaik: 9 hari"), Tok::LilacSoft(), Tok::Lilac()));
    statsRow->addWidget(new StatTile(QStringLiteral("Selesai"),
                                    QString::number(State::instance().lessonsCompleted()
                                                    + State::instance().quizzesCompleted()),
                                    QStringLiteral("Materi & kuis"), Tok::SkySoft(), Tok::Sky()));
    auto *statsHost = new QWidget();
    statsHost->setLayout(statsRow);
    col->addWidget(statsHost);

    // Continue + daily challenge
    auto *split = row(20);

    auto *left = plainCard(24);
    left->body()->setSpacing(Theme::px(12));
    auto *leftHead = row(10);
    leftHead->addWidget(labelled(QStringLiteral("Lanjutkan"), Type::Tiny, QFont::Bold, Tok::Mint()));
    leftHead->addStretch(1);
    leftHead->addWidget(meta(QStringLiteral("%1% selesai")
                                 .arg(State::instance().lessonPercent(QStringLiteral("tepat-waktu")))));
    left->body()->addLayout(leftHead);

    const Lesson &current = Data::lesson(QStringLiteral("tepat-waktu"));
    auto *lessonTitle = text(current.title, Type::Headline, QFont::Bold, Tok::Ink());
    lessonTitle->setWordWrap(true);
    left->body()->addWidget(lessonTitle);
    left->body()->addWidget(body(current.summary));
    auto *bar = new ProgressBar();
    bar->setValue(State::instance().lessonPercent(current.slug));
    left->body()->addWidget(bar);
    auto *leftActions = row(12);
    auto *resume = new PrimaryButton(QStringLiteral("Lanjutkan membaca"));
    QObject::connect(resume, &QAbstractButton::clicked, resume, [router] {
        QString slug = QStringLiteral("tepat-waktu");
        for (const Lesson &lesson : Data::lessons())
            if (State::instance().lessonPercent(lesson.slug) < 100) {
                slug = lesson.slug;
                break;
            }
        router.openLesson(slug);
    });
    leftActions->addWidget(resume);
    auto *quizLink = new LinkButton(QStringLiteral("Kerjakan kuisnya"));
    quizLink->setColor(Tok::InkSoft());
    QObject::connect(quizLink, &QAbstractButton::clicked, quizLink, [router] { router.go(Page::Kuis); });
    leftActions->addWidget(quizLink, 0, Qt::AlignVCenter);
    leftActions->addStretch(1);
    left->body()->addLayout(leftActions);
    split->addWidget(left, 3);

    auto *right = plainCard(24);
    right->setTint(QColor(0xFF, 0xF9, 0xF1));
    right->setBorder(Tok::WarnLine());
    right->body()->setSpacing(Theme::px(12));
    auto *rightHead = row(10);
    rightHead->addWidget(new IconBadge(Icon::Flame, Tok::AccentSoft(), Tok::Peach(), 34));
    rightHead->addWidget(labelled(QStringLiteral("Tantangan hari ini"), Type::Tiny, QFont::Bold,
                                  Tok::Peach()), 1);
    right->body()->addLayout(rightHead);

    int done = 0;
    for (int i = 0; i < 3 && i < Data::challenges().size(); ++i)
        if (State::instance().challengeDone(i))
            ++done;
    right->body()->addWidget(text(QStringLiteral("%1 dari 3 selesai").arg(done), Type::Headline,
                                  QFont::Bold, Tok::Ink()));
    const ProgressBar *dummy = nullptr;
    Q_UNUSED(dummy)
    auto *shortBar = new ProgressBar();
    shortBar->setValue(done * 100 / 3);
    shortBar->setColors(Tok::Accent(), QColor(0xF6, 0xE6, 0xD2));
    right->body()->addWidget(shortBar);
    right->body()->addWidget(body(QStringLiteral("Satu tantangan lagi untuk menjaga streak-mu.")));
    auto *openChallenges = new GhostButton(QStringLiteral("Buka tantangan"));
    QObject::connect(openChallenges, &QAbstractButton::clicked, openChallenges,
                     [router] { router.go(Page::Tantangan); });
    right->body()->addWidget(openChallenges, 0, Qt::AlignLeft);
    right->body()->addStretch(1);
    split->addWidget(right, 2);

    auto *splitHost = new QWidget();
    splitHost->setLayout(split);
    col->addWidget(splitHost);

    // Recommended lessons
    col->addSpacing(Theme::px(8));
    auto *recHead = row(12);
    recHead->addWidget(sectionTitle(QStringLiteral("Untukmu"), QStringLiteral("Materi berikutnya")), 1);
    auto *allLink = new LinkButton(QStringLiteral("Lihat semua"));
    allLink->setColor(Tok::InkSoft());
    QObject::connect(allLink, &QAbstractButton::clicked, allLink, [router] { router.go(Page::Materi); });
    recHead->addWidget(allLink, 0, Qt::AlignBottom);
    auto *recHeadHost = new QWidget();
    recHeadHost->setLayout(recHead);
    col->addWidget(recHeadHost);

    auto *grid = new QGridLayout();
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(Theme::px(18));
    grid->setVerticalSpacing(Theme::px(18));
    int index = 0;
    for (const Lesson &lesson : Data::lessons()) {
        if (index >= 4)
            break;
        grid->addWidget(lessonCard(lesson, [router, slug = lesson.slug] { router.openLesson(slug); }),
                        index / 2, index % 2);
        ++index;
    }
    grid->setColumnStretch(0, 1);
    grid->setColumnStretch(1, 1);
    auto *gridHost = new QWidget();
    gridHost->setLayout(grid);
    col->addWidget(gridHost);

    col->addStretch(1);
    return page;
}

}  // namespace Pages