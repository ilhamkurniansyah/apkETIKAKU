#include <QCoreApplication>
#include "mainwindow.h"

#include <QCloseEvent>
#include <QDateTime>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPainter>
#include <QPushButton>
#include <QResizeEvent>
#include <QScrollArea>
#include <QDir>
#include <QEventLoop>
#include <QSettings>
#include <QPixmap>
#include <QTimer>
#include <QVBoxLayout>

#include "state.h"

namespace {

const QColor kChrome = QColor(0xF3, 0xF7, 0xFB);

}  // namespace

// ---------------------------------------------------------------- NavBar

NavBar::NavBar(QWidget *parent) : QWidget(parent)
{
    setFixedHeight(Theme::px(68));
    rebuild();
}

void NavBar::setCurrent(Page page)
{
    m_current = page;
    rebuild();
}

void NavBar::setSignedIn(bool signedIn)
{
    m_signedIn = signedIn;
    rebuild();
}

void NavBar::rebuild()
{
    if (QLayout *old = layout()) {
        delete old;
    }

    // Remove stale children so a rebuild does not stack rows.
    for (QWidget *child : findChildren<QWidget *>(QString(), Qt::FindDirectChildrenOnly))
        delete child;

    auto *row = new QHBoxLayout(this);
    row->setContentsMargins(Theme::px(40), Theme::px(12), Theme::px(40), Theme::px(12));
    row->setSpacing(Theme::px(10));

    auto *brand = new QWidget();
    auto *brandRow = new QHBoxLayout(brand);
    brandRow->setContentsMargins(0, 0, 0, 0);
    brandRow->setSpacing(Theme::px(10));
    brandRow->addWidget(new LogoMark(34), 0, Qt::AlignVCenter);
    auto *wordmark = new QVBoxLayout();
    wordmark->setContentsMargins(0, 0, 0, 0);
    wordmark->setSpacing(0);
    wordmark->addWidget(text(QStringLiteral("EtikaKu"), Type::Headline, QFont::ExtraBold, Tok::Ink()));
    QLabel *tagline = text(QStringLiteral("Kebaikan kecil, dampak besar."), Type::Tiny,
                           QFont::Normal, Tok::InkMuted());
    tagline->setWordWrap(false);
    wordmark->addWidget(tagline);
    brandRow->addLayout(wordmark);
    row->addWidget(brand, 0, Qt::AlignVCenter);
    row->addSpacing(Theme::px(18));

    struct Entry { Page page; Icon icon; const char *label; };
    const Entry entries[] = {
        {Page::Beranda, Icon::Home, "Beranda"},
        {Page::Materi, Icon::Book, "Materi"},
        {Page::Kuis, Icon::Quiz, "Kuis"},
        {Page::Simulasi, Icon::Compass, "Simulasi"},
        {Page::Tantangan, Icon::Target, "Tantangan"},
        {Page::Leaderboard, Icon::Trophy, "Leaderboard"},
    };

    auto *links = new QWidget();
    auto *linksRow = new QHBoxLayout(links);
    linksRow->setContentsMargins(0, 0, 0, 0);
    linksRow->setSpacing(Theme::px(2));

    for (const Entry &entry : entries) {
        Page target = entry.page;
        const bool active = m_current == target
            || (target == Page::Materi && m_current == Page::MateriDetail)
            || (target == Page::Kuis && m_current == Page::KuisHasil)
            || (target == Page::Simulasi
                && (m_current == Page::SimulasiDetail || m_current == Page::SimulasiHasil));

        auto *button = new QPushButton();
        button->setCheckable(true);
        button->setChecked(active);
        button->setCursor(Qt::PointingHandCursor);
        button->setText(QString::fromUtf8(entry.label));
        button->setFont(Theme::font(Type::Small, active ? QFont::Bold : QFont::Medium));
        button->setFixedHeight(Theme::px(34));
        const QFontMetrics fm(button->font());
        button->setFixedWidth(fm.horizontalAdvance(button->text()) + Theme::px(34));
        button->setStyleSheet(
            QStringLiteral("QPushButton { background: transparent; border: none; color: %1; }"
                           "QAbstractButton:checked { background: %2; color: %3; border-radius: %4px; }"
                           "QAbstractButton:hover { color: %3; }")
                .arg(active ? Tok::Ink().name() : Tok::InkMuted().name(),
                     Tok::Surface().name(), Tok::Ink().name(),
                     QString::number(Theme::px(9))));
button->setAttribute(Qt::WA_StyledBackground, true);
        QObject::connect(button, &QAbstractButton::clicked, button,
                         [this, target] { emit navigate(target); });
        linksRow->addWidget(button, 0, Qt::AlignVCenter);
    }
    row->addWidget(links, 0, Qt::AlignVCenter);
    row->addStretch(1);

    if (m_signedIn) {
        row->addWidget(new CoinPill(State::instance().points()), 0, Qt::AlignVCenter);
        row->addSpacing(Theme::px(6));
        auto *profile = new QPushButton();
        profile->setCursor(Qt::PointingHandCursor);
        profile->setFixedSize(Theme::px(34), Theme::px(34));
        profile->setStyleSheet(
            QStringLiteral("QPushButton { background: transparent; border: none; }"));

        profile->setAttribute(Qt::WA_StyledBackground, true);
        auto *avatar = new Avatar(State::instance().name().isEmpty() ? QStringLiteral("Abel")
                                                                  : State::instance().name(),
                              34, profile);
        avatar->move(0, 0);
        avatar->setAttribute(Qt::WA_TransparentForMouseEvents, true);
        QObject::connect(profile, &QAbstractButton::clicked, profile,
                         [this] { emit navigate(Page::Profil); });
        row->addWidget(profile, 0, Qt::AlignVCenter);
    } else {
        auto *signIn = new QPushButton();
        signIn->setText(QStringLiteral("Masuk"));
        signIn->setCursor(Qt::PointingHandCursor);
        signIn->setFont(Theme::font(Type::Small, QFont::DemiBold));
        signIn->setFixedHeight(Theme::px(34));
        signIn->setFixedWidth(Theme::px(74));
        signIn->setStyleSheet(
            QStringLiteral("QPushButton { background: transparent; border: 1px solid %1;"
                           " border-radius: %2px; color: %3; }"
                           "QAbstractButton:hover { background: %4; }")
                .arg(Tok::Line().name(), QString::number(Theme::px(9)), Tok::InkSoft().name(),
                     Tok::Surface().name()));

        signIn->setAttribute(Qt::WA_StyledBackground, true);
        QObject::connect(signIn, &QAbstractButton::clicked, signIn,
                         [this] { emit navigate(Page::Masuk); });
        row->addWidget(signIn, 0, Qt::AlignVCenter);

        auto *join = new QPushButton();
        join->setText(QStringLiteral("Daftar"));
        join->setCursor(Qt::PointingHandCursor);
        join->setFont(Theme::font(Type::Small, QFont::Bold));
        join->setFixedHeight(Theme::px(34));
        join->setFixedWidth(Theme::px(74));
        join->setStyleSheet(
            QStringLiteral("QPushButton { background: %1; border: none; border-radius: %2px;"
                           " color: white; }"
                           "QAbstractButton:hover { background: %3; }")
                .arg(Tok::Accent().name(), QString::number(Theme::px(9)),
                     Tok::AccentHi().name()));

        join->setAttribute(Qt::WA_StyledBackground, true);
        QObject::connect(join, &QAbstractButton::clicked, join,
                         [this] { emit navigate(Page::Daftar); });
        row->addWidget(join, 0, Qt::AlignVCenter);
    }
}

void NavBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), Tok::Surface());
    p.setPen(QPen(Tok::Line(), 1));
    p.drawLine(0, height() - 1, width(), height() - 1);
}

// ---------------------------------------------------------------- Footer

Footer::Footer(QWidget *parent) : QWidget(parent)
{
    setFixedHeight(Theme::px(96));
    auto *row = new QHBoxLayout(this);
    row->setContentsMargins(Theme::px(44), Theme::px(20), Theme::px(44), Theme::px(20));
    row->setSpacing(Theme::px(14));

    row->addWidget(new LogoMark(28, true), 0, Qt::AlignVCenter);
    auto *copy = new QVBoxLayout();
    copy->setContentsMargins(0, 0, 0, 0);
    copy->setSpacing(Theme::px(3));
    copy->addWidget(text(QStringLiteral("EtikaKu"), Type::Subhead, QFont::Bold, Qt::white));
    copy->addWidget(text(QStringLiteral("© 2026 EtikaKu. Kebaikan kecil, dampak besar."),
                          Type::Tiny, QFont::Normal, QColor(0xA9, 0xC0, 0xD4)));
    row->addLayout(copy);
    row->addStretch(1);

    const QStringList links = {QStringLiteral("Tentang Kami"), QStringLiteral("Panduan"),
                               QStringLiteral("Kebijakan Privasi")};
    const QStringList messages = {
        QStringLiteral("EtikaKu membantu mahasiswa berlatih etika lewat materi singkat, kuis, dan "
                       "simulasi situasi nyata. Versi 1.0.0."),
        QStringLiteral("Cara pakai: baca materi, kerjakan kuis, lalu coba simulasi. Progres dan "
                       "poin tersimpan otomatis di perangkat ini."),
        QStringLiteral("Data akun dan progres disimpan secara lokal di perangkat ini. Tidak ada "
                       "pengiriman data ke server dan tidak ada pelacakan."),
    };
    for (int i = 0; i < links.size(); ++i) {
        auto *item = new QPushButton(links.at(i), this);
        item->setCursor(Qt::PointingHandCursor);
        item->setFlat(true);
        item->setFont(Theme::font(Type::Small, QFont::Medium));
        QPalette pal = item->palette();
        pal.setColor(QPalette::ButtonText, QColor(0xC6, 0xD6, 0xE6));
        item->setPalette(pal);
        QObject::connect(item, &QPushButton::clicked, item, [message = messages.at(i)] {
            QMessageBox::information(nullptr, QStringLiteral("EtikaKu"), message);
        });
        row->addWidget(item, 0, Qt::AlignVCenter);
        if (i + 1 < links.size())
            row->addSpacing(Theme::px(8));
    }
}

