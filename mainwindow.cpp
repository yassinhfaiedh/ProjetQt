#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "client.h"
#include "commande.h"
#include <QMessageBox>
#include <QDate>
#include <QFileDialog>
#include <QPrinter>
#include <QPainter>
#include <QTextDocument>
#include <QVBoxLayout>
#include <QAbstractItemModel>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QSqlRecord>
#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QChart>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarCategoryAxis>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_chartViewClient(nullptr)
    , m_chartViewCommande(nullptr)
{
    ui->setupUi(this);
    ui->dateCommandeEdit->setDate(QDate::currentDate());
    ui->dateCmdDateEdit_2->setDate(QDate::currentDate());
    ui->statutCombo->addItems(Commande::listStatuts());
    ui->statutCombo_2->addItems(Commande::listStatuts());

    ui->triClientCombo->addItems(QStringList() << "NOM" << "PRENOM" << "EMAIL");
    ui->ordreTriClientCombo->addItems(QStringList() << "Ascendant" << "Descendant");
    ui->triCommandeCombo->addItems(QStringList() << "DATE_COMMANDE" << "MONTANT" << "STATUT");
    ui->ordreTriCmdCombo->addItems(QStringList() << "Ascendant" << "Descendant");
    ui->rechStatutCombo->addItem("");
    ui->rechStatutCombo->addItems(Commande::listStatuts());

    m_chartViewClient = new QtCharts::QChartView(this);
    if (!ui->chartClientWidget->layout()) ui->chartClientWidget->setLayout(new QVBoxLayout);
    ui->chartClientWidget->layout()->addWidget(m_chartViewClient);
    m_chartViewCommande = new QtCharts::QChartView(this);
    if (!ui->chartCommandeWidget->layout()) ui->chartCommandeWidget->setLayout(new QVBoxLayout);
    ui->chartCommandeWidget->layout()->addWidget(m_chartViewCommande);

    QList<QTableView*> tables;
    tables << ui->tableView << ui->tableViewCmd << ui->tableViewRechercheClient << ui->tableViewRechercheCmd;
    for (QTableView* tv : tables) {
        tv->setAlternatingRowColors(true);
        tv->setSelectionBehavior(QAbstractItemView::SelectRows);
        tv->setSelectionMode(QAbstractItemView::SingleSelection);
        tv->setShowGrid(true);
        tv->verticalHeader()->setVisible(false);
        tv->horizontalHeader()->setStretchLastSection(true);
        tv->setSortingEnabled(false);
    }

    remplirComboClients();
    rafraichirClients();
    rafraichirCommandes();
    miseAJourGraphiqueClients();
    miseAJourGraphiqueCommandes();
}

void MainWindow::remplirComboClients()
{
    Client c;
    QSqlQueryModel* m = c.afficher();
    ui->comboClientAdd->clear();
    ui->comboClientModify->clear();
    ui->comboClientAdd->addItem("— Sélectionner un client —", 0);
    ui->comboClientModify->addItem("— Sélectionner un client —", 0);
    for (int i = 0; i < m->rowCount(); i++) {
        int id = m->record(i).value(0).toInt();
        QString nom = m->record(i).value(1).toString();
        QString prenom = m->record(i).value(2).toString();
        QString display = nom + " " + prenom + " (ID " + QString::number(id) + ")";
        ui->comboClientAdd->addItem(display, id);
        ui->comboClientModify->addItem(display, id);
    }
}

void MainWindow::rafraichirClients()
{
    Client c;
    ui->tableView->setModel(c.afficher());
    if (ui->labelNbClients) {
        int n = c.compter();
        ui->labelNbClients->setText(QString("Nombre de clients : %1").arg(n));
    }
    remplirComboClients();
    miseAJourGraphiqueClients();
}

