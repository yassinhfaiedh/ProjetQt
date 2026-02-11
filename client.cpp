#include "client.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QRegularExpression>

Client::Client() {}

Client::Client(QString nom, QString prenom, QString adresse, QString telephone, QString email)
{
    this->nom = nom.trimmed();
    this->prenom = prenom.trimmed();
    this->adresse = adresse.trimmed();
    this->telephone = telephone.trimmed();
    this->email = email.trimmed();
}

bool Client::valider(const QString& nom, const QString& prenom, const QString& telephone,
                     const QString& email, QString* err)
{
    if (nom.isEmpty()) { if (err) *err = "Le nom est obligatoire."; return false; }
    if (prenom.isEmpty()) { if (err) *err = "Le prénom est obligatoire."; return false; }
    bool ok;
    int tel = telephone.trimmed().toInt(&ok);
    if (!ok || tel <= 0 || telephone.trimmed().length() < 8) {
        if (err) *err = "Téléphone invalide (chiffres, 8 caractères min)."; return false;
    }
    QRegularExpression emailRe(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    if (email.isEmpty() || !emailRe.match(email).hasMatch()) {
        if (err) *err = "Email invalide."; return false;
    }
    if (err) *err = QString();
    return true;
}

bool Client::ajouter()
{
    m_dernierErreur.clear();
    if (!valider(nom, prenom, telephone, email, &m_dernierErreur))
        return false;
    QSqlQuery query;
    query.prepare("INSERT INTO CLIENT (NOM, PRENOM, ADRESSE, TELEPHONE, EMAIL) "
                  "VALUES (:NOM, :PRENOM, :ADRESSE, :TELEPHONE, :EMAIL)");
    query.bindValue(":NOM", nom);
    query.bindValue(":PRENOM", prenom);
    query.bindValue(":ADRESSE", adresse);
    query.bindValue(":TELEPHONE", telephone.toInt());
    query.bindValue(":EMAIL", email);
    if (!query.exec()) {
        m_dernierErreur = query.lastError().text();
        return false;
    }
    return true;
}
QSqlQueryModel* Client::afficher()
{
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT ID_CLIENT, NOM, PRENOM, ADRESSE, TO_CHAR(TELEPHONE, '9999999999') AS TELEPHONE, EMAIL FROM CLIENT");

    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Adresse"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Téléphone"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Email"));

    return model;
}

bool Client::modifier(int id)
{
    m_dernierErreur.clear();
    if (id <= 0) { m_dernierErreur = "ID client invalide."; return false; }
    if (!valider(nom, prenom, telephone, email, &m_dernierErreur))
        return false;
    QSqlQuery query;
    query.prepare("UPDATE CLIENT SET NOM=:nom, PRENOM=:prenom, ADRESSE=:adresse, TELEPHONE=:telephone, EMAIL=:email WHERE ID_CLIENT=:id");
    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":adresse", adresse);
    query.bindValue(":telephone", telephone.toInt());
    query.bindValue(":email", email);
    if (!query.exec()) {
        m_dernierErreur = query.lastError().text();
        return false;
    }
    return true;
}
bool Client::supprimer(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM CLIENT WHERE ID_CLIENT = :id");
    query.bindValue(":id", id);
    return query.exec();
}

QSqlQueryModel* Client::rechercher(const QString& nom, const QString& prenom, const QString& email)
{
    QSqlQuery query;
    QString sql = "SELECT ID_CLIENT, NOM, PRENOM, ADRESSE, TELEPHONE, EMAIL FROM CLIENT WHERE 1=1";
    if (!nom.trimmed().isEmpty()) { sql += " AND UPPER(NOM) LIKE UPPER(:nom)"; }
    if (!prenom.trimmed().isEmpty()) { sql += " AND UPPER(PRENOM) LIKE UPPER(:prenom)"; }
    if (!email.trimmed().isEmpty()) { sql += " AND UPPER(EMAIL) LIKE UPPER(:email)"; }
    query.prepare(sql);
    if (!nom.trimmed().isEmpty()) query.bindValue(":nom", "%" + nom.trimmed() + "%");
    if (!prenom.trimmed().isEmpty()) query.bindValue(":prenom", "%" + prenom.trimmed() + "%");
    if (!email.trimmed().isEmpty()) query.bindValue(":email", "%" + email.trimmed() + "%");
    query.exec();
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery(query);
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Adresse"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Téléphone"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Email"));
    return model;
}

QSqlQueryModel* Client::trier(const QString& critereTri, bool ordreAsc)
{
    QString col = "NOM";
    if (critereTri == "PRENOM") col = "PRENOM";
    else if (critereTri == "EMAIL") col = "EMAIL";
    QString ordre = ordreAsc ? " ASC" : " DESC";
    QSqlQuery query;
    query.prepare("SELECT ID_CLIENT, NOM, PRENOM, ADRESSE, TELEPHONE, EMAIL FROM CLIENT ORDER BY " + col + ordre);
    query.exec();
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery(query);
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Adresse"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Téléphone"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Email"));
    return model;
}

int Client::compter()
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM CLIENT");
    if (query.exec() && query.next())
        return query.value(0).toInt();
    return 0;
}

QSqlQueryModel* Client::afficherParOrdreAlphabetique()
{
    QSqlQuery query;
    query.prepare("SELECT ID_CLIENT, NOM, PRENOM, ADRESSE, TELEPHONE, EMAIL FROM CLIENT ORDER BY NOM ASC, PRENOM ASC");
    query.exec();
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery(query);
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Adresse"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Téléphone"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Email"));
    return model;
}

QSqlQueryModel* Client::statistiquesParInitiale()
{
    QSqlQuery query;
    query.prepare("SELECT SUBSTR(NOM, 1, 1) AS INITIALE, COUNT(*) AS NOMBRE FROM CLIENT GROUP BY SUBSTR(NOM, 1, 1) ORDER BY INITIALE");
    query.exec();
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery(query);
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("Initiale"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nombre"));
    return model;
}