void Footer::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), Tok::Ink());
}

// ---------------------------------------------------------------- MainWindow

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("EtikaKu — Etika Dimulai dari Hal Kecil"));
    m_signedIn = State::instance().signedIn();
    resize(Theme::px(1180), Theme::px(820));
    setMinimumSize(Theme::px(900), Theme::px(620));

    auto *central = new QWidget(this);
    central->setAutoFillBackground(true);
    QPalette palette = central->palette();
    palette.setColor(QPalette::Window, kChrome);
    central->setPalette(palette);

    auto *shell = new QVBoxLayout(central);
    shell->setContentsMargins(0, 0, 0, 0);
    shell->setSpacing(0);

    m_nav = new NavBar(central);
    shell->addWidget(m_nav);

    m_stack = new QStackedWidget(central);
    m_stack->setAutoFillBackground(true);
    QPalette stackPalette = m_stack->palette();
    stackPalette.setColor(QPalette::Window, kChrome);
    m_stack->setPalette(stackPalette);
    shell->addWidget(m_stack, 1);

    m_footer = new Footer(central);
    shell->addWidget(m_footer);

    setCentralWidget(central);

    QObject::connect(m_nav, &NavBar::navigate, this,
                     [this](Page page) { QTimer::singleShot(0, this, [this, page] { go(page); }); });

    go(Page::Beranda);
}

void MainWindow::applyScale()
{
    const qreal ratio = qBound(0.9, width() / 1180.0, 1.28);
    Theme::setScale(ratio);
}

