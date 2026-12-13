#pragma once

#include "Entite.hpp"

class CProie : public CEntite
{
	const sf::Texture& getTexture() const override;

public:
	CProie(int x, int y, unsigned int age = 0);
	void seDeplacer() override;
	bool peutSeReproduire() const { return age >= ageMinReproductionH && tempsAvantReproduction == 0 
		&& (reproductionEnFonctionDeLaSatieteH ? getSatiete() > seuilSatieteReproductionH : true) && getTempsGestation() == -1; }
};
