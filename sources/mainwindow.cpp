#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QStandardItem>
#include <QTextEdit>

#include <QDebug>

#include <malloc.h>

#include <iostream>
#include <string>

#define MAX_OP 100

using namespace std;

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    init();

    /*QTextEdit* edit = new QTextEdit();
    edit->setText(ui->tableWidget->item(0,6)->text());

    ui->tableWidget->setCellWidget(0,6,edit);

    ui->tableWidget->cellWidget(0,6)->setMinimumHeight(3*20);*/

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::init(){

    // init sortie

    tot_sortie = 0;

    //position tableau
    posTop = 30;

    //position premier ligne
    positionRow = 0;

    ui->tabWidget->widget(0)->setEnabled(1);

    // can't doing operation on init
    ui->tabWidget->widget(1)->setEnabled(0);

    //disable edit table
    //ui->tableWidget->setEnabled(0);

    // montan non modifiable, générer automatique

    ui->iMontant_init->setEnabled(0);
    ui->iMontant_op->setEnabled(0);

    // valeur maximal

    int MAX_VALUE = 1000000;

    ui->iQte_init->setMaximum(MAX_VALUE);
    ui->iQte_op->setMaximum(MAX_VALUE);

    ui->iPU_init->setMaximum(MAX_VALUE*100000);
    ui->iPU_op->setMaximum(MAX_VALUE*100000);

    ui->iMontant_init->setMaximum(MAX_VALUE* 100000000);
    ui->iMontant_op->setMaximum(MAX_VALUE* 100000000);

    // row count

    ui->tableWidget->setRowCount(MAX_OP);
}

// auto affect valu with Montant = Qte *  PU

void MainWindow::on_iQte_init_valueChanged(int arg1)
{
    ui->iMontant_init->setValue(arg1 * ui->iPU_init->value());
}

void MainWindow::on_iPU_init_valueChanged(int arg1)
{
    ui->iMontant_init->setValue(arg1 * ui->iQte_init->value());
}

void MainWindow::on_iQte_op_valueChanged(int arg1)
{
    ui->iMontant_op->setValue(arg1 * ui->iPU_op->value());
}

void MainWindow::on_iPU_op_valueChanged(int arg1)
{
    ui->iMontant_op->setValue(arg1 * ui->iQte_op->value());
}

void MainWindow::on_btnAddSI_clicked()
{
    if (ui->iQte_init->value() != 0 && ui->iMontant_init->value() != 0) {

        date_operation = ui->iDate_init->date().toString();

        // ajout du SI

        int* qte = (int*) malloc(2*sizeof(int));
        int* pU = (int*) malloc(sizeof(int));

        qte[0] = ui->iQte_init->value();
        pU[0] = ui->iPU_init->value();


        // affectation dans le tableau

        lesOperations[positionRow].quantite = qte;
        lesOperations[positionRow].prixUnitaire = pU;
        lesOperations[positionRow].type = ENTREE;

        // message de reussite

        QMessageBox::information(this,"Ajout fait","Stock Initial ajouté avec succès!");

        // affichage

        //QString date = QString::number(positionRow+1) + "/Jan/2021";
        QString libelle = "Stock Initial";

        ui->tableWidget->setItem(positionRow,0,new QTableWidgetItem(date_operation));
        ui->tableWidget->setItem(positionRow,1,new QTableWidgetItem(libelle));

        ui->tableWidget->setItem(positionRow,2,new QTableWidgetItem(QString::number(qte[0])));
        ui->tableWidget->setItem(positionRow,3,new QTableWidgetItem(QString::number(pU[0])));
        ui->tableWidget->setItem(positionRow,4,new QTableWidgetItem(QString::number(qte[0] * pU[0])));


        ui->tableWidget->setItem(positionRow,5,new QTableWidgetItem(""));
        ui->tableWidget->setItem(positionRow,6,new QTableWidgetItem(""));
        ui->tableWidget->setItem(positionRow,7,new QTableWidgetItem(""));

        // ajouter stock par defaut SI = stock Initial

        ui->tableWidget->setItem(positionRow,8,new QTableWidgetItem(QString::number(qte[0])));
        ui->tableWidget->setItem(positionRow,9,new QTableWidgetItem(QString::number(pU[0])));
        ui->tableWidget->setItem(positionRow,10,new QTableWidgetItem(QString::number(qte[0] * pU[0])));

       runTotal();

        // tableau total

        ui->tableSomme->item(0,8)->setText(ui->tableWidget->item(positionRow,8)->text());
        ui->tableSomme->item(0,9)->setText(ui->tableWidget->item(positionRow,9)->text());
        ui->tableSomme->item(0,10)->setText(ui->tableWidget->item(positionRow,10)->text());


        // increment nLigne (resp position ligne)

        positionRow++;

        // astuce entre onglet

        ui->tabWidget->widget(0)->setEnabled(0);
        ui->tabWidget->widget(1)->setEnabled(1);

        ui->tabWidget->setCurrentIndex(1);


        // ajouter dans total

        setTotal(qte[0],pU[0],0,0,0,0);


    }
    else
        QMessageBox::critical(this,"Erreur sur remplissage","Veuillez entrer des valeurs non null!!");
}

