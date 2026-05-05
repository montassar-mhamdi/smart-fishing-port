#ifndef CONNEXION_H
#define CONNEXION_H

#include <QSqlDatabase>
#include <QSqlError>

class Connexion
{
public:
    static Connexion* getInstance();
    bool connectDB();
    ~Connexion();

private:
    Connexion();
    static Connexion* instance;
    QSqlDatabase db;
};

#endif // CONNEXION_H
