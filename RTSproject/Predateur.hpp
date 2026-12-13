#pragma once

#include "Entite.hpp"

class CPredateur : public CEntite
{

	const sf::Texture& getTexture() const override;

public:
	CPredateur(int x, int y, unsigned int age = 0);
	void seDeplacer() override;
	bool peutSeReproduire() const {
		return age >= ageMinReproductionC && tempsAvantReproduction == 0
			&& (reproductionEnFonctionDeLaSatieteC ? getSatiete() > seuilSatieteReproductionC : true) && getTempsGestation() == -1;
	}
};
