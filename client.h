#ifndef CLIENT_H
#define CLIENT_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>

class Client {
public:
    Client();
    Client(QString nom, QString prenom, QString adresse, QString telephone, QString email);

    bool ajouter();
    bool modifier(int id);
    bool supprimer(int id);
    QSqlQueryModel* afficher();

    QSqlQueryModel* rechercher(const QString& nom, const QString& prenom, const QString& email);
    QSqlQueryModel* trier(const QString& critereTri, bool ordreAsc);
    int compter();
    QSqlQueryModel* afficherParOrdreAlphabetique();
    QSqlQueryModel* statistiquesParInitiale();

    QString dernierErreur() const { return m_dernierErreur; }
    static bool valider(const QString& nom, const QString& prenom, const QString& telephone,
                        const QString& email, QString* err = nullptr);

private:
    QString nom, prenom, adresse, telephone, email;
    mutable QString m_dernierErreur;
};

#endif // CLIENT_H