void MainWindow::rafraichirCommandes()
{
    Commande cmd;
    ui->tableViewCmd->setModel(cmd.afficher());
    if (ui->labelChiffreAffaires) {
        double ca = cmd.chiffreAffairesTotal();
        ui->labelChiffreAffaires->setText(QString("Chiffre d'affaires total : %1").arg(ca, 0, 'f', 2));
    }
    miseAJourGraphiqueCommandes();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// === Button Slots ===

void MainWindow::on_ajouterButton_clicked()
{
    QString nom = ui->nomEdit->text().trimmed();
    QString prenom = ui->prenomEdit->text().trimmed();
    QString adresse = ui->adresseEdit->text().trimmed();
    QString tel = ui->telEdit->text().trimmed();
    QString email = ui->emailEdit->text().trimmed();

    Client c(nom, prenom, adresse, tel, email);
    bool test = c.ajouter();

    if (test) {
        statusBar()->showMessage("Client ajouté avec succès.", 4000);
        QMessageBox::information(this, "Succès", "Client ajouté avec succès.");
        ui->nomEdit->clear();
        ui->prenomEdit->clear();
        ui->adresseEdit->clear();
        ui->telEdit->clear();
        ui->emailEdit->clear();
        rafraichirClients();
    } else {
        QString msg = c.dernierErreur().isEmpty() ? "L'ajout a échoué." : c.dernierErreur();
        statusBar()->showMessage(msg, 6000);
        QMessageBox::critical(this, "Erreur", msg);
    }
}

void MainWindow::on_afficherbutton_clicked()
{
    rafraichirClients();
    statusBar()->showMessage("Liste des clients actualisée.", 3000);
}

void MainWindow::on_updateButton_clicked()
{
    int id = ui->idLineEdit->text().toInt();
    QString nom = ui->nomLineEdit_2->text().trimmed();
    QString prenom = ui->prenomLineEdit_2->text().trimmed();
    QString adresse = ui->adresseLineEdit_2->text().trimmed();
    QString telephone = ui->telephoneLineEdit_2->text().trimmed();
    QString email = ui->emailLineEdit_2->text().trimmed();

    Client c(nom, prenom, adresse, telephone, email);
    bool test = c.modifier(id);

    if (test) {
        statusBar()->showMessage("Client modifié avec succès.", 4000);
        QMessageBox::information(this, "Succès", "Client modifié avec succès.");
        rafraichirClients();
    } else {
        QString msg = c.dernierErreur().isEmpty() ? "Échec de la modification." : c.dernierErreur();
        statusBar()->showMessage(msg, 6000);
        QMessageBox::critical(this, "Erreur", msg);
    }
}

void MainWindow::on_idLineEdit_delete_cursorPositionChanged(int arg1, int arg2)
{

}

void MainWindow::on_deleteButton_clicked()
{
    int id = ui->idLineEdit_delete->text().toInt();
    if (id <= 0) {
        QMessageBox::warning(this, "Attention", "Veuillez saisir un ID client valide.");
        return;
    }
    Client c;
    bool test = c.supprimer(id);

    if (test) {
        statusBar()->showMessage("Client supprimé.", 4000);
        QMessageBox::information(this, "Succès", "Client supprimé avec succès.");
        ui->idLineEdit_delete->clear();
        rafraichirClients();
    } else {
        statusBar()->showMessage("Échec de la suppression.", 4000);
        QMessageBox::critical(this, "Erreur", "Échec de la suppression (vérifiez l'ID ou les commandes liées).");
    }
}

// === Commandes ===

void MainWindow::on_ajouterCmdButton_clicked()
{
    QString dateStr = Commande::dateToString(ui->dateCommandeEdit->date());
    QString montant = ui->montantEdit->text().trimmed();
    QString nom = ui->nomCommandeEdit->text().trimmed();
    QString statut = ui->statutCombo->currentText();
    int idClient = ui->comboClientAdd->currentData().toInt();

    if (idClient <= 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner un client.");
        return;
    }
    if (montant.isEmpty()) {
        QMessageBox::warning(this, "Attention", "Veuillez saisir le montant.");
        return;
    }

    Commande cmd(dateStr, montant, statut, nom, idClient);
    bool test = cmd.ajouter();

    if (test) {
        statusBar()->showMessage("Commande ajoutée (ID généré automatiquement).", 4000);
        QMessageBox::information(this, "Succès", "Commande ajoutée avec succès. L'ID a été généré automatiquement.");
        QString smsBody = QString("Nouvelle commande - Client ID: %1 | Montant: %2 | Statut: %3").arg(idClient).arg(montant).arg(statut);
        ui->montantEdit->clear();
        ui->nomCommandeEdit->clear();
        ui->comboClientAdd->setCurrentIndex(0);
        ui->dateCommandeEdit->setDate(QDate::currentDate());
        rafraichirCommandes();
    } else {
        statusBar()->showMessage("Échec ajout commande.", 4000);
        QMessageBox::critical(this, "Échec", "L'ajout a échoué. Vérifiez que l'ID client existe (exécutez le script Oracle pour l'auto-ID si besoin).");
    }
}

void MainWindow::on_afficherCmdButton_clicked()
{
    rafraichirCommandes();
    statusBar()->showMessage("Liste des commandes actualisée.", 3000);
}

void MainWindow::on_deleteCmdButton_clicked()
{
    QString idCmd = ui->idCmdDeleteEdit->text().trimmed();
    if (idCmd.isEmpty()) {
        QMessageBox::warning(this, "Attention", "Veuillez saisir l'ID de la commande à supprimer.");
        return;
    }
    Commande cmd;
    bool test = cmd.supprimer(idCmd);

    if (test) {
        statusBar()->showMessage("Commande supprimée.", 4000);
        QMessageBox::information(this, "Succès", "Commande supprimée avec succès.");
        ui->idCmdDeleteEdit->clear();
        rafraichirCommandes();
    } else {
        statusBar()->showMessage("Échec suppression.", 4000);
        QMessageBox::critical(this, "Erreur", "Échec de la suppression. Vérifiez l'ID.");
    }
}

void MainWindow::on_updateCmdButton_clicked()
{
    QString idCmd = ui->idCmdLineEdit->text().trimmed();
    QString dateStr = Commande::dateToString(ui->dateCmdDateEdit_2->date());
    QString montant = ui->montantLineEdit_2->text().trimmed();
    QString nom = ui->nomCmdLineEdit_2->text().trimmed();
    QString statut = ui->statutCombo_2->currentText();
    int idClient = ui->comboClientModify->currentData().toInt();

    if (idCmd.isEmpty()) {
        QMessageBox::warning(this, "Attention", "Veuillez saisir l'ID de la commande à modifier.");
        return;
    }
    if (idClient <= 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner un client.");
        return;
    }

    Commande cmd(idCmd, dateStr, montant, statut, nom, idClient);
    bool test = cmd.modifier(idCmd);

    if (test) {
        statusBar()->showMessage("Commande modifiée.", 4000);
        QMessageBox::information(this, "Succès", "Commande modifiée avec succès.");
        rafraichirCommandes();
    } else {
        statusBar()->showMessage("Échec modification.", 4000);
        QMessageBox::critical(this, "Erreur", "Échec de la modification. Vérifiez l'ID commande et l'ID client.");
    }
}

// === Recherche & Stats — Clients ===

void MainWindow::on_btnRechercherClient_clicked()
{
    Client c;
    QSqlQueryModel* model = c.rechercher(ui->rechNomEdit->text(), ui->rechPrenomEdit->text(), ui->rechEmailEdit->text());
    ui->tableViewRechercheClient->setModel(model);
    statusBar()->showMessage("Recherche effectuée.", 3000);
}

void MainWindow::on_btnTrierClient_clicked()
{
    QString critere = ui->triClientCombo->currentText();
    bool asc = (ui->ordreTriClientCombo->currentIndex() == 0);
    Client c;
    QSqlQueryModel* model = c.trier(critere, asc);
    ui->tableViewRechercheClient->setModel(model);
    statusBar()->showMessage("Tri appliqué.", 3000);
}

void MainWindow::on_btnExportPdfClients_clicked()
{
    QAbstractItemModel* model = ui->tableViewRechercheClient->model();
    if (!model || model->rowCount() == 0) {
        Client c;
        model = c.afficher();
    }
    if (!model || model->rowCount() == 0) {
        QMessageBox::warning(this, "Export", "Aucune donnée à exporter.");
        return;
    }
    QString path = QFileDialog::getSaveFileName(this, "Exporter en PDF", "", "PDF (*.pdf)");
    if (path.isEmpty()) return;
    exporterTableVersPdf(model, "Liste des clients", path);
    statusBar()->showMessage("PDF exporté.", 4000);
}

void MainWindow::on_btnListeAlphaClient_clicked()
{
    Client c;
    ui->tableViewRechercheClient->setModel(c.afficherParOrdreAlphabetique());
    statusBar()->showMessage("Liste alphabétique affichée.", 3000);
}

void MainWindow::on_btnStatsClientsParInitiale_clicked()
{
    Client c;
    ui->tableViewRechercheClient->setModel(c.statistiquesParInitiale());
    statusBar()->showMessage("Statistiques clients par initiale affichées.", 3000);
}

// === Recherche & Stats — Commandes ===

void MainWindow::on_btnRechercherCommande_clicked()
{
    QString statut = ui->rechStatutCombo->currentText();
    int idClient = ui->rechIdClientEdit->text().toInt();
    Commande cmd;
    QSqlQueryModel* model = cmd.rechercher(ui->rechIdCmdEdit->text(), statut, idClient);
    ui->tableViewRechercheCmd->setModel(model);
    statusBar()->showMessage("Recherche effectuée.", 3000);
}

void MainWindow::on_btnTrierCommande_clicked()
{
    QString critere = ui->triCommandeCombo->currentText();
    bool asc = (ui->ordreTriCmdCombo->currentIndex() == 0);
    Commande cmd;
    QSqlQueryModel* model = cmd.trier(critere, asc);
    ui->tableViewRechercheCmd->setModel(model);
    statusBar()->showMessage("Tri appliqué.", 3000);
}

void MainWindow::on_btnExportPdfCommandes_clicked()
{
    QAbstractItemModel* model = ui->tableViewRechercheCmd->model();
    if (!model || model->rowCount() == 0) {
        Commande cmd;
        model = cmd.afficher();
    }
    if (!model || model->rowCount() == 0) {
        QMessageBox::warning(this, "Export", "Aucune donnée à exporter.");
        return;
    }
    QString path = QFileDialog::getSaveFileName(this, "Exporter en PDF", "", "PDF (*.pdf)");
    if (path.isEmpty()) return;
    exporterTableVersPdf(model, "Liste des commandes", path);
    statusBar()->showMessage("PDF exporté.", 4000);
}

void MainWindow::on_btnCmdParClient_clicked()
{
    int idClient = ui->cmdParClientEdit->text().toInt();
    if (idClient <= 0) {
        QMessageBox::warning(this, "Attention", "Saisissez un ID client valide.");
        return;
    }
    Commande cmd;
    ui->tableViewRechercheCmd->setModel(cmd.commandesParClient(idClient));
    statusBar()->showMessage("Commandes du client affichées.", 3000);
}

// === Graphiques (mis à jour à chaque changement BD) ===

void MainWindow::miseAJourGraphiqueClients()
{
    if (!m_chartViewClient) return;
    Commande cmd;
    QSqlQueryModel* stats = cmd.statistiquesClientsParCommandes();
    QtCharts::QBarSet* set = new QtCharts::QBarSet("Nb commandes");
    QStringList categories;
    for (int i = 0; i < stats->rowCount(); i++) {
        QString nom = stats->record(i).value(1).toString();
        QString prenom = stats->record(i).value(2).toString();
        categories << (nom + " " + prenom).trimmed();
        set->append(stats->record(i).value(3).toInt());
    }
    QtCharts::QBarSeries* series = new QtCharts::QBarSeries();
    series->append(set);
    QtCharts::QChart* chart = new QtCharts::QChart();
    chart->addSeries(series);
    chart->setTitle("Commandes par client");
    QtCharts::QBarCategoryAxis* axisX = new QtCharts::QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
    QtCharts::QValueAxis* axisY = new QtCharts::QValueAxis();
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    m_chartViewClient->setChart(chart);
}

void MainWindow::miseAJourGraphiqueCommandes()
{
    if (!m_chartViewCommande) return;
    Commande cmd;
    QSqlQueryModel* stats = cmd.statistiquesParStatut();
    QtCharts::QBarSet* set = new QtCharts::QBarSet("Commandes");
    QStringList categories;
    for (int i = 0; i < stats->rowCount(); i++) {
        categories << stats->record(i).value(0).toString();
        set->append(stats->record(i).value(1).toInt());
    }
    QtCharts::QBarSeries* series = new QtCharts::QBarSeries();
    series->append(set);
    QtCharts::QChart* chart = new QtCharts::QChart();
    chart->addSeries(series);
    chart->setTitle("Commandes par statut");
    QtCharts::QBarCategoryAxis* axisX = new QtCharts::QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);
    QtCharts::QValueAxis* axisY = new QtCharts::QValueAxis();
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);
    m_chartViewCommande->setChart(chart);
}

