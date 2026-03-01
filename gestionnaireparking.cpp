#include "gestionnaireparking.h"
#include <QDateTime>
#include <QMapIterator>
#include <QList>
#include <QtGlobal>
#include <cmath> // Pour la fonction ceil (arrondi au supérieur)

/**
 * Constructeur de la classe GestionnaireParking.
 * Initialise la capacité et s'assure qu'elle est valide.
 */
GestionnaireParking::GestionnaireParking(int capacite, QObject *parent)
    : QObject(parent), m_capacite(capacite)
{
    // Sécurité : si la capacité est nulle ou négative, on fixe une valeur par défaut de 10
    if (m_capacite < 1) m_capacite = 10;
}

/**
 * Parcourt les places de 1 à m_capacite pour trouver le premier numéro disponible.
 * Retourne -1 si le parking est plein.
 */
int GestionnaireParking::trouverPlaceLibre()
{
    for (int i = 1; i <= m_capacite; ++i) {
        // Si le dictionnaire des places occupées ne contient pas cet index, la place est libre
        if (!m_placesOccupees.contains(i)) {
            return i;
        }
    }
    return -1;
}

/**
 * Gère l'entrée d'un nouveau véhicule dans le parking.
 */
bool GestionnaireParking::enregistrerEntree(const QString& plaqueImmatriculation)
{
    // 1. Vérifier si le véhicule est déjà présent dans le parking
    for (const DetailsPlace& details : m_placesOccupees.values()) {
        if (details.plaqueImmatriculation == plaqueImmatriculation) {
            return false; // Véhicule déjà enregistré
        }
    }

    // 2. Chercher une place disponible
    int numeroPlaceLibre = trouverPlaceLibre();

    // 3. Si une place est trouvée, on enregistre les informations
    if (numeroPlaceLibre != -1) {
        DetailsPlace details;
        details.plaqueImmatriculation = plaqueImmatriculation;
        details.heureEntree = QDateTime::currentDateTime(); // Enregistre l'heure actuelle

        m_placesOccupees[numeroPlaceLibre] = details;
        return true;
    }

    return false; // Parking complet
}

/**
 * Gère la sortie d'un véhicule, calcule la durée du séjour et le montant dû.
 */
bool GestionnaireParking::enregistrerSortie(const QString& plaqueImmatriculation,
                                            qint64& dureeMinutes,
                                            double& montantAPayer)
{
    // Création d'un itérateur pour parcourir la Map des places occupées
    QMapIterator<int, DetailsPlace> iterateur(m_placesOccupees);

    while (iterateur.hasNext()) {
        iterateur.next();

        // Si on trouve la plaque correspondante
        if (iterateur.value().plaqueImmatriculation == plaqueImmatriculation) {

            QDateTime heureSortie = QDateTime::currentDateTime();
            QDateTime heureEntree = iterateur.value().heureEntree;

            // Calcul de la durée en millisecondes puis conversion en minutes
            qint64 msEcoulees = heureEntree.msecsTo(heureSortie);
            dureeMinutes = msEcoulees / (1000 * 60);

            // Calcul du montant basé sur le tarif horaire
            double dureeHeures = dureeMinutes / 60.0;
            double montantBrut = dureeHeures * TARIF_AR_PAR_HEURE;

            if (montantBrut > 0) {
                /* * Logique d'arrondi :
                 * On divise par 100, on arrondit à l'entier supérieur avec ceil(),
                 * puis on remultiplie par 100.
                 * Exemple : 1250 Ar devient 1300 Ar.
                 */
                montantAPayer = std::ceil(montantBrut / 100.0) * 100.0;
            } else {
                montantAPayer = 0.0;
            }

            // Libérer la place dans la Map
            m_placesOccupees.remove(iterateur.key());
            return true;
        }
    }

    return false; // Véhicule non trouvé
}
