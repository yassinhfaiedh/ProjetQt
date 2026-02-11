#include "commande.h"
#include <QSqlQuery>
#include <QVariant>
#include <QSqlError>

Commande::Commande() : id_client(0) {}

Commande::Commande(QString idCommande, QString dateCommande, QString montant, QString statut, QString nom, int idClient)
    : id_commande(idCommande.trimmed()), date_commande(dateCommande.trimmed()),
      montant(montant.trimmed()), statut(statut.trimmed()), nom(nom.trimmed()), id_client(idClient)
{
}

Commande::Commande(QString dateCommande, QString montant, QString statut, QString nom, int idClient)
    : id_commande(QString()), date_commande(dateCommande.trimmed()),
      montant(montant.trimmed()), statut(statut.trimmed()), nom(nom.trimmed()), id_client(idClient)
{
}

QStringList Commande::listStatuts()
{
    return QStringList() << "En attente" << "En cours" << "Livrée" << "Annulée";
}

QString Commande::dateToString(const QDate& d)
{
    return d.toString("dd/MM/yyyy");
}

QDate Commande::stringToDate(const QString& s)
{
    QDate d = QDate::fromString(s.trimmed(), "dd/MM/yyyy");
    if (!d.isValid())
        d = QDate::fromString(s.trimmed(), "yyyy-MM-dd");
    return d;
}

bool Commande::ajouter()
{
    QString montantNorm = montant.trimmed().replace(',', '.').remove(' ');
    bool ok = false;
    double montantNum = montantNorm.toDouble(&ok);
    if (!ok || montantNum < 0) montantNum = 0;

    QSqlQuery query;
    query.prepare("INSERT INTO COMMANDE (DATE_COMMANDE, MONTANT, STATUT, NOM, ID_CLIENT) "
                 "VALUES (TO_DATE(:DATE_COMMANDE, 'DD/MM/YYYY'), :MONTANT, :STATUT, :NOM, :ID_CLIENT)");

    query.bindValue(":DATE_COMMANDE", date_commande);
    query.bindValue(":MONTANT", montantNum);
    query.bindValue(":STATUT", statut);
    query.bindValue(":NOM", nom);
    query.bindValue(":ID_CLIENT", id_client);
    return query.exec();
}

bool Commande::modifier(QString idCommande)
{
    QString montantNorm = montant.trimmed().replace(',', '.').remove(' ');
    bool ok = false;
    double montantNum = montantNorm.toDouble(&ok);
    if (!ok || montantNum < 0) montantNum = 0;

    QSqlQuery query;
    query.prepare("UPDATE COMMANDE SET DATE_COMMANDE=TO_DATE(:date_commande, 'DD/MM/YYYY'), MONTANT=:montant, STATUT=:statut, NOM=:nom, ID_CLIENT=:id_client WHERE ID_COMMANDE=:id_commande");
    query.bindValue(":id_commande", idCommande);
    query.bindValue(":date_commande", date_commande);
    query.bindValue(":montant", montantNum);
    query.bindValue(":statut", statut);
    query.bindValue(":nom", nom);
    query.bindValue(":id_client", id_client);
    return query.exec();
}

bool Commande::supprimer(QString idCommande)
{
    QSqlQuery query;
    query.prepare("DELETE FROM COMMANDE WHERE ID_COMMANDE = :id_commande");
    query.bindValue(":id_commande", idCommande);
    return query.exec();
}

QSqlQueryModel* Commande::afficher()
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT ID_COMMANDE, DATE_COMMANDE, TO_CHAR(MONTANT, '999999.99') AS MONTANT, STATUT, NOM, ID_CLIENT FROM COMMANDE");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID Commande"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Date"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Montant"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Statut"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("ID Client"));
    return model;
}

QSqlQueryModel* Commande::rechercher(const QString& idCommande, const QString& statut, int idClient)
{
    QSqlQuery query;
    QString sql = "SELECT * FROM COMMANDE WHERE 1=1";
    if (!idCommande.trimmed().isEmpty()) sql += " AND UPPER(ID_COMMANDE) LIKE UPPER(:idc)";
    if (!statut.trimmed().isEmpty()) sql += " AND UPPER(STATUT) = UPPER(:statut)";
    if (idClient > 0) sql += " AND ID_CLIENT = :id_client";
    query.prepare(sql);
    if (!idCommande.trimmed().isEmpty()) query.bindValue(":idc", "%" + idCommande.trimmed() + "%");
    if (!statut.trimmed().isEmpty()) query.bindValue(":statut", statut.trimmed());
    if (idClient > 0) query.bindValue(":id_client", idClient);
    query.exec();
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery(query);
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID Commande"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Date"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Montant"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Statut"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("ID Client"));
    return model;
}

QSqlQueryModel* Commande::trier(const QString& critereTri, bool ordreAsc)
{
    QString col = "DATE_COMMANDE";
    if (critereTri == "MONTANT") col = "MONTANT";
    else if (critereTri == "STATUT") col = "STATUT";
    QString ordre = ordreAsc ? " ASC" : " DESC";

    QSqlQueryModel* model = new QSqlQueryModel();
    QString sql = "SELECT * FROM COMMANDE ORDER BY " + col + ordre;
    model->setQuery(sql);

    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID Commande"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Date"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Montant"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Statut"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("ID Client"));
    return model;
}

double Commande::chiffreAffairesTotal()
{
    QSqlQuery query;
    query.prepare("SELECT NVL(SUM(MONTANT), 0) FROM COMMANDE WHERE STATUT != 'Annulée'");
    if (query.exec() && query.next())
        return query.value(0).toDouble();
    return 0.0;
}

QSqlQueryModel* Commande::commandesParClient(int idClient)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery(QString("SELECT * FROM COMMANDE WHERE ID_CLIENT = %1 ORDER BY DATE_COMMANDE DESC").arg(idClient));
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID Commande"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Date"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Montant"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Statut"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("ID Client"));
    return model;
}

QSqlQueryModel* Commande::statistiquesParStatut()
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT STATUT, COUNT(*) AS NOMBRE FROM COMMANDE GROUP BY STATUT ORDER BY NOMBRE DESC");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("Statut"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nombre"));
    return model;
}

QSqlQueryModel* Commande::statistiquesClientsParCommandes()
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT c.ID_CLIENT, c.NOM, c.PRENOM, COUNT(cmd.ID_COMMANDE) AS NB_COMMANDES, NVL(SUM(cmd.MONTANT), 0) AS MONTANT_TOTAL FROM CLIENT c LEFT JOIN COMMANDE cmd ON c.ID_CLIENT = cmd.ID_CLIENT GROUP BY c.ID_CLIENT, c.NOM, c.PRENOM ORDER BY NB_COMMANDES DESC");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Nb commandes"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Montant total"));
    return model;
}
