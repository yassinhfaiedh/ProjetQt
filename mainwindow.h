#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlQueryModel>
#include <QtCharts/QChartView>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void rafraichirClients();
    void rafraichirCommandes();

private slots:
    void on_ajouterButton_clicked();
    void on_afficherbutton_clicked();
    void on_updateButton_clicked();
    void on_idLineEdit_delete_cursorPositionChanged(int arg1, int arg2);
    void on_deleteButton_clicked();

    void on_ajouterCmdButton_clicked();
    void on_afficherCmdButton_clicked();
    void on_deleteCmdButton_clicked();
    void on_updateCmdButton_clicked();

    void on_btnRechercherClient_clicked();
    void on_btnTrierClient_clicked();
    void on_btnExportPdfClients_clicked();
    void on_btnListeAlphaClient_clicked();
    void on_btnStatsClientsParInitiale_clicked();
    void on_btnRechercherCommande_clicked();
    void on_btnTrierCommande_clicked();
    void on_btnExportPdfCommandes_clicked();
    void on_btnCmdParClient_clicked();

private:
    void remplirComboClients();
    void miseAJourGraphiqueClients();
    void miseAJourGraphiqueCommandes();
    void exporterTableVersPdf(QAbstractItemModel* model, const QString& titre, const QString& filePath);

    Ui::MainWindow *ui;
    QtCharts::QChartView* m_chartViewClient;
    QtCharts::QChartView* m_chartViewCommande;
};

#endif // MAINWINDOW_H