QScrollArea *MainWindow::buildScroll(Page page)
{
    // Every navigation is deferred by one event-loop turn. Page widgets call
    // these from inside their own mouse handlers, and go() replaces the page
    // (deleting the widget that is still on the stack).
    auto later = [this](std::function<void()> action) {
        QTimer::singleShot(0, this, action);
    };

    Router router;
    router.go = [this, later](Page target) { later([this, target] { go(target); }); };
    router.signIn = [this] {
        m_signedIn = State::instance().signedIn();
        m_nav->setSignedIn(m_signedIn);
    };
    router.signOut = [this] {
        State::instance().signOut();
        m_signedIn = false;
        m_nav->setSignedIn(false);
        QTimer::singleShot(0, this, [this] { go(Page::Beranda); });
    };
    router.signedIn = [this] { return State::instance().signedIn(); };
    router.openLesson = [this, later](const QString &slug) {
        later([this, slug] {
            m_lesson = slug;
            go(Page::MateriDetail);
        });
    };
    router.openSimulation = [this, later](const QString &slug) {
        later([this, slug] {
            m_simulation = slug;
            go(Page::SimulasiDetail);
        });
    };
    router.finishSimulation = [this, later](const QString &slug, int choice) {
        later([this, slug, choice] {
            const Simulation &sim = Data::simulation(slug);
            const bool best = choice >= 0 && choice < sim.choices.size()
                                  && sim.choices.at(choice).best;
            State::instance().recordSimulation(slug, best);
            m_simulation = slug;
            m_lastChoice = choice;
            go(Page::SimulasiHasil);
        });
    };
    router.finishQuiz = [this](int correct, int total) {
        m_lastQuizCorrect = correct;
        m_lastQuizTotal = total;
        State::instance().recordQuiz(correct, total);
    };
    router.currentLesson = [this] { return m_lesson; };
    router.currentSimulation = [this] { return m_simulation; };
    router.lastSimulationChoice = [this] { return m_lastChoice; };

    QWidget *content = nullptr;
    switch (page) {
    case Page::Beranda:
        content = Pages::beranda(router);
        break;
    case Page::Masuk:
        content = Pages::masuk(router);
        break;
    case Page::Daftar:
        content = Pages::daftar(router);
        break;
    case Page::Dasbor:
        content = Pages::dasbor(router);
        break;
    case Page::Materi:
        content = Pages::materi(router);
        break;
    case Page::MateriDetail:
        content = Pages::materiDetail(router);
        break;
    case Page::Kuis:
        content = Pages::kuis(router);
        break;
    case Page::KuisHasil:
        content = Pages::kuisHasil(router);
        break;
    case Page::Simulasi:
        content = Pages::simulasi(router);
        break;
    case Page::SimulasiDetail:
        content = Pages::simulasiDetail(router);
        break;
    case Page::SimulasiHasil:
        content = Pages::simulasiHasil(router);
        break;
    case Page::Tantangan:
        content = Pages::tantangan(router);
        break;
    case Page::Poin:
        content = Pages::poin(router);
        break;
    case Page::Leaderboard:
        content = Pages::leaderboard(router);
        break;
    case Page::Profil:
        content = Pages::profil(router);
        break;
    }

    auto *scroll = new QScrollArea();
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setStyleSheet(QStringLiteral(
        "QScrollArea { background: transparent; border: none; }"
        "QScrollBar:vertical { background: transparent; width: 11px; margin: 4px 2px; }"
        "QScrollBar::handle:vertical { background: #CBD8E6; border-radius: 5px; min-height: 44px; }"
        "QScrollBar::handle:vertical:hover { background: #B3C5D8; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }"
        "QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }"));

        scroll->setAttribute(Qt::WA_StyledBackground, true);
    scroll->setWidget(content);
    content->setAutoFillBackground(true);
    QPalette contentPalette = content->palette();
    contentPalette.setColor(QPalette::Window, kChrome);
    content->setPalette(contentPalette);

    m_page = page;
    m_nav->setCurrent(page);
    m_nav->setSignedIn(m_signedIn);
    return scroll;
}

void MainWindow::go(Page page)
{
    if (page == Page::Profil && !m_signedIn)
        page = Page::Masuk;
    applyScale();

    QScrollArea *next = buildScroll(page);
    QWidget *old = m_stack->currentWidget();
    m_stack->addWidget(next);
    m_stack->setCurrentWidget(next);
    if (old) {
        m_stack->removeWidget(old);
        old->deleteLater();
    }
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    applyScale();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    QSettings settings(QStringLiteral("EtikaKu"), QStringLiteral("EtikaKu"));
    settings.setValue(QStringLiteral("window/size"), size());
    settings.setValue(QStringLiteral("window/pos"), pos());
    QMainWindow::closeEvent(event);
}

