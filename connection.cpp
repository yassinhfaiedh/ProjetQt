#include "connection.h"
#include <QSqlError>
#include <QDebug>

Connection::Connection() {}

bool Connection::createConnection()
{
    // Use ODBC (since Oracle uses ODBC here)
    db = QSqlDatabase::addDatabase("QODBC");

    // 👇 Replace with your DSN name from ODBC 32-bit setup
    db.setDatabaseName("test"); // DSN name (not the DB name)
    db.setUserName("system");       // Oracle username
    db.setPassword("system"); // Oracle password

    if (db.open()) {
        qDebug() << "✅ Connexion réussie à la base Oracle";
        return true;
    } else {
        qDebug() << "❌ Échec connexion Oracle:" << db.lastError().text();
        return false;
    }
}

void Connection::closeConnection()
{
    db.close();
}
