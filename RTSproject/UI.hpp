#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>
#include "Graphique.hpp"

// Palette de l'interface
namespace Theme
{
	inline const sf::Color fond = sf::Color(24, 26, 32);          // barre latérale
	inline const sf::Color panneau = sf::Color(32, 35, 42);       // fond du menu
	inline const sf::Color carte = sf::Color(41, 45, 54);         // fond des colonnes
	inline const sf::Color survol = sf::Color(54, 59, 71);        // ligne survolée
	inline const sf::Color texte = sf::Color(232, 234, 238);
	inline const sf::Color texteDiscret = sf::Color(140, 147, 160);
	inline const sf::Color interrupteurOff = sf::Color(78, 84, 98);
	inline const sf::Color general = sf::Color(96, 150, 240);     // bleu
	inline const sf::Color proie = sf::Color(102, 187, 106);      // vert
	inline const sf::Color predateur = sf::Color(229, 83, 83);    // rouge
	inline const sf::Color herbe = sf::Color(214, 178, 72);       // jaune paille
}

// convertit une chaîne UTF-8 (accents) en sf::String
sf::String utf8(const std::string& s);

// rectangle aux coins arrondis
sf::ConvexShape rectangleArrondi(sf::Vector2f taille, float rayon, sf::Color couleur);

// texte centré verticalement sur position.y
sf::Text creerTexte(const sf::Font& font, const sf::String& s, unsigned int taille, sf::Color couleur, sf::Vector2f position, bool gras = false);

// Élément du menu (interrupteur, curseur...)
class CWidget
{
protected:
	const sf::Font* font;
	sf::String libelle;
	sf::Color accent;
	sf::FloatRect zone;
	const bool* actif; // si non nul, l'élément est grisé et inactif quand *actif == false

public:
	bool resetRequis = false; // la grille doit être réinitialisée quand on change la valeur

	CWidget(const sf::Font& font, const std::string& libelle, sf::Color accent, const bool* actif = nullptr);
	virtual ~CWidget() = default;

	bool estActif() const { return !actif || *actif; }
	virtual float hauteur() const = 0;
	void placer(sf::Vector2f position, float largeur) { zone = sf::FloatRect(position, { largeur, hauteur() }); }

	virtual bool appuyer(sf::Vector2f souris) = 0;          // renvoie true si la valeur a changé
	virtual bool glisser(sf::Vector2f) { return false; }    // souris déplacée (bouton enfoncé)
	virtual bool relacher() { return false; }               // renvoie true si la valeur a changé pendant le glissement
	virtual void animer(float) {}
	virtual void dessiner(sf::RenderTarget& cible, sf::Vector2f souris) const = 0;

	// saisie au clavier (zones de texte)
	virtual bool enSaisie() const { return false; }
	virtual bool contientChamp(sf::Vector2f) const { return false; } // la souris est sur la zone de texte
	virtual void taper(char32_t) {}
	virtual void effacerDernier() {}
	virtual bool terminerSaisie() { return false; }         // renvoie true si la valeur a changé
};

// Ligne : libellé à gauche, interrupteur à droite, liée à un booléen
class CInterrupteur : public CWidget
{
	bool* valeur;
	float curseur; // position animée du bouton rond (0 = off, 1 = on)

public:
	CInterrupteur(const sf::Font& font, const std::string& libelle, bool& valeur, sf::Color accent, bool resetRequis = false);
	float hauteur() const override { return 46.f; }
	bool appuyer(sf::Vector2f souris) override;
	void animer(float dt) override;
	void dessiner(sf::RenderTarget& cible, sf::Vector2f souris) const override;
};

// Curseur : libellé + valeur (+ interrupteur optionnel) en haut, piste glissable en dessous,
// lié à un entier, à un réel ou à un taux (double entre 0 et 1 affiché en %)
class CCurseur : public CWidget
{
	unsigned int* entier = nullptr;
	double* reel = nullptr;
	double echelle = 1.0;     // valeur affichée = *reel * echelle (100 pour un taux)
	unsigned int min, max;
	unsigned int pas;         // la valeur avance de pas en pas (ex : 10 en 10)
	std::string unite;
	bool enGlissement = false;
	bool modifie = false;     // la valeur a changé depuis l'appui
	unsigned int valeurGlissement = 0; // si resetRequis : valeur affichée pendant le glissement, appliquée au relâchement

	bool* interrupteur = nullptr; // si non nul : interrupteur à droite du libellé, qui active le curseur
	float animInter = 0.f;

	const unsigned int* limite = nullptr; // si non nul : le curseur ne peut pas dépasser *limite - marge
	unsigned int marge = 0;

	unsigned int maxActuel() const;
	sf::FloatRect piste() const;
	sf::FloatRect zoneInterrupteur() const;
	bool majDepuisSouris(sf::Vector2f souris);
	unsigned int lire() const;
	void ecrire(unsigned int v);

public:
	// si resetRequis est vrai, la simulation n'est relancée qu'au relâchement de la souris
	CCurseur(const sf::Font& font, const std::string& libelle, unsigned int& valeur, unsigned int min, unsigned int max,
		sf::Color accent, const bool* actif = nullptr, const std::string& unite = " j", unsigned int pas = 1, bool resetRequis = false);
	// réel affiché comme un entier (pas de 1) entre min et max
	CCurseur(const sf::Font& font, const std::string& libelle, double& valeur, unsigned int min, unsigned int max,
		sf::Color accent, const bool* actif = nullptr, const std::string& unite = " j");
	CCurseur(const sf::Font& font, const std::string& libelle, double& taux, sf::Color accent, const bool* actif = nullptr);

