#ifndef COMMANDE_H
#define COMMANDE_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QStringList>
#include <QDate>

class Commande
{
public:
    Commande();
    Commande(QString idCommande, QString dateCommande, QString montant, QString statut, QString nom, int idClient);
    Commande(QString dateCommande, QString montant, QString statut, QString nom, int idClient); // for add (auto ID)

    bool ajouter();
    bool modifier(QString idCommande);
    bool supprimer(QString idCommande);
    QSqlQueryModel* afficher();

    QSqlQueryModel* rechercher(const QString& idCommande, const QString& statut, int idClient);
    QSqlQueryModel* trier(const QString& critereTri, bool ordreAsc);
    double chiffreAffairesTotal();
    QSqlQueryModel* commandesParClient(int idClient);
    QSqlQueryModel* statistiquesParStatut();
    QSqlQueryModel* statistiquesClientsParCommandes();

    static QStringList listStatuts();
    static QString dateToString(const QDate& d);
    static QDate stringToDate(const QString& s);

private:
    QString id_commande;
    QString date_commande;
    QString montant;
    QString statut;
    QString nom;
    int id_client;
};

#endif // COMMANDE_H
