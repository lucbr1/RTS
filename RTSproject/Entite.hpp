#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "Variable.hpp"

class CEntite {
protected:
	sf::Vector2f position;
	unsigned int age;
	CauseMort causeMort = CauseMort::Aucune;
	unsigned int tempsAvantReproduction = 0;
	Sexe sexe;
	unsigned int satiete;
	int tempsGestation = -1;

	virtual const sf::Texture& getTexture() const = 0;

public:
	CEntite(int x, int y, unsigned int age = 0, unsigned int satiete = 0);
	virtual ~CEntite() = default;

	void afficher(sf::RenderWindow& window) const;
	virtual void seDeplacer();

	sf::Vector2f getPosition() const { return position; }
	bool estVivant() const { return causeMort == CauseMort::Aucune; }
	void mourir(CauseMort cause) { causeMort = cause; }
	CauseMort getCauseMort() const { return causeMort; }
	unsigned int getAge() const { return age; }
	Sexe getSexe() const { return sexe; }
	unsigned int getSatiete() const { return satiete; }
	int getTempsGestation() const { return tempsGestation; }
	void setSatiete(unsigned int s) { satiete = s; }
	void setTempsAvantReproduction(unsigned int temps) { tempsAvantReproduction = temps; }
	void setTempsGestation(int temps) { tempsGestation = temps; }
};

sf::Texture chargerTexture(const std::string& chemin);
