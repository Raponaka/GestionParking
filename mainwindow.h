#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidgetItem> // Pour gérer les cases du parking
#include <QIcon>           // Pour afficher les images de voitures
#include "gestionnaireparking.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

/**
 * @brief Classe représentant la fenêtre principale de l'application.
 * Elle fait le pont entre l'utilisateur (IHM) et le GestionnaireParking (Logique).
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // Constructeur et destructeur standards
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    /**
     * @brief Slot déclenché lors du clic sur le bouton d'entrée.
     */
    void on_pushButton_entree_clicked();

    /**
     * @brief Slot déclenché lors du clic sur le bouton de sortie.
     */
    void on_pushButton_sortie_clicked();

private:
    // Pointeur vers l'interface graphique
    Ui::MainWindow *ui;

    // Instance de la logique métier
    GestionnaireParking *m_gestionnaireParking;

    /**
     * @brief Met à jour les textes et les compteurs (Tableau de droite).
     */
    void mettreAJourAffichageEtat();

    /**
     * @brief NOUVEAU : Dessine les voitures dans la grille (Vue de gauche).
     * C'est ici qu'on gère le côté "visuel" avec les voitures.
     */
    void rafraichirVueParking();
};

#endif // MAINWINDOW_H
