#pragma once
#include <SFML/Graphics.hpp>

inline unsigned int t = 1; // nombre de jours simulés par appui sur Espace
inline unsigned int windowWidth = 1600;
inline unsigned int windowHeight = 900;
inline unsigned int placeBoutton = 150; // largeur de la barre latérale

//Grille
inline unsigned int cellSize = 20; // taille d'une case en pixels (modifiable dans le menu)
inline bool afficherGrille = true;
inline sf::Color gridColor = sf::Color(255, 255, 255);

//Commun


//Proies
inline bool spawnH = true;
inline unsigned int popInitialeH = 2000;
inline double tauxReproductionH = 0.5;
inline unsigned int ageMinReproductionH = 30;
inline bool mortNaturelleH = false; // mort de vieillesse (loi de Gompertz, voir isDead)
inline bool estCeQueTempsAvantReproductionH = true;
inline unsigned int tempsAvantReproductionH = 10;
inline bool meurtDeFaimH = true;
inline unsigned int tempsMortDeFaimH = 20; // jours sans manger avant de mourir
inline bool reproductionEnFonctionDeLaSatieteH = true; // les proies se reproduisent en fonction de leur satiété
inline double seuilSatieteReproductionH = 2; // seuil de satiété pour la reproduction (0 à satiete)
inline double mortaliteInitialeH = 0.0005; // probabilité qu'une proie meure dès le début de la simulation (0 à 1)
inline double coefficientRisqueMortH = 0.00082; // coefficient de risque de mortalité (0 à 1) naturelle (vieillesse)
inline unsigned int tempsGestationH = 30; // jours de gestation


inline unsigned int naissanceMinH = 1; // nombre minimum de faons par naissance
inline unsigned int naissanceMaxH = 1; // nombre maximum de faons par naissance

//Prédateurs
inline bool spawnC = true;
inline unsigned int popInitialeC = 200;
inline double tauxReproductionC = 0.20;
inline unsigned int ageMinReproductionC = 30;
inline bool mortNaturelleC = false; // mort de vieillesse (loi de Gompertz, voir isDead)
inline bool estCeQueTempsAvantReproductionC = false;
inline unsigned int tempsAvantReproductionC = 20; // jours
inline bool meurtDeFaimC = true;
inline unsigned int tempsMortDeFaimC = 30; // jours sans manger avant de mourir
inline bool seBatteC = false;
inline double probaCombat = 0.2; // probabilité que deux mâles de la même cellule s'affrontent (un seul survit)
inline bool reproductionEnFonctionDeLaSatieteC = true; // les predateurs se reproduisent en fonction de leur satiété
inline double seuilSatieteReproductionC = 20; // seuil de satiété pour la reproduction (0 à satiete)
inline double mortaliteInitialeC = 0.0003; // probabilité qu'un prédateur meure dès le début de la simulation (0 à 1)
inline double coefficientRisqueMortC = 0.00118; // coefficient de risque de mortalité (0 à 1) naturelle (vieillesse)
inline double probaChasseReussite = 0.5; // probabilité qu'un prédateur affamé attrape une proie (0 à 1)
inline unsigned int tempsGestationC = 30; // jours de gestation

inline unsigned int naissanceMinC = 1; // nombre minimum de louveteaux par naissance
inline unsigned int naissanceMaxC = 1; // nombre maximum de louveteaux par naissance

//Cellules
inline unsigned int quantiteMaxHerbe = 1; // quantité maximale d'herbe dans une cellule
inline unsigned int tempsAvantReapparitionHerbe = 10; // jours avant que l'herbe ne repousse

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
