#include "connexion.h"
#include <QSqlQuery>
Connexion* Connexion::instance = nullptr;

Connexion::Connexion() {}

Connexion::~Connexion()
{
    if (db.isOpen())
        db.close();
}

Connexion* Connexion::getInstance()
{
    if (instance == nullptr)
        instance = new Connexion();
    return instance;
}

bool Connexion::connectDB()
{
    db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("base_ff");
    db.setUserName("YOUR_DB_USER");
    db.setPassword("YOUR_DB_PASSWORD");

    if (!db.open()) {
        qDebug() << "Erreur connexion:" << db.lastError().text();
        return false;
    }

    QSqlQuery q;
    if (!q.exec("ALTER SESSION SET CURRENT_SCHEMA = MONTAHA3")) {
        qDebug() << "Schema error:" << q.lastError().text();
    }

    qDebug() << "Connexion réussie user/schema MONTAHA3";

    return true;
}
