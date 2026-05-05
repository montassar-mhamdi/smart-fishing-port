#include "employees.h"
#include <QApplication>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QSqlQuery>
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QFile styleFile(":/styles/maritime-dark.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream stream(&styleFile);
        app.setStyleSheet(stream.readAll());
        styleFile.close();
        qDebug() << "✅ Stylesheet loaded successfully!";
    } else {
        qWarning() << "❌ Failed to load stylesheet:" << styleFile.errorString();
    }

    employees window;
    window.show();

    // ── Reset all fishermen AFTER DB connection is open ──────────────────
    QSqlQuery resetQuery;
    if (!resetQuery.exec("UPDATE pecheurs SET statut = 'Inactif', "
                         "departure_time = NULL, warned_5h30 = 0")) {
        qWarning() << "Startup reset failed:" << resetQuery.lastError().text();
    } else {
        qDebug() << "All fishermen reset to Inactif on startup.";
    }

    return app.exec();
}
