# Bilan du code – RTS proies / prédateurs

> Ce qu'il reste à faire. Numéros de ligne = état actuel des fichiers.
>
> Choix gardés : reproduction **par rencontre** (avec une probabilité par couple) et déplacement d'une case **diagonales comprises / sur place possible**.

---

## 1. Ce que tu peux encore ajouter / améliorer

### Pour la simulation
- [ ] **déplacements guidés** : loups vers une case voisine avec une proie, proies vers l'herbe (ou fuite devant un loup)
- [ ] **âges de départ aléatoires** : tous les animaux démarrent à l'âge minimum de reproduction (`Grille.cpp:71` et `:80`) ➜ première vague de naissances synchronisée
- [ ] **les proies ne mangent que si elles ont faim** : elles consomment l'herbe même avec la satiété au max (`Grille.cpp:371`)
- [ ] **combats entre adultes seulement** : un louveteau qui vient de naître peut mourir en duel (`combatPredateurs`, `Grille.cpp:466`)
- [ ] saison de reproduction (naissances limitées à une partie de l'année)

### Pour l'utilisation
- [ ] **graine aléatoire réglable** (`fonctions.cpp:7`) : même graine = même simulation ➜ pratique pour montrer un résultat précis à l'oral
- [ ] **boutons de préréglages** (ex. « Escargot », « Extinction ») ou sauvegarde / chargement des réglages dans un fichier
- [ ] `README.md` presque vide : expliquer comment compiler, les touches et les règles de la simulation

---

## 2. Diagramme de phases en « escargot » (spirale) – ✅ trouvé

Réglages trouvés avec le code actuel (sexe, gestation, duels, réussite de chasse).

| Réglage | Proies | Prédateurs |
|---|---|---|
| Population initiale | 19440 | 3170 |
| Taux de reproduction | 47 % | 91 % |
| Âge min. reproduction | 0 j | 24 j |
| Petits par portée | 3 à 6 | 5 à 6 |
| Délai de reproduction | 1 j | 40 j |
| Repro. si satiété > | off | off |
| Temps de gestation | 4 j | 3 j |
| Mort de faim après | 4 j | 4 j |
| Mort de vieillesse | on | off |
| Réussite de la chasse | — | 100 % |
| Proba. de combat | — | 44 % |

Général : cases **10 px** — Herbe : **3** par case, repousse **1 j**.

- **Résultat** : 3 à 4 boucles nettes qui se resserrent autour de ~47 000 proies / ~14 400 loups, un tour tous les ~125 jours ; ensuite le hasard prend le dessus et la courbe tourne au centre
- **Fiabilité** : les deux espèces vivantes dans 24 essais sur 24 (1500 jours)
- **S'arrêter vers 500-600 jours** : la spirale est alors la plus lisible
- **Lancer en Release**, animations coupées (touche A), « Jours par Espace » élevé : il y a jusqu'à ~110 000 animaux
- **Population de départ à respecter** : avec trop de loups au départ (18 000 ou plus), les proies s'effondrent et il n'y a plus de spirale
- Si c'est trop lent : cases **15 px** avec 8590 proies / 1400 loups ➜ même forme, mais moins de boucles et plus de bruit

Pourquoi ça marche : plus il y a de cases, plus il y a d'animaux, et moins le hasard se voit. Le long délai de reproduction des loups (40 j) retarde leur réaction, ce qui aide sans doute la courbe à tourner (pas testé séparément).

---

## 3. À corriger

- « Mort de faim après » = **1 j** pour les prédateurs ➜ `tempsMortDeFaimC / 2` vaut 0 (`Grille.cpp:558`) : ils ne chassent jamais et meurent tous ; minimum du curseur à mettre à 2
- « Repro. si satiété > » peut dépasser « Mort de faim après » (satiété max) ➜ plus aucune reproduction ; limiter le curseur au max de satiété
- `naissanceParGestationPredateur` dans `gameLoopPredateur` (`Grille.cpp:459`) ne sert à rien : sans proies, les loups ne s'accouplent jamais, donc aucune gestation
- ⚠ Ninja ne recompile pas toujours les `.cpp` quand un `.hpp` change ➜ **Générer ▸ Tout regénérer** après une modif d'en-tête

---

## 4. Ordre conseillé
1. Les deux limites de curseur du §3 (rapide)
2. Graine aléatoire + préréglage « Escargot » (valeurs du §2)
3. Déplacements guidés
