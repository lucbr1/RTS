# Bilan du code – RTS proies / prédateurs

> Ce qu'il reste à faire. Numéros de ligne = état actuel des fichiers.
>
> Choix gardés : reproduction **par rencontre** (avec une probabilité par couple) et déplacement d'une case **diagonales comprises / sur place possible**.

---

## 1. Ce qu'il reste du TP (partie 3)

### Extensions (partie 4)
- [ ] gestation : naissance N jours après l'accouplement (un délai favorise les cycles)
- [ ] chasse qui peut rater (probabilité de réussite)
- [ ] déplacements guidés (loups vers les proies, proies vers l'herbe)

---

## 2. Diagramme de phases en « escargot » (spirale) – ⚠️ à réajuster
> Réglages trouvés **avant** l'ajout du sexe chez les proies. Retestés avec le code actuel (6 × 2000 jours) : les deux espèces survivent toujours (~3650 proies / ~355 loups), cycles d'environ 175 jours dans 4 essais sur 6, mais **moins nets** qu'avec l'ancien code.
> Depuis les duels, « Combats 20 % » veut dire « 20 % de chances que deux mâles s'affrontent » (avant : 20 % de mort par mâle) ; avec ces réglages, les loups s'éteignent parfois (6 simulations sur 60 en 1000 jours).
> À faire : rechercher de nouveaux réglages.

Recherche : 2500 réglages au hasard puis 600 variantes des meilleurs (chacune répétée 3 fois), 2000 jours.
Résultat (ancien code) : spirale amortie autour de ~3700 proies / ~450 loups, cycles d'environ 120 jours, ~10 tours en 2000 jours, les deux espèces toujours vivantes (sur les 3 répétitions).

| Réglage | Proies | Prédateurs |
|---|---|---|
| Population initiale | 3000 | 400 |
| Taux de reproduction | 30 % | 75 % |
| Âge min. reproduction | 30 j | 20 j |
| Petits par portée | 3 à 6 | 4 à 8 |
| Délai de reproduction | off | 10 j |
| Repro. si satiété > | off | off |
| Mort de faim après | 5 j | 5 j |
| Mort de vieillesse | on | off |
| Combats | — | 20 % |

Général : cases **25 px** — Herbe : **2** par case, repousse **1 j**.
- ce qui a fait la différence par rapport aux anciens tests : les **portées** de plusieurs petits et la **satiété de départ aléatoire**
- le tracé reste un peu bruité (hasard des rencontres) ; des cases plus petites (plus d'entités) devraient le lisser

---

## 3. Divers
- seuil de faim des prédateurs `tempsMortDeFaimC / 2` (`Grille.cpp:541`) ➜ éventuellement une variable dans `Variable.hpp`
- « Repro. si satiété > » peut dépasser « Mort de faim après » (satiété max) ➜ plus aucune reproduction ; limiter le curseur au max de satiété
- si `spawnH` et `spawnC` sont tous les deux sur off ➜ `gameLoop()` ne fait rien, mais le jour avance quand même

---

## 4. Ordre conseillé
1. Retrouver des réglages pour l'escargot (§2)
2. Extensions restantes (gestation, chasse qui peut rater, déplacements guidés)
