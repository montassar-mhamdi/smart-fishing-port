#include "connexion.h"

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
    db.setDatabaseName("final_db");
    db.setUserName("MONTASSAR_MHAMDI");
    db.setPassword("esprit18");
    return db.open();
}
