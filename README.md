# RTS – Simulation proies / prédateurs

Simulation en C++ d'un écosystème de **chevreuils** (proies) et de **loups** (prédateurs) sur une grille, avec réglages en direct et graphiques intégrés.
Projet du cours **R5.A.12 – Modélisations mathématiques** (BUT Informatique, 3ᵉ année), par **Lucas Bieszczad** et **Lucas Brun**.

Chaque animal est un agent : il se déplace, mange, se reproduit et meurt. Le but est de comparer ce comportement à celui du modèle de **Lotka-Volterra**.

---

## 1. Lancer le programme

**Version compilée (Windows)** : extraire toute l'archive ZIP, puis lancer `RTS.exe`. Garder le dossier `assets` et les `.dll` à côté de l'exécutable.

**Compiler soi-même** : il faut un compilateur C++17, CMake 3.20 ou plus, Ninja et SFML 3 installé avec vcpkg (`vcpkg install sfml`, dans `%USERPROFILE%\vcpkg`).
- Visual Studio : ouvrir le dossier `RTSproject`, choisir `x64 Release`, puis générer
- Terminal développeur Visual Studio :
  ```
  cd RTSproject
  cmake --preset x64-release
  cmake --build out/build/x64-release
  ```
  L'exécutable est dans `RTSproject/out/build/x64-release` : le lancer depuis ce dossier.

## 2. Utilisation

| Commande | Effet |
|---|---|
| `Espace` | avance la simulation (nombre de jours réglable dans la barre latérale) |
| `M` | ouvre / ferme le menu des réglages |
| `A` | animations on / off |
| `G` | grille on / off |
| `Échap` | ferme le menu ou le graphique |

- **Barre latérale** : jour, populations et 4 graphiques (proies, prédateurs, les deux, diagramme de phases)
- **Exporter (CSV)** : enregistre le graphique affiché dans le dossier du programme
- Changer la taille des cases, la quantité d'herbe ou une population initiale **relance la simulation** ; les autres réglages s'appliquent tout de suite
- Au-delà de quelques dizaines de milliers d'animaux : utiliser la version Release et couper les animations

---

## 3. Règles de la simulation

Le monde est un **tore** : un animal qui sort d'un côté revient de l'autre. Chaque jour :

1. **Survie** : un animal meurt si sa satiété est à 0 ou, si l'option est active, de vieillesse
2. **Déplacement** : une case au hasard parmi les 8 voisines, ou sur place
3. **Herbe** : une proie qui a faim mange 1 herbe de sa case
4. Dans chaque case :
   - **combats** : les loups mâles adultes s'affrontent deux par deux, avec une certaine probabilité ; un seul survit
   - **reproduction** : chaque mâle apte est associé à une femelle apte ; âge minimum, délai, satiété et taux de reproduction sont réglables
   - **naissances** : la portée naît dans la case de la mère, après la gestation
   - **chasse** : un loup dont la satiété est sous la moitié mange une proie de sa case, selon son taux de réussite (avant que les proies ne se reproduisent)
5. **Repousse** de l'herbe

---

## 4. Organisation du code

| Fichier (`RTSproject/`) | Rôle |
|---|---|
| `RTSproject.cpp` | `main` : fenêtre, clavier, boucle principale |
| `Variable.hpp` | tous les réglages et leurs valeurs par défaut |
| `Grille` | `CGrille` : déroulement d'un jour, règles et animations |
| `Cellule.hpp` | `CCellule` : herbe et animaux d'une case |
| `Entite` | `CEntite` : classe mère des animaux (position, âge, sexe, satiété, gestation) |
| `Proie`, `Predateur` | `CProie`, `CPredateur` : survie et conditions de reproduction de chaque espèce |
| `UI` | `CInterface` : menu, barre latérale ; `CCurseur`, `CInterrupteur`, `CChampTexte` : réglages |
| `Graphique` | `CGraphique` : courbes, axes et export CSV |
| `fonctions` | tirages aléatoires et loi de mortalité |

Autres dossiers :
- `AlgosRTS/` : résolution numérique des modèles de **Verhulst** et de **Lotka-Volterra** (partie 2 du sujet)
- `Graphes_populations_exos.xlsx` : courbes des exercices
- `Matrice des tâches.xlsx` : répartition des charges (les tâches faites avec une IA y sont indiquées)

## 5. Fonctionnalités et localisation

### Demandées par le sujet (partie 3)
| Fonctionnalité | Où |
|---|---|
| Grille cyclique et déplacements | `CEntite::seDeplacer`, `CGrille::deplacement` |
| Reproduction par rencontre, âge minimum, délai | `CGrille::reproductionProies`, `peutSeReproduire` |
| Combats entre prédateurs | `CGrille::combatPredateurs` |
| Satiété, chasse et mort de faim | `CGrille::predation`, `CProie::seDeplacer`, `CPredateur::seDeplacer` |
| Reproduction selon la satiété | `peutSeReproduire` (`Proie.hpp`, `Predateur.hpp`) |
| Proies seules, prédateurs seuls ou les deux | `CGrille::gameLoop` |
| Export CSV | `CGraphique::exporter` |

### Extensions du sujet (partie 4)
| Extension | Où |
|---|---|
| Courbes de population dans l'interface | `CGraphique::dessiner`, `CInterface::dessinerGraphique` |
| Diagramme de phases dans l'interface | idem (vue `Phases`) |
| Mort de vieillesse | `isDead` (`fonctions.cpp`) |
| Végétation | `CGrille::mettreAJourHerbe`, `CGrille::deplacement` |
| Comportements selon le sexe | `CGrille::combatPredateurs`, `reproductionProies`, `combatEtReproductionPredateurs` |

### Ajouts personnels
| Ajout | Où |
|---|---|
| Gestation et portées de plusieurs petits | `naissanceParGestation…`, `naissanceProie`, `naissancePredateur` |
| Taux de réussite de la chasse | `CGrille::predation` |
| Réglages modifiables en direct | `CInterface` et ses widgets (`UI.cpp`) |
| Animations des événements | `CGrille::afficherAnimations` |

## 6. Méthodes

- **Lotka-Volterra** : `dH/dt = αH − βHC` et `dC/dt = −γC + δHC`. Résolu dans `AlgosRTS` par les schémas d'**Euler explicite et semi-implicite** ; dans la simulation, ces taux ne sont pas imposés, ils résultent des rencontres entre agents
- **Verhulst** : `dP/dt = aP − bP²`, résolu dans `AlgosRTS` par Euler explicite et implicite
- **Mort de vieillesse** : loi de **Gompertz**. La probabilité de mourir un jour donné, `p(âge) = β × exp(α × âge)`, augmente avec l'âge ; un tirage est fait chaque jour pour chaque animal
- **Hasard** : générateur Mersenne Twister (`std::mt19937`), initialisé différemment à chaque lancement
- **Rencontres** : les animaux sont rangés par case à chaque tour, donc seuls ceux d'une même case sont comparés

**Choix différents du sujet** : SFML au lieu de Qt, déplacements en diagonale autorisés, naissances dans la case des parents.

## 7. Limites

- Deux lancements avec les mêmes réglages donnent des courbes différentes (pas de graine réglable)
- Les animaux bougent au hasard : ils ne fuient pas et ne poursuivent pas
- Avec peu d'animaux, le hasard domine et une espèce peut s'éteindre
- Une seule image est affichée par espèce et par case, même s'il y a plusieurs animaux
