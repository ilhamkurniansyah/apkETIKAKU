#include <QApplication>
#include <QIcon>
#include <QTextStream>

#include "mainwindow.h"
#include "theme.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("EtikaKu"));
    QApplication::setOrganizationName(QStringLiteral("EtikaKu"));
    QApplication::setApplicationVersion(QStringLiteral("1.0.0"));

    Theme::install();

    MainWindow window;
    window.show();

    // Review helper: `etikaku --selftest` clicks through the interactive flows
    // and prints what it observed; exit code 1 means an expectation failed.
    const QStringList args = app.arguments();
    if (args.contains(QStringLiteral("--selftest"))) {
        QString report;
        const bool ok = window.selfTest(&report);
        QTextStream out(stdout);
        out << report << "\n\n" << (ok ? "ALL CHECKS PASSED" : "SOME CHECKS FAILED") << "\n";
        out.flush();
        return ok ? 0 : 1;
    }

    // Review helper: `etikaku --capture <folder>` renders one PNG per screen.
    const int flag = args.indexOf(QStringLiteral("--capture"));
    if (flag > 0 && flag + 1 < args.size()) {
        window.captureAll(args.at(flag + 1));
        return 0;
    }

    return app.exec();
}