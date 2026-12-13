#include "Entite.hpp"
#include "fonctions.hpp"
#include <iostream>

CEntite::CEntite(int x, int y, unsigned int age, unsigned int satiete)
	: position(static_cast<float>(x * cellSize), static_cast<float>(y * cellSize)), age(age), satiete(satiete)
{
	sexe = (randomizer(0, 1) == 0) ? Sexe::Male : Sexe::Femelle;
}

sf::Texture chargerTexture(const std::string& chemin)
{
	sf::Texture texture;
	if (!texture.loadFromFile(chemin))
		std::cerr << "Erreur lors du chargement de " << chemin << std::endl;
	return texture;
}

void CEntite::afficher(sf::RenderWindow& window) const
{
	sf::Sprite sprite(getTexture());
	sf::Vector2f taille = sprite.getLocalBounds().size;
	sprite.setScale({ cellSize / taille.x, cellSize / taille.y });
	sprite.setPosition(position);
	window.draw(sprite);
}

// déplacement d'une case (diagonales comprises), la grille est un tore
void CEntite::seDeplacer()
{
	const int nbColonnes = windowWidth / cellSize;
	const int nbLignes = windowHeight / cellSize;

	// un seul tirage parmi les 9 cases possibles (0 à 8) au lieu de deux tirages
	int direction = randomizer(0, 8);
	int x = static_cast<int>(position.x / cellSize) + direction % 3 - 1;
	int y = static_cast<int>(position.y / cellSize) + direction / 3 - 1;

	x = (x + nbColonnes) % nbColonnes;
	y = (y + nbLignes) % nbLignes;

	position.x = static_cast<float>(x * cellSize);
	position.y = static_cast<float>(y * cellSize);

	if (tempsGestation == -1 && tempsAvantReproduction > 0)
		tempsAvantReproduction--;

	if (tempsGestation > 0)
		tempsGestation--;
	age++;
}