void MainWindow::runTotal() {
    for (int i=0;i<11;i++)
        if (i!= 0 && i!=1 && i!=3 && i!=6) ui->tableSomme->setItem(0,i,new QTableWidgetItem("0"));
        else if (i==0) ui->tableSomme->setItem(0,i,new QTableWidgetItem("TOTAL"));
        else ui->tableSomme->setItem(0,i,new QTableWidgetItem(""));
}

void MainWindow::setTotal(int e_qte,int e_pu,int s_qte,int s_pu,int st_qte,int st_pu) {
    int e_montant=0,s_montant=0,st_montant=0;

    // entree

    if (e_qte*e_pu != 0) {
        e_montant = e_qte*e_pu;

        ui->tableSomme->item(0,2)->setText(QString::number(e_qte + ui->tableSomme->item(0,2)->text().toInt()));
        ui->tableSomme->item(0,3)->setText("");
        ui->tableSomme->item(0,4)->setText(QString::number(e_montant + ui->tableSomme->item(0,4)->text().toInt()));
    }

    // sortie

    if (s_qte*s_pu != 0) {
        s_montant = s_pu;

        ui->tableSomme->item(0,5)->setText(QString::number(s_qte + ui->tableSomme->item(0,5)->text().toInt()));
        ui->tableSomme->item(0,6)->setText("");
        ui->tableSomme->item(0,7)->setText(QString::number(s_montant));
    }

    // stock

    if (false) {
        st_montant = st_qte*st_pu;

        ui->tableSomme->item(0,8)->setText(QString::number(st_qte + ui->tableSomme->item(0,8)->text().toInt()));
        ui->tableSomme->item(0,9)->setText(QString::number(st_pu + ui->tableSomme->item(0,9)->text().toInt()));
        ui->tableSomme->item(0,10)->setText(QString::number(st_montant + ui->tableSomme->item(0,10)->text().toInt()));
    }
}


