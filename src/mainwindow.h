#pragma once

#include <QMainWindow>
#include <QScrollArea>
#include <QStackedWidget>

#include "pages.h"

class NavBar : public QWidget
{
    Q_OBJECT
public:
    explicit NavBar(QWidget *parent = nullptr);
    void setCurrent(Page page);
    void setSignedIn(bool signedIn);

signals:
    void navigate(Page page);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void rebuild();
    Page m_current = Page::Beranda;
    bool m_signedIn = false;
};

class Footer : public QWidget
{
    Q_OBJECT
public:
    explicit Footer(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
};

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

    // Renders every screen to PNG. Used to review layout without a person
    // clicking through the app; not part of the shipped UI.
    void captureAll(const QString &directory);

    // Drives the quiz and simulation flows by clicking the real widgets and
    // reports what it observed. Returns false when an expectation fails.
    bool selfTest(QString *report);

protected:
    void resizeEvent(QResizeEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    void go(Page page);
    QScrollArea *buildScroll(Page page);
    void applyScale();

    // Widget lookup helpers used by selfTest().
    QWidget *currentPage() const;
    QAbstractButton *findButton(const QString &text) const;
    int countLabels(const QString &text) const;

    QStackedWidget *m_stack = nullptr;
    NavBar *m_nav = nullptr;
    Footer *m_footer = nullptr;
    Page m_page = Page::Beranda;
    QString m_lesson = QStringLiteral("tepat-waktu");
    QString m_simulation = QStringLiteral("ujian-tanpa-pengawasan");
    int m_lastChoice = 0;
    bool m_signedIn = false;
    int m_lastQuizCorrect = 0;
    int m_lastQuizTotal = 0;
};