QWidget *MainWindow::currentPage() const
{
    if (!m_stack)
        return nullptr;
    if (auto *scroll = qobject_cast<QScrollArea *>(m_stack->currentWidget()))
        return scroll->widget();
    return m_stack->currentWidget();
}

QAbstractButton *MainWindow::findButton(const QString &label) const
{
    QWidget *page = currentPage();
    if (!page)
        return nullptr;
    for (QAbstractButton *button : page->findChildren<QAbstractButton *>())
        if (button->text() == label && button->isVisible())
            return button;
    return nullptr;
}

int MainWindow::countLabels(const QString &value) const
{
    QWidget *page = currentPage();
    if (!page)
        return 0;
    int found = 0;
    for (QLabel *label : page->findChildren<QLabel *>())
        if (label->text().compare(value, Qt::CaseInsensitive) == 0)
            ++found;
    return found;
}

bool MainWindow::selfTest(QString *report)
{
    QStringList log;
    bool ok = true;

    auto check = [&](bool passed, const QString &what) {
        log << QStringLiteral("%1  %2").arg(passed ? QStringLiteral("PASS")
                                                   : QStringLiteral("FAIL"),
                                            what);
        if (!passed) {
            ok = false;
            if (QWidget *page = currentPage()) {
                log << QStringLiteral("      -> %1").arg(what);
                QStringList labels;
                for (QLabel *label : page->findChildren<QLabel *>())
                    if (!label->text().isEmpty())
                        labels << label->text().left(60);
                QStringList buttons;
                for (QAbstractButton *button : page->findChildren<QAbstractButton *>())
                    if (!button->text().isEmpty())
                        buttons << QStringLiteral("%1%2").arg(
                            button->text().left(60),
                            button->isEnabled() ? QString() : QStringLiteral("[off]"));
                log << QStringLiteral("      labels: %1")
                           .arg(QStringList(labels.mid(0, 14)).join(QStringLiteral(" | ")));
                log << QStringLiteral("      buttons: %1")
                           .arg(QStringList(buttons.mid(0, 14)).join(QStringLiteral(" | ")));
            }
        }
    };
    auto settle = [] {
        for (int i = 0; i < 10; ++i)
            QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
        // refresh()/paintFeedback() retire the previous block with
        // deleteLater(); a nested processEvents() alone does not run those.
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    };
    auto click = [&](const QString &label) {
        QAbstractButton *button = findButton(label);
        if (!button || !button->isEnabled())
            return false;
        button->click();
        settle();
        return true;
    };
    auto navClick = [this, &settle](const QString &label) {
        for (QAbstractButton *button : m_nav->findChildren<QAbstractButton *>())
            if (button->text() == label && button->isVisible()) {
                button->click();
                settle();
                return true;
            }
        return false;
    };
    auto openSimulation = [this, &settle](const QString &slug) {
        m_simulation = slug;
        go(Page::SimulasiDetail);
        settle();
    };

    m_signedIn = true;
    m_nav->setSignedIn(true);

    const int baselinePoints = State::instance().points();
    const int baselineQuizzes = State::instance().quizzesCompleted();

    QString authError;
    check(!State::instance().signIn(QStringLiteral("bukan-email"), QStringLiteral("123"),
                                    false, QString(), QString(), &authError)
              && !authError.isEmpty(),
          QStringLiteral("masuk: email/password invalid ditolak dengan pesan"));

    m_signedIn = true;
    m_nav->setSignedIn(true);

    check(m_footer->findChildren<QPushButton *>().size() >= 3,
          QStringLiteral("footer: tiga tautan bisa diklik"));

    // ---- Navigation shell ------------------------------------------------
    go(Page::Beranda);
    settle();
    check(countLabels(QStringLiteral("Belajar etika lima menit sehari")) == 0,
          QStringLiteral("beranda: bukan halaman materi"));
    check(navClick(QStringLiteral("Kuis")), QStringLiteral("nav: tombol Kuis bisa diklik"));
    check(findButton(QStringLiteral("Kirim jawaban")) != nullptr,
          QStringLiteral("nav: Kuis membuka halaman kuis"));

    // ---- Quiz, answered correctly ---------------------------------------
    const Quiz quiz = Data::quizzes().first();
    for (int i = 0; i < quiz.questions.size(); ++i) {
        const QuizQuestion &question = quiz.questions.at(i);
        const QString answerText = question.options.at(question.answer).text;
        if (!click(answerText)) {
            check(false, QStringLiteral("kuis: opsi soal %1 tidak ditemukan").arg(i + 1));
            break;
        }
        if (!click(QStringLiteral("Kirim jawaban"))) {
            check(false, QStringLiteral("kuis: tombol kirim tidak muncul di soal %1")
                             .arg(i + 1));
            break;
        }
        if (countLabels(QStringLiteral("Jawaban benar")) != 1) {
            check(false, QStringLiteral("kuis: umpan balik benar tidak muncul di soal %1")
                             .arg(i + 1));
            break;
        }
        const bool last = i + 1 == quiz.questions.size();
        if (!click(last ? QStringLiteral("Lihat hasil") : QStringLiteral("Soal berikutnya"))) {
            check(false, QStringLiteral("kuis: tombol lanjut tidak muncul di soal %1")
                             .arg(i + 1));
            break;
        }
        if (last)
            check(true, QStringLiteral("kuis: %1 soal dijawab dan dinilai")
                            .arg(quiz.questions.size()));
    }

    check(countLabels(QStringLiteral("Pemahamanmu kuat")) == 1,
          QStringLiteral("kuis: lembar hasil tampil setelah soal terakhir"));
    check(countLabels(QStringLiteral("100")) >= 1,
          QStringLiteral("kuis: skor 100 untuk semua jawaban benar"));
    check(countLabels(QStringLiteral("Tinjau jawaban")) == 1,
          QStringLiteral("kuis: ringkasan jawaban tampil"));
    check(click(QStringLiteral("Ulangi kuis")), QStringLiteral("kuis: tombol ulangi ada"));
    check(findButton(QStringLiteral("Kirim jawaban")) != nullptr,
          QStringLiteral("kuis: ulangi mengembalikan ke soal pertama"));

    // ---- Simulation, best choice then risky choice -----------------------
    go(Page::Simulasi);
    settle();
    check(findButton(QStringLiteral("Lihat konsekuensi")) == nullptr,
          QStringLiteral("simulasi: katalog bukan halaman kasus"));

    const Simulation sim = Data::simulation(QStringLiteral("ujian-tanpa-pengawasan"));
    openSimulation(sim.slug);
    QAbstractButton *verify = findButton(QStringLiteral("Lihat konsekuensi"));
    check(verify != nullptr && !verify->isEnabled(),
          QStringLiteral("simulasi: tombol konsekuensi mati sebelum memilih"));

    if (click(sim.choices.at(0).label)) {
        verify = findButton(QStringLiteral("Lihat konsekuensi"));
        check(verify != nullptr && verify->isEnabled(),
              QStringLiteral("simulasi: memilih opsi mengaktifkan tombol konsekuensi"));
        if (click(QStringLiteral("Lihat konsekuensi")))
            check(countLabels(QStringLiteral("Pilihan yang paling menjaga nilai")) == 1,
                  QStringLiteral("simulasi: umpan balik pilihan terbaik muncul"));
        if (click(QStringLiteral("Baca hasil lengkap"))) {
            const int hits = countLabels(QStringLiteral("Kamu memilih untuk jujur"));
            check(hits >= 1, QStringLiteral("simulasi: halaman hasil untuk pilihan terbaik "
                                            "(label cocok: %1)").arg(hits));
        }
        else
            check(false, QStringLiteral("simulasi: tombol hasil tidak muncul"));
    } else {
        check(false, QStringLiteral("simulasi: opsi pertama tidak ditemukan"));
    }



    // Risky path goes through the same widgets.
    openSimulation(sim.slug);
    if (click(sim.choices.at(1).label) && click(QStringLiteral("Lihat konsekuensi")))
        check(countLabels(QStringLiteral("Pilihan ini punya risiko")) == 1,
              QStringLiteral("simulasi: umpan balik pilihan berisiko muncul"));
    else
        check(false, QStringLiteral("simulasi: alur pilihan berisiko gagal"));
    if (click(QStringLiteral("Baca hasil lengkap"))) {
        const int hits = countLabels(QStringLiteral("Pilihan itu menyisakan risiko"));
        check(hits >= 1, QStringLiteral("simulasi: halaman hasil untuk pilihan berisiko "
                                        "(label cocok: %1)").arg(hits));
    }

    // ---- Remaining screens build without crashing ------------------------
    const QVector<Page> others = {Page::Masuk,        Page::Daftar, Page::Dasbor,
                                  Page::Materi,       Page::Tantangan, Page::Poin,
                                  Page::Leaderboard,  Page::Profil};
    for (Page page : others) {
        go(page);
        settle();
        check(currentPage() != nullptr,
              QStringLiteral("halaman %1 terpasang").arg(int(page)));
    }

    go(Page::Materi);
    settle();
    auto countVisibleLessons = [this] {
        QWidget *page = currentPage();
        if (!page)
            return 0;
        int count = 0;
        for (QWidget *card : page->findChildren<QWidget *>(QStringLiteral("lessonCard")))
            if (card->isVisible())
                ++count;
        return count;
    };
    const int allLessons = countVisibleLessons();
    QLineEdit *search = nullptr;
    if (QWidget *page = currentPage())
        for (QLineEdit *edit : page->findChildren<QLineEdit *>())
            if (edit->placeholderText() == QStringLiteral("Cari materi"))
                search = edit;
    if (search) {
        search->setText(QStringLiteral("tidak-ada-materi-ini"));
        settle();
        check(countVisibleLessons() == 0,
              QStringLiteral("materi: pencarian menyembunyikan semua kartu"));
        search->setText(QString());
        settle();
        check(countVisibleLessons() == allLessons && allLessons > 0,
              QStringLiteral("materi: %1 kartu tampil setelah pencarian dikosongkan")
                  .arg(allLessons));
    } else {
        check(false, QStringLiteral("materi: kolom pencarian tidak ditemukan"));
    }

    m_lesson = QStringLiteral("tepat-waktu");
    go(Page::MateriDetail);
    settle();
    check(findButton(QStringLiteral("Kerjakan kuis")) != nullptr,
          QStringLiteral("materi: detail tepat-waktu terbuka dengan CTA kuis"));

    if (report)
        *report = log.join(QLatin1Char('\n'));
    return ok;
}

