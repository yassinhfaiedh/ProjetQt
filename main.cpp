#include "connection.h"
#include <QApplication>
#include "mainwindow.h"
#include <QDebug>
#include <QSslSocket>
#include <QDir>
#include <QFileInfo>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // === SSL DIAGNOSTIC ===
    qDebug() << "======= SSL DIAGNOSTIC =======";
    qDebug() << "App Directory:" << QCoreApplication::applicationDirPath();

    // Check if DLL files exist
    QString appDir = QCoreApplication::applicationDirPath();
    QFileInfo crypto(appDir + "/libcrypto-1_1.dll");
    QFileInfo ssl(appDir + "/libssl-1_1.dll");

    qDebug() << "libcrypto-1_1.dll exists:" << crypto.exists() << "Size:" << crypto.size() << "bytes";
    qDebug() << "libssl-1_1.dll exists:" << ssl.exists() << "Size:" << ssl.size() << "bytes";

    // Check SSL support
    qDebug() << "SSL Support:" << QSslSocket::supportsSsl();
    qDebug() << "SSL Build Version:" << QSslSocket::sslLibraryBuildVersionString();
    qDebug() << "SSL Runtime Version:" << QSslSocket::sslLibraryVersionString();

    if (!QSslSocket::supportsSsl()) {
        qDebug() << "ERROR: SSL NOT SUPPORTED!";
        qDebug() << "Expected build version:" << QSslSocket::sslLibraryBuildVersionString();
        qDebug() << "Loaded runtime version:" << QSslSocket::sslLibraryVersionString();
    } else {
        qDebug() << "SUCCESS: SSL is supported!";
    }
    qDebug() << "==============================";

    // === DATABASE CONNECTION ===
    Connection c;
    bool test = c.createConnection();

    if (test)
        qDebug() << "Connexion à la base réussie ✅";
    else
        qDebug() << "Connexion à la base échouée ❌";

    MainWindow w;
    w.show();

    return a.exec();
}
