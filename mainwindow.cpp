#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QRegularExpression>
#include <QDebug>
#include <QAbstractItemView>
#include <QHeaderView>
#include <QFile>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // --- DESIGN CSS ---
    this->setStyleSheet(
        "QTableWidget#tableWidget_parking {"
        "    background-color: #ecf0f1;"
        "    gridline-color: #bdc3c7;"
        "    border: 2px solid #34495e;"
        "    border-radius: 10px;"
        "}"
        "QTableWidget::item {"
        "    border-right: 2px solid white;"
        "    border-bottom: 2px solid white;"
        "}"
        "QPushButton {"
        "    background-color: #2ecc71;"
        "    color: white;"
        "    border-radius: 5px;"
        "    padding: 8px;"
        "    font-weight: bold;"
        "}"
        "QPushButton#pushButton_sortie {"
        "    background-color: #e74c3c;"
        "}"
    );

    m_gestionnaireParking = new GestionnaireParking(20, this);

    ui->tableWidget_etat->setColumnCount(3);
    ui->tableWidget_etat->setHorizontalHeaderLabels({"Place N°", "Plaque", "Heure d'Entrée"});
    ui->tableWidget_etat->horizontalHeader()->setStretchLastSection(true);

    const int nbColonnes = 5;
    int capacite = m_gestionnaireParking->getCapacite();
    int nbLignes = (capacite + nbColonnes - 1) / nbColonnes;

    ui->tableWidget_parking->setRowCount(nbLignes);
    ui->tableWidget_parking->setColumnCount(nbColonnes);

    ui->tableWidget_parking->horizontalHeader()->setVisible(false);
    ui->tableWidget_parking->verticalHeader()->setVisible(false);
    ui->tableWidget_parking->horizontalHeader()->setDefaultSectionSize(110);
    ui->tableWidget_parking->verticalHeader()->setDefaultSectionSize(130);

    // Taille augmentée pour une meilleure visibilité des icônes
    ui->tableWidget_parking->setIconSize(QSize(95, 95));

    ui->tableWidget_parking->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget_parking->setSelectionMode(QAbstractItemView::NoSelection);
    ui->tableWidget_parking->setFocusPolicy(Qt::NoFocus);

    mettreAJourAffichageEtat();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_entree_clicked()
{
    QString plaque = ui->lineEdit_plaque->text().trimmed().toUpper();

    if (plaque.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez entrer une plaque d'immatriculation.");
        return;
    }

    QRegularExpression regex("^\\d{4}\\s(T[ABC][A-Z]|[DFAM][A-Z]|WWT)$");

    if (!regex.match(plaque).hasMatch()) {
        QMessageBox::critical(this, "Format Incorrect",
                             "Format requis : '0000 T[ABC]*', '0000 [DFAM]*', ou '0000 WWT'.");
        return;
    }

    if (m_gestionnaireParking->enregistrerEntree(plaque)) {
        ui->lineEdit_plaque->clear();
    } else {
        if (m_gestionnaireParking->getNombreDisponibles() == 0) {
             QMessageBox::critical(this, "Complet", "Le parking est plein !");
        } else {
             QMessageBox::warning(this, "Doublon", QString("Le véhicule %1 est déjà stationné.").arg(plaque));
        }
    }
    mettreAJourAffichageEtat();
}

void MainWindow::on_pushButton_sortie_clicked()
{
    QString plaque = ui->lineEdit_plaque->text().trimmed().toUpper();

    if (plaque.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez entrer la plaque du véhicule sortant.");
        return;
    }

    qint64 dureeMinutes = 0;
    double montantAPayer = 0.0;

    if (m_gestionnaireParking->enregistrerSortie(plaque, dureeMinutes, montantAPayer)) {
        QString message = QString("--- REÇU DE SORTIE ---\n\n"
                                  "Plaque : %1\n"
                                  "Temps passé : %2h %3m\n"
                                  "Total à payer : %4 Ar")
                                  .arg(plaque)
                                  .arg(dureeMinutes / 60)
                                  .arg(dureeMinutes % 60)
                                  .arg(static_cast<int>(montantAPayer));

        QMessageBox::information(this, "Paiement validé", message);
        ui->lineEdit_plaque->clear();
    } else {
        QMessageBox::warning(this, "Inconnu", "Ce véhicule n'est pas dans le parking.");
    }

    mettreAJourAffichageEtat();
}