void MainWindow::on_btnAdd_op_clicked()
{
    if (ui->iQte_op->value() != 0) {

        int type = ui->cOperation->currentText() == "Entree d'un produit" ? ENTREE : SORTIE;

        if (type == ENTREE && ui->iPU_op->value() != 0) {

            // ajout du produit entree

            int* qte = (int*) malloc(sizeof(int));
            int* pU = (int*) malloc(sizeof(int));

            qte[0] = ui->iQte_op->value();
            pU[0] = ui->iPU_op->value();

            // ajouter dans total

            setTotal(qte[0],pU[0],0,0,0,0);

            // affectation dans le tableau

            lesOperations[positionRow].quantite = qte;
            lesOperations[positionRow].prixUnitaire = pU;
            lesOperations[positionRow].type = ENTREE;

            // message de reussite

            QMessageBox::information(this,"Ajout fait","Produit en entrée ajouté avec succès!");


            // affichage

            date_operation = ui->iDate_operation->date().toString();

            //QString date = QString::number(positionRow+1) + "/Jan/2021";
            QString libelle = "Entrée n°"+QString::number(positionRow+1);

            ui->tableWidget->setItem(positionRow,0,new QTableWidgetItem(date_operation));
            ui->tableWidget->setItem(positionRow,1,new QTableWidgetItem(libelle));

            ui->tableWidget->setItem(positionRow,2,new QTableWidgetItem(QString::number(qte[0])));
            ui->tableWidget->setItem(positionRow,3,new QTableWidgetItem(QString::number(pU[0])));
            ui->tableWidget->setItem(positionRow,4,new QTableWidgetItem(QString::number(qte[0] * pU[0])));

            // Creer un sortie vide


            ui->tableWidget->setItem(positionRow,5,new QTableWidgetItem(""));
            ui->tableWidget->setItem(positionRow,6,new QTableWidgetItem(""));
            ui->tableWidget->setItem(positionRow,7,new QTableWidgetItem(""));


            // ajout stock existant

            ui->tableWidget->setItem(positionRow,8,new QTableWidgetItem(ui->tableWidget->item(positionRow-1,8)->text() + ";" + QString::number(qte[0])));
            ui->tableWidget->setItem(positionRow,9,new QTableWidgetItem(ui->tableWidget->item(positionRow-1,9)->text() + ";" + QString::number(pU[0])));
            ui->tableWidget->setItem(positionRow,10,new QTableWidgetItem(ui->tableWidget->item(positionRow-1,10)->text() + ";" + QString::number(qte[0] * pU[0])));

            int nRow = nElement_row(ui->tableWidget->item(positionRow,8)->text());

            // stock

            for (int i=8;i<11;i++) {
                QTextEdit* edit = new QTextEdit();
                QString str= ui->tableWidget->item(positionRow,i)->text();
                str = str.replace(";","\n");
                edit->setText(str);
                ui->tableSomme->setCellWidget(0,i,edit);
            }

            for (int i=0;i<11;i++)
                setEdit(positionRow, i, nRow);

            posTop += nRow * 20;

            // increment nLigne (resp position ligne)

            positionRow++;

        }
        else if (type == SORTIE) { // sortie

            /// ici astuces programmeur, hors compta mais suit la loi :D :P

            int totalSortie = ui->iQte_op->value();


            produit stockEnCours = convert_stock_to_values(ui->tableWidget->item(positionRow-1,8)->text(),ui->tableWidget->item(positionRow-1,9)->text());

            for (int i=0;i<stockEnCours.type;i++) {
                qDebug() << stockEnCours.quantite[i];
            }


            int stockDisponible = 0;

            for (int i=0;i<stockEnCours.type;i++) // violation du code , désolée
            {
                stockDisponible+= stockEnCours.quantite[i];
            }


            if (stockDisponible < totalSortie ) // insufiisance de stock
            {
                QString msg = "Nombre de produit à sortie non disponible en stock! \n -Stock de produit disponible : " + QString::number(stockDisponible);
                QMessageBox::critical(this,"Stock non disponible",msg);
            }
            else {
                // operation de sortie & stock

                int tailleMax = stockEnCours.type;

                int *sortie_qte = (int*) malloc(tailleMax * sizeof(int));
                int *sortie_pu = (int*) malloc(tailleMax * sizeof(int));

                for (int i=0;i<tailleMax;i++){
                    sortie_qte[i] = 0;
                    sortie_pu[i] = 0;
                }

                int indice = 0;



                // operation de sortie de stock

                while (totalSortie > 0){

                    if (stockEnCours.quantite[indice]>=totalSortie) {
                        stockEnCours.quantite[indice] -= totalSortie;

                        sortie_qte[indice] = totalSortie;
                        sortie_pu[indice] = stockEnCours.prixUnitaire[indice];


                        totalSortie = 0;

                    }
                    else {

                        totalSortie -= stockEnCours.quantite[indice];

                        sortie_qte[indice] = stockEnCours.quantite[indice];
                        sortie_pu[indice] = stockEnCours.prixUnitaire[indice];

                        stockEnCours.quantite[indice] = 0;
                    }


                    tot_sortie+= sortie_pu[indice] * sortie_qte[indice];

                    indice++;
                }

                // ajouter dans total

                int tot_qte=0,tot_pu=0;
                for (int i=0;i<tailleMax;i++) {
                    tot_qte += sortie_qte[i];
                    tot_pu += sortie_pu[i];
                }

                setTotal(0,0,tot_qte,tot_sortie,0,0);



                /// APRèS CAlCUL DRESSAGE TABLEAU

                // tableau

                // pour stock

                QString strNewStock_qte = "";
                QString strNewStock_PU = "";
                QString strNewStock_Montant = "";

                for (int i=0;i<tailleMax;i++){
                    if (i != tailleMax - 1) {if (stockEnCours.quantite[i] != 0) {
                        strNewStock_qte += QString::number(stockEnCours.quantite[i]) + ";";
                        strNewStock_PU += QString::number(stockEnCours.prixUnitaire[i]) + ";";
                        strNewStock_Montant += QString::number(stockEnCours.quantite[i] * stockEnCours.prixUnitaire[i]) + ";";
                    }}
                    else {
                        if (stockEnCours.quantite[i] != 0) {
                            strNewStock_qte += QString::number(stockEnCours.quantite[i]);
                            strNewStock_PU += QString::number(stockEnCours.prixUnitaire[i]);
                            strNewStock_Montant += QString::number(stockEnCours.quantite[i] * stockEnCours.prixUnitaire[i]);
                        }
                    }
                }

                // pour sortie

                QString strSortie_qte = "";
                QString strSortie_PU = "";
                QString strSortie_Montant = "";

                for (int i=0;i<tailleMax;i++){
                    if (i != tailleMax - 1) {if (sortie_qte[i] != 0) {
                        strSortie_qte += QString::number(sortie_qte[i]) + ";";
                        strSortie_PU += QString::number(sortie_pu[i]) + ";";
                        strSortie_Montant += QString::number(sortie_qte[i] * sortie_pu[i]) + ";";
                    }}
                    else {
                        if (sortie_qte[i] != 0) {
                            strSortie_qte += QString::number(sortie_qte[i]);
                            strSortie_PU += QString::number(sortie_pu[i]);
                            strSortie_Montant += QString::number(sortie_qte[i] * sortie_pu[i]);
                        }
                    }
                }

                QString out_date = QString::number(positionRow+1) + "/Jan/2021";
                QString out_libelle= "Sortie n°" + QString::number(positionRow+1);

                ui->tableWidget->setItem(positionRow,0,new QTableWidgetItem(out_date));
                ui->tableWidget->setItem(positionRow,1,new QTableWidgetItem(out_libelle));


                ui->tableWidget->setItem(positionRow, 2,new QTableWidgetItem(""));
                ui->tableWidget->setItem(positionRow, 3,new QTableWidgetItem(""));
                ui->tableWidget->setItem(positionRow, 4,new QTableWidgetItem(""));

                ui->tableWidget->setItem(positionRow, 5,new QTableWidgetItem(strSortie_qte));
                ui->tableWidget->setItem(positionRow, 6,new QTableWidgetItem(strSortie_PU));
                ui->tableWidget->setItem(positionRow, 7,new QTableWidgetItem(strSortie_Montant));


                ui->tableWidget->setItem(positionRow, 8,new QTableWidgetItem(strNewStock_qte));
                ui->tableWidget->setItem(positionRow, 9,new QTableWidgetItem(strNewStock_PU));
                ui->tableWidget->setItem(positionRow, 10,new QTableWidgetItem(strNewStock_Montant));

                int nRow_1 = nElement_row(ui->tableWidget->item(positionRow,8)->text());
                int nRow_2 = nElement_row(ui->tableWidget->item(positionRow,5)->text());

                // stock

                for (int i=8;i<11;i++) {
                    QTextEdit* edit = new QTextEdit();
                    QString str= ui->tableWidget->item(positionRow,i)->text();
                    str = str.replace(";","\n");
                    edit->setText(str);
                    ui->tableSomme->setCellWidget(0,i,edit);
                }

                int nRow = nRow_1 > nRow_2 ? nRow_1 : nRow_2;


                for (int i=0;i<11;i++)
                    setEdit(positionRow, i, nRow);

                posTop += nRow * 20;

                positionRow++;

                // Message

                QMessageBox::information(this,"Produit Sorti!","Produit sortie avec succès!");
            }

        }
        else {
            QMessageBox::critical(this,"Erreur de remplissage","Veuillez entrer des valeurs non nulles!");
        }
    }

    else {
        QMessageBox::critical(this,"Erreur de remplissage","Veuillez entrer des valeurs non nulles!");
    }

}

