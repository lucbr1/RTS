#pragma once
#include <SFML/Graphics.hpp>

inline unsigned int t = 1; // nombre de jours simulés par appui sur Espace
inline unsigned int windowWidth = 1600;
inline unsigned int windowHeight = 900;
inline unsigned int placeBoutton = 150; // largeur de la barre latérale

//Grille
inline unsigned int cellSize = 10; // taille d'une case en pixels (modifiable dans le menu)
inline bool afficherGrille = true;
inline sf::Color gridColor = sf::Color(255, 255, 255);

//Commun


//Proies
inline bool spawnH = true;
inline unsigned int popInitialeH = 19440;
inline double tauxReproductionH = 0.73;
inline unsigned int ageMinReproductionH = 0;
inline bool mortNaturelleH = true; // mort de vieillesse (loi de Gompertz, voir isDead)
inline bool estCeQueTempsAvantReproductionH = true;
inline unsigned int tempsAvantReproductionH = 1;
inline bool meurtDeFaimH = true;
inline unsigned int tempsMortDeFaimH = 4; // jours sans manger avant de mourir
inline bool reproductionEnFonctionDeLaSatieteH = false; // les proies se reproduisent en fonction de leur satiété
inline double seuilSatieteReproductionH = 2; // seuil de satiété pour la reproduction (0 à satiete)
inline double mortaliteInitialeH = 0.0005; // probabilité qu'une proie meure dès le début de la simulation (0 à 1)
inline double coefficientRisqueMortH = 0.00082; // coefficient de risque de mortalité (0 à 1) naturelle (vieillesse)
inline unsigned int tempsGestationH = 4; // jours de gestation


inline unsigned int naissanceMinH = 3; // nombre minimum de faons par naissance
inline unsigned int naissanceMaxH = 6; // nombre maximum de faons par naissance

//Prédateurs
inline bool spawnC = true;
inline unsigned int popInitialeC = 2590;
inline double tauxReproductionC = 0.95;
inline unsigned int ageMinReproductionC = 24;
inline bool mortNaturelleC = false; // mort de vieillesse (loi de Gompertz, voir isDead)
inline bool estCeQueTempsAvantReproductionC = true;
inline unsigned int tempsAvantReproductionC = 40; // jours
inline bool meurtDeFaimC = true;
inline unsigned int tempsMortDeFaimC = 4; // jours sans manger avant de mourir
inline bool seBatteC = true;
inline double probaCombat = 0.44; // probabilité que deux mâles de la même cellule s'affrontent (un seul survit)
inline bool reproductionEnFonctionDeLaSatieteC = false; // les predateurs se reproduisent en fonction de leur satiété
inline double seuilSatieteReproductionC = 20; // seuil de satiété pour la reproduction (0 à satiete)
inline double mortaliteInitialeC = 0.0003; // probabilité qu'un prédateur meure dès le début de la simulation (0 à 1)
inline double coefficientRisqueMortC = 0.00118; // coefficient de risque de mortalité (0 à 1) naturelle (vieillesse)
inline double probaChasseReussite = 0.94; // probabilité qu'un prédateur affamé attrape une proie (0 à 1)
inline unsigned int tempsGestationC = 0; // jours de gestation

inline unsigned int naissanceMinC = 5; // nombre minimum de louveteaux par naissance
inline unsigned int naissanceMaxC = 6; // nombre maximum de louveteaux par naissance

//Cellules
inline unsigned int quantiteMaxHerbe = 1; // quantité maximale d'herbe dans une cellule
inline unsigned int tempsAvantReapparitionHerbe = 2; // jours avant que l'herbe ne repousse

//Animations
inline float dureeAnimation = 1.5f; // secondes
inline float tailleAnimation = 40.f; // taille minimale en pixels (les cellules peuvent être petites)
inline bool playAnimations = false;

enum TypeAnimation
{
	MortDeFaimProie,
	MortDeFaimPredateur,
	MortNaturelleProie,
	MortNaturellePredateur,
	CombatPredateur,    // loup tué par un autre loup
	ProieMangee,        // chevreuil mangé par un loup
	NaissanceProie,     // naissance d'un faon
	NaissancePredateur  // naissance d'un louveteau
};

enum class CauseMort
{
	Aucune,
	Faim,
	Naturelle,
	Combat
};

enum Sexe
{
	Male,
	Femelle
};
