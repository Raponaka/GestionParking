# GestionParking

Une petite application Qt/C++ pour gérer l'entrée et la sortie de véhicules dans un parking.  
Elle permet d'enregistrer des plaques, d'affecter automatiquement une place libre, d'afficher l'état du parking et de calculer le montant à payer à la sortie en fonction d'un tarif horaire.



## Fonctionnalités principales

- Enregistrement automatique d'une place libre lors de l'entrée d'un véhicule.
- Validation du format des plaques (format malgache attendu).
- Affichage en temps réel des places occupées et du nombre de places disponibles.
- Calcul du temps de stationnement et du montant à payer (tarif horaire configurable).
- Arrondi du montant au supérieur aux 100 Ariary les plus proches (ex : 1250 → 1300).



## Prérequis

- Qt 5.x ou Qt 6.x (avec les modules Qt Widgets)
- qmake (fourni par Qt) ou l'IDE Qt Creator
- Compilateur C++ compatible C++11 (g++, clang, MSVC)
- Système d'exploitation : Linux, macOS ou Windows



## Structure du projet (fichiers importants)

- `GestionParking.pro` — Projet Qt (.pro) pour qmake / Qt Creator  
- `mainwindow.ui` — Interface graphique (Qt Designer)
- `mainwindow.h` / `mainwindow.cpp` — Logique de l'interface utilisateur, événements boutons
- `gestionnaireparking.h` / `gestionnaireparking.cpp` — Logique métier (gestion des places, tarifs, calculs)
- `main.cpp` — Point d'entrée de l'application
- `README.md` — (vous lisez ce fichier)


## Compilation et exécution

Vous pouvez ouvrir `GestionParking.pro` dans Qt Creator et utiliser l'interface graphique pour builder et exécuter l'application (recommandé).

Ou en ligne de commande :

Linux / macOS (avec qmake et make) :
```bash
cd /chemin/vers/GestionParking
qmake
make
./GestionParking    # ou ./GestionParking.app selon la plateforme


Windows (MinGW) :
```bash
cd \chemin\vers\GestionParking
qmake
mingw32-make
GestionParking.exe
```

Windows (MSVC) :
- Ouvrir le projet dans Qt Creator et builder avec le kit MSVC, ou
- Utiliser `qmake` puis `nmake` si configuré.



## Utilisation

1. Lancez l'application.
2. Dans le champ "Voiture entrée :", saisissez la plaque d'immatriculation (elle sera normalisée en majuscules).
3. Cliquez sur **"Entrée véhicule"** pour enregistrer l'arrivée :
   - Si la plaque respecte le format attendu et qu'il y a une place disponible, le véhicule est ajouté.
   - Si la plaque existe déjà dans le parking, l'entrée est refusée.
   - Si le parking est plein, vous êtes averti.
4. Pour sortir un véhicule, saisissez sa plaque et cliquez sur **"Sortie véhicule"** :
   - L'application calcule la durée (heures + minutes) et le montant à payer.
   - La place est libérée et la table est mise à jour.
5. La table affiche : numéro de place, plaque et heure d'entrée. Le label en haut montre le nombre de places disponibles.



## Format des plaques (validation)

L'application utilise une expression régulière pour valider les plaques (adaptée aux formats malgaches définis par l'auteur) :  
Exemple de formats acceptés : `1234 TAA`, `0000 WB`, `4321 WWT` (voir implémentation pour la regex exacte).

Si le format ne correspond pas, l'entrée est refusée et un message d'erreur s'affiche.


## Tarification et arrondi

- Tarif par défaut : 1000 Ar / heure (défini dans `gestionnaireparking.h` : `TARIF_AR_PAR_HEURE`).
- Calcul :
  - Durée mesurée en minutes entre l'heure d'entrée et l'heure de sortie.
  - Conversion en heures réelles (minutes / 60) puis multiplication par le tarif.
  - Si le montant brut > 0, on arrondit au supérieur aux 100 Ar les plus proches avec `ceil(montantBrut / 100.0) * 100.0`.
    - Exemple : 1250 Ar → 1300 Ar.
  - Si montant brut = 0 (durée nulle), montant = 0 Ar.

Remarque : le tarif est défini comme une constante membre dans `gestionnaireparking.h`. Vous pouvez modifier cette valeur et recompiler pour changer le tarif par défaut.



## Configurations courantes

- Changer la capacité du parking : dans `mainwindow.cpp`, le gestionnaire est instancié via `new GestionnaireParking(20, this);`. Modifiez `20` par la capacité souhaitée.
- Changer le tarif horaire : modifier `TARIF_AR_PAR_HEURE` dans `gestionnaireparking.h` puis recompiler.



## Améliorations possibles / Limitations connues

- TARIF_AR_PAR_HEURE est une constante d'instance (non statique). Si vous préférez la définir globalement, le rendre `static const` ou configurer via fichier de config serait préférable.
- Pas de persistance : les données sont en mémoire et perdues à la fermeture. Ajouter sauvegarde (fichier JSON/SQLite) serait une amélioration utile.
- Pas d'internationalisation (i18n) ni d'option de configuration runtime (tout se fait via recompilation pour les valeurs par défaut).
- Validation des plaques possible à enrichir selon les règles officielles.
- Pas de tests unitaires fournis.
- Interface simple — possibilité d'améliorer l'ergonomie et les retours utilisateur.


## Dépannage

- qmake introuvable / commande non reconnue : assurez-vous que le dossier `bin` de Qt est dans votre PATH ou utilisez Qt Creator.
- Erreurs de compilation liées à Qt Widgets : vérifiez que vous avez bien installé les modules Widgets et que `QT += widgets` est présent dans le `.pro` (il l'est).
- Application qui ne démarre pas ou crash : lancez depuis un terminal pour voir les messages de debug ou utilisez Qt Creator pour exécuter en mode débogage.


## Contribution

Les contributions sont les bienvenues : bugs, suggestions, améliorations UI, persistance, tests, packaging.  
Procédure recommandée :
1. Fork du dépôt.
2. Créer une branche descriptive (`feature/ajout-persistence`).
3. Ouvrir une Pull Request avec description des changements.



## Contact

Auteur : Andy69-spec  
Dépôt : [GestionParking](https://github.com/Andy69-spec/GestionParking)



## Capture d'écran de l'interface

![Interface Gestion Parking](screenshot1.png)
![Interface Gestion Parking](screenshot2.png)|