void MainWindow::mettreAJourAffichageEtat()
{
    int disponibles = m_gestionnaireParking->getNombreDisponibles();
    int total = m_gestionnaireParking->getCapacite();
    ui->label_placesLibres->setText(QString("Places Disponibles : <b>%1</b> / %2").arg(disponibles).arg(total));

    QMap<int, DetailsPlace> places = m_gestionnaireParking->getPlacesOccupees();
    ui->tableWidget_etat->setRowCount(places.size());

    int ligne = 0;
    QMapIterator<int, DetailsPlace> it(places);
    while (it.hasNext()) {
        it.next();
        ui->tableWidget_etat->setItem(ligne, 0, new QTableWidgetItem(QString::number(it.key())));
        ui->tableWidget_etat->setItem(ligne, 1, new QTableWidgetItem(it.value().plaqueImmatriculation));
        ui->tableWidget_etat->setItem(ligne, 2, new QTableWidgetItem(it.value().heureEntree.toString("dd/MM/yyyy hh:mm")));
        ligne++;
    }

    rafraichirVueParking();
}

/**
 * @brief Gère l'affichage visuel des voitures (Rouge, Vert, Bleu) dans la grille.
 * La voiture bleue utilise désormais une image verticale standardisée.
 */
void MainWindow::rafraichirVueParking()
{
    const int nbColonnes = 5;
    int capaciteParking = m_gestionnaireParking->getCapacite();
    QMap<int, DetailsPlace> placesOccupees = m_gestionnaireParking->getPlacesOccupees();

    ui->tableWidget_parking->clearContents();

    for (int numeroPlace = 1; numeroPlace <= capaciteParking; ++numeroPlace) {
        int row = (numeroPlace - 1) / nbColonnes;
        int col = (numeroPlace - 1) % nbColonnes;

        QTableWidgetItem *item = new QTableWidgetItem();
        item->setTextAlignment(Qt::AlignCenter);

        if (placesOccupees.contains(numeroPlace)) {
            // --- LOGIQUE DE COULEUR CYCLIQUE ---
            // L'opérateur modulo garantit que la couleur d'une place est fixe.
            int cycle = (numeroPlace - 1) % 3;
            QString cheminIcone;

            // Utilisation des chemins de ressources compilés.
            if (cycle == 0)
                cheminIcone = "D:/Rafianarana/Qt/GestionParking/images/red.jpg";   // Place 1, 4, 7...
            else if (cycle == 1)
                cheminIcone = "D:/Rafianarana/Qt/GestionParking/images/vert.png";  // Place 2, 5, 8...
            else
                cheminIcone = "D:/Rafianarana/Qt/GestionParking/images/blue.jpg"; // Place 3, 6, 9...

            // Vérification Debug
            if(!QFile::exists(cheminIcone)) {
                qDebug() << "ALERTE : Image introuvable dans les ressources :" << cheminIcone;
            }

            item->setIcon(QIcon(cheminIcone));
            item->setText(placesOccupees[numeroPlace].plaqueImmatriculation);
            item->setForeground(QBrush(Qt::black));
            item->setFont(QFont("Arial", 8, QFont::Bold));
        } else {
            // --- PLACE LIBRE ---
            item->setText(QString("LIBRE\n(Place %1)").arg(numeroPlace));
            item->setForeground(QBrush(Qt::darkGreen));
        }

        ui->tableWidget_parking->setItem(row, col, item);
    }
}