void MainWindow::exporterTableVersPdf(QAbstractItemModel* model, const QString& titre, const QString& filePath)
{
    int colCount = model->columnCount();
    int rowCount = model->rowCount();
    if (rowCount == 0) {
        QMessageBox::warning(this, "Export PDF", "Aucune donnée à exporter.");
        return;
    }

    QString html;
    html += "<html><head><meta charset='UTF-8'></head><body style='font-family: Segoe UI, Arial; font-size: 10pt;'>";
    html += "<h2 style='color: #1e40af; margin-bottom: 16px;'>" + titre + "</h2>";
    html += "<p style='color: #64748b; margin-bottom: 12px;'>Généré le " + QDate::currentDate().toString("dd/MM/yyyy") + " — " + QString::number(rowCount) + " ligne(s)</p>";
    html += "<table border='1' cellpadding='6' cellspacing='0' style='border-collapse: collapse; width: 100%;'>";
    html += "<thead><tr style='background: #1e40af; color: white; font-weight: bold;'>";
    for (int c = 0; c < colCount; c++) {
        QString h = model->headerData(c, Qt::Horizontal).toString();
        html += "<th>" + h.toHtmlEscaped() + "</th>";
    }
    html += "</tr></thead><tbody>";
    for (int r = 0; r < rowCount; r++) {
        QString bg = (r % 2 == 0) ? QString("#f8fafc") : QString("#fff");
        html += "<tr style='background: " + bg + ";'>";
        for (int c = 0; c < colCount; c++) {
            QString cell = model->index(r, c).data().toString();
            html += "<td>" + cell.toHtmlEscaped() + "</td>";
        }
        html += "</tr>";
    }
    html += "</tbody></table></body></html>";

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);
    printer.setPageSize(QPrinter::A4);
    printer.setPageMargins(15, 15, 15, 15, QPrinter::Millimeter);

    QTextDocument doc;
    doc.setHtml(html);
    doc.setPageSize(printer.pageRect(QPrinter::Point).size());
    doc.print(&printer);

    QMessageBox::information(this, "Export PDF", "Fichier enregistré :\n" + filePath);
}