	// ajoute un interrupteur sur la ligne du libellé ; le curseur n'est actif que s'il est allumé
	CCurseur& avecInterrupteur(bool& valeur);
	// le maximum du curseur suit une autre variable (valeur - marge)
	CCurseur& limiterPar(const unsigned int& valeur, unsigned int marge);

	float hauteur() const override { return 56.f; }
	bool appuyer(sf::Vector2f souris) override;
	bool glisser(sf::Vector2f souris) override;
	bool relacher() override;
	void animer(float dt) override;
	void dessiner(sf::RenderTarget& cible, sf::Vector2f souris) const override;
};

// Zone de texte : libellé + interrupteur en haut, champ qui n'accepte que des chiffres en dessous.
// La valeur n'est appliquée qu'à la fin de la saisie (Entrée, Échap ou clic ailleurs)
class CChampTexte : public CWidget
{
	unsigned int* valeur;
	bool* interrupteur;       // active ou non le champ
	float animInter;
	bool saisie = false;      // la zone de texte est sélectionnée
	std::string texte;        // ce qui est tapé pendant la saisie

	sf::FloatRect champ() const;

public:
	CChampTexte(const sf::Font& font, const std::string& libelle, unsigned int& valeur, bool& interrupteur, sf::Color accent, bool resetRequis = false);

	float hauteur() const override { return 64.f; }
	bool appuyer(sf::Vector2f souris) override;
	void animer(float dt) override;
	void dessiner(sf::RenderTarget& cible, sf::Vector2f souris) const override;

	bool enSaisie() const override { return saisie; }
	bool contientChamp(sf::Vector2f souris) const override { return champ().contains(souris); }
	void taper(char32_t caractere) override;
	void effacerDernier() override;
	bool terminerSaisie() override;
};

using ListeWidgets = std::vector<std::unique_ptr<CWidget>>;

// Carte du menu : un titre et deux colonnes de réglages, chacune avec un sous-titre éventuel.
// Sa hauteur s'adapte au nombre de réglages
struct CCarte
{
	std::string titre;
	sf::Color accent;
	std::string titreGauche; // vide : pas de sous-titre
	std::string titreDroite;
	ListeWidgets gauche;
	ListeWidgets droite;
	sf::FloatRect zone;

	float debutWidgets() const; // distance entre le haut de la carte et les réglages
	float hauteur() const;
	void placer(sf::FloatRect nouvelleZone); // place la carte et ses réglages
};

// Barre latérale (bouton menu, statistiques, boutons des graphiques), menu des paramètres et graphiques
class CInterface
{
	enum class Vue { Aucune, Proies, Predateurs, LesDeux, Phases }; // même ordre que les boutons

	const sf::Font& font;
	bool ouvert = false;
	Vue vue = Vue::Aucune;

	sf::FloatRect boutonMenu;
	sf::FloatRect boutonFermer;
	sf::FloatRect panneau;

	sf::FloatRect boutonsGraphiques[4];
	sf::FloatRect panneauGraphique;
	sf::FloatRect boutonFermerGraphique;
	sf::FloatRect boutonExporter;

	// zone de texte "jours par Espace" (barre latérale) : n'accepte que des chiffres
	sf::FloatRect champJours;
	bool saisieJours = false;  // la zone de texte est sélectionnée
	std::string texteJours;    // ce qui est tapé pendant la saisie
	std::string messageExport;   // affiché quelques secondes après un export
	sf::Clock horlogeExport;
	CGraphique courbeProies;
	CGraphique courbePredateurs;
	CGraphique phases;

	// cartes du menu
	CCarte general{ "Général", Theme::general };
	CCarte herbe{ "Herbe", Theme::herbe };
	CCarte proies{ "Proies", Theme::proie, "POPULATION ET SURVIE", "REPRODUCTION" };
	CCarte predateurs{ "Prédateurs", Theme::predateur, "POPULATION ET SURVIE", "REPRODUCTION" };
	std::vector<CWidget*> widgets; // tous les réglages des cartes (rempli à la fin du constructeur)

	void calculerDisposition();
	void exporterGraphique(); // exporte le graphique affiché dans un fichier .csv
	void terminerSaisieJours();
	CWidget* widgetEnSaisie() const; // zone de texte du menu sélectionnée (nullptr si aucune)
	void dessinerBarreLaterale(sf::RenderTarget& cible, sf::Vector2f souris, unsigned int nbProies, unsigned int nbPredateurs, unsigned int jour) const;
	void dessinerMenu(sf::RenderTarget& cible, sf::Vector2f souris) const;
	void dessinerCarte(sf::RenderTarget& cible, sf::Vector2f souris, const CCarte& carte) const;
	void dessinerGraphique(sf::RenderTarget& cible, sf::Vector2f souris) const;

public:
	CInterface(const sf::Font& font);

	bool estOuvert() const { return ouvert; }
	bool saisieEnCours() const { return saisieJours || widgetEnSaisie(); } // pendant la saisie, Espace n'avance pas la simulation
	void basculer();

	// ajoute l'état du jour aux graphiques
	void enregistrer(unsigned int jour, unsigned int nbProies, unsigned int nbPredateurs);
	void effacerGraphiques();

	// gère un événement, renvoie true si la grille doit être réinitialisée
	bool gererEvenement(const sf::Event& event, const sf::RenderWindow& window);
	void animer(float dt);
	void dessiner(sf::RenderTarget& cible, sf::Vector2f souris, unsigned int nbProies, unsigned int nbPredateurs, unsigned int jour) const;
};