int MainWindow::nElement_row(QString str) {

    QStringList str_string = str.split(";");

    return str_string.length();

}


void MainWindow::setEdit(int row, int col,int nRow) {

    nRow = nRow;

    QTextEdit* edit = new QTextEdit();

    QString test= ui->tableWidget->item(row,col)->text();

    test = test.replace(";", "\n");

    edit->setText(test);

    ui->tableWidget->setCellWidget(row,col,edit);

   // QRect rect = ui->tableWidget->cellWidget(row,col)->geometry();

   // ui->tableWidget->cellWidget(row,col)->setGeometry(rect.x(),posTop,rect.width(),rect.height());

   // ui->tableWidget->cellWidget(row,col)->setMinimumHeight(20*nRow);
}


produit MainWindow::convert_stock_to_values(QString str_qte, QString str_pU) {
    produit convert;

    QStringList tmp_qte  = str_qte.split(";"),
                tmp_pU = str_pU.split(";");

    int l = tmp_qte.length();


    int *stock_qte, *stock_pU;

    stock_qte = (int*) malloc(l * sizeof(int));
    stock_pU = (int*) malloc(l * sizeof(int));

    for (int i=0;i<l;i++){
        stock_qte[i] = tmp_qte[i].toInt();
        stock_pU[i] = tmp_pU[i].toInt();
    }

    convert.quantite = stock_qte;
    convert.prixUnitaire = stock_pU;

    convert.type = l; // violation du code, désolé

    return convert;
}


void MainWindow::on_cOperation_currentTextChanged(const QString &arg1)
{
    int operation = arg1 == "Entree d'un produit" ? ENTREE : SORTIE;

    // pas de prix si sortie;

    ui->iPU_op->setDisabled(operation);

    ui->iPU_op->setValue(0);
}

void MainWindow::on_actionA_propos_de_l_application_triggered()
{
    QMessageBox::about(this,"A propos de l'application","Une application de comptabilité pour etablir l'inventaire permanent\n\
d'un entreprise afin de facilité leur tâches de gestion\n\
-Developpé par L3-MIA (version: v1.0)");
}

void MainWindow::on_actionQuitter_l_application_triggered()
{
    close();
}

void MainWindow::on_actionR_initialiser_triggered()
{

    close();

    MainWindow* x = new MainWindow(NULL);

    x->show();



}
