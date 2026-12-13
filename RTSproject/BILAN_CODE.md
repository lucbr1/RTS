# Bilan du code – RTS proies / prédateurs

> Ce qu'il reste à faire. Numéros de ligne = état actuel des fichiers.
>
> Choix gardés : reproduction **par rencontre** (avec une probabilité par couple) et déplacement d'une case **diagonales comprises / sur place possible**.

---

## 1. Pour le rendu – avant le **30 janvier 2027**

Tout doit être dans une branche nommée **`release`** du dépôt.

- [ ] **Plaquette d'une page ou diaporama** (10 points) : cas d'usage, limites, ce qui rend l'outil différent ➜ l'escargot, les réglages en direct et les extensions (§5 du README) font de bons exemples
- [x] **Documentation technique** (5 points) : `README.md` – à relire et à garder à jour
- [ ] **Matrice des charges** : elle s'arrête au 27/11 ; ajouter les séances suivantes (gestation, réussite de chasse, UI…), en indiquant « IA » pour les tâches faites avec une IA
- [ ] **Archive ZIP** de la version Release, à tester sur un PC sans Visual Studio. Y mettre :
  - `RTS.exe`, le dossier `assets` et toutes les `.dll` de `out/build/x64-release`
  - `MSVCP140.dll`, `VCRUNTIME140.dll` et `VCRUNTIME140_1.dll` : **elles ne sont pas copiées par la compilation**, et sans elles le programme ne démarre pas sur un PC sans outils de dev
- [ ] **Nettoyer le code source** dans `release` :
  - code commenté dans `LotkaVolterra.cpp:47` et `Verhulst.cpp:29` ➜ choisir la méthode avec une variable plutôt qu'en commentant une ligne
  - `arial.ttf` à la racine : en double, seul celui de `RTSproject/assets` sert
  - section `//Commun` vide (`Variable.hpp:14`)
  - ce fichier `BILAN_CODE.md`, qui est une note de travail

---

## 2. À corriger

- **Faim des proies** : `Grille.cpp:371` compare la satiété à `seuilSatieteReproductionH`, qui est le réglage « Repro. si satiété > ». Ce réglage change donc quand les proies mangent, **même quand son interrupteur est éteint** ➜ utiliser `tempsMortDeFaimH / 2`, comme pour les loups (`:558`). Avec les valeurs par défaut, le résultat est le même (seuil de 2)
- `naissanceParGestationPredateur` dans `gameLoopPredateur` (`Grille.cpp:459`) ne sert à rien : sans proies, les loups ne s'accouplent jamais, donc aucune gestation
- ⚠ Ninja ne recompile pas toujours les `.cpp` quand un `.hpp` change ➜ **Générer ▸ Tout regénérer** après une modif d'en-tête (c'est le cas ici : `UI.hpp` a changé)

---

## 3. Ce que tu peux encore ajouter / améliorer

### Pour la simulation
- [ ] **déplacements guidés** : loups vers une case voisine avec une proie, proies vers l'herbe (ou fuite devant un loup)
- [ ] **âges de départ aléatoires** : tous les animaux démarrent à l'âge minimum de reproduction (`Grille.cpp:71` et `:80`) ➜ première vague de naissances synchronisée
- [ ] saison de reproduction (naissances limitées à une partie de l'année)

### Pour l'utilisation
- [ ] **graine aléatoire réglable** (`fonctions.cpp:7`) : même graine = même simulation ➜ pratique pour montrer un résultat précis à l'oral
- [ ] **boutons de préréglages** (ex. « Escargot », « Extinction ») ou sauvegarde / chargement des réglages dans un fichier

---

## 4. Diagramme de phases en « escargot » (spirale) – ⏳ recherche en cours

Les valeurs par défaut actuelles ne donnent plus une belle spirale depuis les changements sur la faim des proies et les combats entre adultes. Nouveau réglage à venir.

---

## 5. Ordre conseillé
1. Faim des proies (§2, une ligne)
2. Graine aléatoire + préréglage « Escargot »
3. Plaquette ou diaporama, et inscription en amphi
4. Branche `release` : nettoyage, matrice, ZIP testé sur un autre PC
