#ifndef GESTIONNAIREPARKING_H
#define GESTIONNAIREPARKING_H

#include <QObject>
#include <QMap>
#include <QString>
#include <QDateTime>

/**
 * @brief Structure stockant les informations d'un véhicule garé.
 */
struct DetailsPlace {
    QString plaqueImmatriculation; // Numéro d'immatriculation du véhicule
    QDateTime heureEntree;        // Date et heure précises de l'entrée
};

/**
 * @brief Classe gérant la logique métier du parking (entrées, sorties, tarifs).
 */
class GestionnaireParking : public QObject
{
    Q_OBJECT
public:
    // Constructeur : définit la taille du parking
    explicit GestionnaireParking(int capacite, QObject *parent = nullptr);

    // Enregistre un véhicule : retourne vrai si succès, faux si plein ou déjà présent
    bool enregistrerEntree(const QString& plaqueImmatriculation);

    // Calcule la durée, le prix et libère la place
    bool enregistrerSortie(const QString& plaqueImmatriculation, qint64& dureeMinutes, double& montantAPayer);

    // --- Accesseurs (Getters) ---
    int getCapacite() const { return m_capacite; }
    int getNombreOccupes() const { return m_placesOccupees.size(); }
    int getNombreDisponibles() const { return m_capacite - m_placesOccupees.size(); }

    // Retourne la liste complète des places occupées pour l'affichage
    QMap<int, DetailsPlace> getPlacesOccupees() const { return m_placesOccupees; }

    // Constante de tarification (ex: 1000 Ariary par heure)
    const double TARIF_AR_PAR_HEURE = 1000;

private:
    int m_capacite; // Nombre total de places maximum

    /**
     * @brief Conteneur associatif liant un numéro de place (int) aux détails du véhicule.
     * Le QMap est idéal car il garde les numéros de places triés.
     */
    QMap<int, DetailsPlace> m_placesOccupees;

    // Méthode interne pour chercher le premier numéro de place vide
    int trouverPlaceLibre();
};

#endif // GESTIONNAIREPARKING_H
