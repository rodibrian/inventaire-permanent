#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>

#define ENTREE 0
#define SORTIE 1
#define MAX 20

#include <QTableWidgetItem>

namespace Ui {
class MainWindow;
}

struct produit {
    int* quantite;
    int* prixUnitaire;
    int type;
};



class MainWindow : public QMainWindow
{
    Q_OBJECT
    
public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

    void init();

    produit lesOperations[MAX];

    produit convert_stock_to_values(QString qte, QString pU);

    int positionRow;

    int posTop;

    void setEdit(int row, int col,int nRow);

    void setTotal(int e_qte,int e_pu,int s_qte,int s_pu,int st_qte,int st_pu);

    int nElement_row(QString str);

    void runTotal();

    int tot_sortie;

    QString date_operation;
    
private slots:

    void on_iQte_init_valueChanged(int arg1);


    void on_iPU_init_valueChanged(int arg1);

    void on_iQte_op_valueChanged(int arg1);

    void on_iPU_op_valueChanged(int arg1);

    void on_btnAddSI_clicked();

    void on_btnAdd_op_clicked();

    void on_cOperation_currentTextChanged(const QString &arg1);

    void on_actionA_propos_de_l_application_triggered();

    void on_actionQuitter_l_application_triggered();

    void on_actionR_initialiser_triggered();

private:
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
