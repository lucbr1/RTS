# Bilan du code – RTS proies / prédateurs

> Ce qu'il reste à faire. Numéros de ligne = état actuel des fichiers.
>
> Choix gardés : reproduction **par rencontre** (avec une probabilité par couple) et déplacement d'une case **diagonales comprises / sur place possible**.

---

## 1. Ce qu'il reste du TP (partie 3)

### 3.6 (3) – Combat **ou** reproduction
- [ ] actuellement : combat des mâles (probabilité `probaCombat`, si `seBatteC`) **puis** reproduction (`combatEtReproductionPredateurs`, `Grille.cpp:485`)
- [ ] TP : tirage au sort ➜ (1) combat **ou** (2) reproduction

### Extensions (partie 4)
- [x] courbes de population, diagramme de phases et export CSV
- [x] mort de vieillesse (loi de Gompertz, `isDead` dans `fonctions.cpp`)
- [x] végétation (herbe)

---

## 2. Diagramme de phases en « escargot » (spirale) – pas encore trouvé
Recherche réduite (~350 réglages au hasard, 1000 jours, cases de 20 à 50 px, jusqu'à 3000 proies) avec le code actuel :
- **pas de spirale nette**
- meilleure découverte : **coexistence stable sur 1000 jours** (la trajectoire se pose vers 3200 proies / 180 loups et tremble autour)
  - cases 20 px — proies 2000, repro 50 %, délai 10 j, satiété > 2, mort de faim 20 j, vieillesse off
  - prédateurs 200, repro 20 %, délai 20 j, satiété > 20, mort de faim 30 j, vieillesse off, combats 20 %
  - herbe 1 par case, repousse 10 j
- piste : une spirale amortie devrait apparaître en partant **loin** de ce point d'équilibre (ex. peu de loups au départ) ➜ à tester

---

## 3. Divers
- seuil de faim des prédateurs `tempsMortDeFaimC / 2` (`Grille.cpp:523`) ➜ éventuellement une variable dans `Variable.hpp`
- « Repro. si satiété > » peut dépasser « Mort de faim après » (satiété max) ➜ plus aucune reproduction ; limiter le curseur au max de satiété
- si `spawnH` et `spawnC` sont tous les deux sur off ➜ `gameLoop()` ne fait rien, mais le jour avance quand même

---

## 4. Ordre conseillé
1. Combat **ou** reproduction (3.6 (3))
2. Escargot : partir loin de l'équilibre trouvé (§2)