void MainWindow::captureAll(const QString &directory)
{
    QDir().mkpath(directory);
    const QVector<QPair<Page, QString>> pages = {
        {Page::Beranda, QStringLiteral("01-beranda")},
        {Page::Masuk, QStringLiteral("02-masuk")},
        {Page::Daftar, QStringLiteral("03-daftar")},
        {Page::Dasbor, QStringLiteral("04-dasbor")},
        {Page::Materi, QStringLiteral("05-materi")},
        {Page::MateriDetail, QStringLiteral("06-materi-detail")},
        {Page::Kuis, QStringLiteral("07-kuis")},
        {Page::Simulasi, QStringLiteral("08-simulasi")},
        {Page::SimulasiDetail, QStringLiteral("09-simulasi-detail")},
        {Page::SimulasiHasil, QStringLiteral("10-simulasi-hasil")},
        {Page::Tantangan, QStringLiteral("11-tantangan")},
        {Page::Poin, QStringLiteral("12-poin")},
        {Page::Leaderboard, QStringLiteral("13-leaderboard")},
        {Page::Profil, QStringLiteral("14-profil")},
    };

    for (const auto &entry : pages) {
        Page page = entry.first;
        if (page == Page::Materi || page == Page::Kuis || page == Page::Simulasi
            || page == Page::Dasbor || page == Page::Tantangan || page == Page::Poin
            || page == Page::Leaderboard || page == Page::Profil)
            m_signedIn = true;
        go(page);
        for (int i = 0; i < 6; ++i)
            QCoreApplication::processEvents();
        const QPixmap shot = grab();
        shot.save(directory + QLatin1Char('/') + entry.second + QStringLiteral(".png"));
    }
}