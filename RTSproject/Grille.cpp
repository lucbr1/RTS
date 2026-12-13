#include "Grille.hpp"
#include "fonctions.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

CGrille::CGrille(sf::RenderWindow& window) : window(window)
{
	reset();
}

CGrille::~CGrille()
{
	vider();
}

void CGrille::construireGrille()
{
	const unsigned int nbColonnes = windowWidth / cellSize;
	const unsigned int nbLignes = windowHeight / cellSize;

	// nbColonnes + 1 lignes verticales et nbLignes + 1 lignes horizontales pour fermer les bords
	vertexGrille = sf::VertexArray(sf::PrimitiveType::Lines);
	for (unsigned int i = 0; i <= nbColonnes; ++i)
	{
		float x = static_cast<float>(i * cellSize);
		vertexGrille.append(sf::Vertex{ { x, 0.f }, gridColor });
		vertexGrille.append(sf::Vertex{ { x, float(windowHeight) }, gridColor });
	}
	for (unsigned int j = 0; j <= nbLignes; ++j)
	{
		float y = static_cast<float>(j * cellSize);
		vertexGrille.append(sf::Vertex{ { 0.f, y }, gridColor });
		vertexGrille.append(sf::Vertex{ { float(windowWidth), y }, gridColor });
	}

	grille.assign(nbLignes, std::vector<CCellule>(nbColonnes));
}

void CGrille::vider()
{
	for (auto& ligne : grille)
	{
		for (auto& cellule : ligne)
		{
			for (auto proie : cellule.proies)
				delete proie;
			for (auto predateur : cellule.predateurs)
				delete predateur;
			cellule.proies.clear();
			cellule.predateurs.clear();
		}
	}
}

void CGrille::reset()
{
	animations.clear();
	vider();
	construireGrille();

	const int xMax = static_cast<int>(grille[0].size()) - 1;
	const int yMax = static_cast<int>(grille.size()) - 1;

	if (spawnC)
	{
		for (unsigned int i = 0; i < popInitialeC; ++i)
		{
			int x = randomizer(0, xMax);
			int y = randomizer(0, yMax);
			grille[y][x].predateurs.push_back(new CPredateur(x, y, ageMinReproductionC));
		}
	}
	if (spawnH)
	{
		for (unsigned int i = 0; i < popInitialeH; ++i)
		{
			int x = randomizer(0, xMax);
			int y = randomizer(0, yMax);
			grille[y][x].proies.push_back(new CProie(x, y, ageMinReproductionH));
		}
	}
	compterPopulations();
}

void CGrille::afficher() const
{
	if (afficherGrille)
		window.draw(vertexGrille);
	for (const auto& ligne : grille)
	{
		for (const auto& cellule : ligne)
		{
			if (!cellule.proies.empty())
				cellule.proies.front()->afficher(window);
			if (!cellule.predateurs.empty())
				cellule.predateurs.front()->afficher(window);
		}
	}
}

void CGrille::ajouterAnimation(TypeAnimation type, sf::Vector2f position)
{
	if (!playAnimations)
		return; // sinon la liste n'est jamais vidée (elle l'est dans afficherAnimations)
	animations.push_back({ type, position, horloge.getElapsedTime().asSeconds() });
}

void CGrille::afficherAnimations(const sf::Font& font)
{
	if (!playAnimations)
		return;

	float maintenant = horloge.getElapsedTime().asSeconds();

	// suppression des animations terminées
	animations.erase(std::remove_if(animations.begin(), animations.end(),
		[&](const Animation& a) { return maintenant - a.debut >= dureeAnimation; }),
		animations.end());

	// taille de l'animation : au moins tailleAnimation pixels pour rester visible si les cellules sont petites
	float taille = std::max(static_cast<float>(cellSize), tailleAnimation);

	for (const auto& animation : animations)
	{
		float avancement = (maintenant - animation.debut) / dureeAnimation; // entre 0 et 1
		std::uint8_t alpha = static_cast<std::uint8_t>(255 * (1.f - avancement));
		sf::Vector2f centre = animation.position + sf::Vector2f(cellSize / 2.f, cellSize / 2.f);

		sf::Text texte(font, "", 14);
		texte.setStyle(sf::Text::Bold);
		texte.setOutlineColor(sf::Color(0, 0, 0, alpha));
		texte.setOutlineThickness(2.f);

		switch (animation.type)
		{
		case MortDeFaimProie:
		case MortDeFaimPredateur:
		{
			// l'animal devient gris, rétrécit et disparait
			float rayon = (taille / 4.f) * (1.f - avancement);
			sf::CircleShape corps(rayon);
			corps.setOrigin({ rayon, rayon });
			corps.setPosition(centre);
			corps.setFillColor(sf::Color(120, 120, 120, alpha));
			window.draw(corps);

			// une croix (tombe) qui monte
			sf::Vector2f posCroix = centre - sf::Vector2f(0.f, 15.f * avancement);
			sf::RectangleShape vertical({ 4.f, 18.f });
			vertical.setOrigin({ 2.f, 9.f });
			vertical.setPosition(posCroix);
			vertical.setFillColor(sf::Color(255, 255, 255, alpha));
			sf::RectangleShape horizontal({ 12.f, 4.f });
			horizontal.setOrigin({ 6.f, 7.f });
			horizontal.setPosition(posCroix);
			horizontal.setFillColor(sf::Color(255, 255, 255, alpha));
			window.draw(vertical);
			window.draw(horizontal);

			texte.setString(animation.type == MortDeFaimProie ? L"chevreuil mort de faim" : L"loup mort de faim");
			texte.setFillColor(sf::Color(200, 200, 200, alpha));
			break;
		}
		case MortNaturelleProie:
		case MortNaturellePredateur:
		{
			// l'âme de l'animal s'élève avec une auréole dorée
			sf::Vector2f posAme = centre - sf::Vector2f(0.f, taille / 2.f * avancement);
			float rayon = taille / 5.f;

			sf::CircleShape ame(rayon);
			ame.setOrigin({ rayon, rayon });
			ame.setPosition(posAme);
			ame.setFillColor(sf::Color(220, 235, 255, static_cast<std::uint8_t>(alpha * 0.7f)));
			window.draw(ame);

			float rayonAureole = rayon * 0.8f;
			sf::CircleShape aureole(rayonAureole);
			aureole.setOrigin({ rayonAureole, rayonAureole });
			aureole.setScale({ 1.f, 0.35f });
			aureole.setPosition(posAme - sf::Vector2f(0.f, rayon * 1.4f));
			aureole.setFillColor(sf::Color::Transparent);
			aureole.setOutlineThickness(3.f);
			aureole.setOutlineColor(sf::Color(255, 215, 0, alpha));
			window.draw(aureole);

			texte.setString(animation.type == MortNaturelleProie ? L"chevreuil mort de vieillesse" : L"loup mort de vieillesse");
			texte.setFillColor(sf::Color(200, 225, 255, alpha));
			break;
		}
		case CombatPredateur:
		{
			// deux loups qui se rentrent dedans plusieurs fois
			float rayon = taille / 6.f;
			float ecart = (taille / 3.f) * (1.f - std::abs(std::sin(avancement * 3.14159f * 3.f)));

			sf::CircleShape gagnant(rayon);
			gagnant.setOrigin({ rayon, rayon });
			gagnant.setPosition(centre - sf::Vector2f(ecart, 0.f));
			gagnant.setFillColor(sf::Color(255, 0, 0, alpha));

			// le perdant noircit au fil du combat
			sf::CircleShape perdant(rayon);
			perdant.setOrigin({ rayon, rayon });
			perdant.setPosition(centre + sf::Vector2f(ecart, 0.f));
			perdant.setFillColor(sf::Color(static_cast<std::uint8_t>(255 * (1.f - avancement)), 0, 0, alpha));

			// onde de choc orange
			float rayonOnde = (taille / 2.f) * avancement;
			sf::CircleShape onde(rayonOnde);
			onde.setOrigin({ rayonOnde, rayonOnde });
			onde.setPosition(centre);
			onde.setFillColor(sf::Color::Transparent);
			onde.setOutlineThickness(3.f);
			onde.setOutlineColor(sf::Color(255, 140, 0, alpha));

			window.draw(onde);
			window.draw(gagnant);
			window.draw(perdant);

			texte.setString(L"combat de loups");
			texte.setFillColor(sf::Color(255, 140, 0, alpha));
			break;
		}
		case ProieMangee:
		{
			// la chevreuil passe du vert au rouge et rétrécit
			float rayon = (taille / 3.f) * (1.f - avancement);
			sf::CircleShape chevreuil(rayon);
			chevreuil.setOrigin({ rayon, rayon });
			chevreuil.setPosition(centre);
			chevreuil.setFillColor(sf::Color(
				static_cast<std::uint8_t>(150 * avancement),
				static_cast<std::uint8_t>(255 * (1.f - avancement)),
				0, alpha));

			// tache de sang qui s'étale
			float rayonSang = taille / 3.f + (taille / 3.f) * avancement;
			sf::CircleShape sang(rayonSang);
			sang.setOrigin({ rayonSang, rayonSang });
			sang.setPosition(centre);
			sang.setFillColor(sf::Color(150, 0, 0, static_cast<std::uint8_t>(alpha / 2)));

			window.draw(sang);
			window.draw(chevreuil);

			texte.setString(L"chevreuil mangé");
			texte.setFillColor(sf::Color(255, 80, 80, alpha));
			break;
		}
		case NaissanceProie:
		case NaissancePredateur:
		{
			// un coeur rose qui monte et grossit
			float r = (taille / 8.f) * (0.5f + avancement);
			sf::Vector2f posCoeur = centre - sf::Vector2f(0.f, taille / 4.f + 15.f * avancement);
			sf::Color rose(255, 105, 180, alpha);

			sf::CircleShape gauche(r);
			gauche.setOrigin({ r, r });
			gauche.setPosition(posCoeur + sf::Vector2f(-r * 0.7f, 0.f));
			gauche.setFillColor(rose);

			sf::CircleShape droite(r);
			droite.setOrigin({ r, r });
			droite.setPosition(posCoeur + sf::Vector2f(r * 0.7f, 0.f));
			droite.setFillColor(rose);

			sf::RectangleShape pointe({ r * 1.7f, r * 1.7f });
			pointe.setOrigin({ r * 0.85f, r * 0.85f });
			pointe.setPosition(posCoeur + sf::Vector2f(0.f, r * 0.7f));
			pointe.setRotation(sf::degrees(45.f));
			pointe.setFillColor(rose);

			window.draw(gauche);
			window.draw(droite);
			window.draw(pointe);

			// le petit qui apparait en grossissant (vert pour le faon, rouge pour le louveteau)
			float rayonBebe = (taille / 6.f) * avancement;
			sf::CircleShape bebe(rayonBebe);
			bebe.setOrigin({ rayonBebe, rayonBebe });
			bebe.setPosition(centre);
			bebe.setOutlineThickness(2.f);
			bebe.setOutlineColor(sf::Color(255, 255, 255, alpha));

			if (animation.type == NaissanceProie)
			{
				bebe.setFillColor(sf::Color(0, 255, 0, alpha));
				texte.setString(L"naissance d'un faon");
				texte.setFillColor(sf::Color(150, 255, 150, alpha));
			}
			else
			{
				bebe.setFillColor(sf::Color(255, 0, 0, alpha));
				texte.setString(L"naissance d'un louveteau");
				texte.setFillColor(sf::Color(255, 150, 200, alpha));
			}
			window.draw(bebe);
			break;
		}
		}

		// texte au dessus de la cellule qui monte doucement
		texte.setPosition(centre - sf::Vector2f(texte.getLocalBounds().size.x / 2.f, taille / 2.f + 12.f + 10.f * avancement));
		window.draw(texte);
	}
}

void CGrille::gameLoop()
{
	if (spawnC && spawnH)
		gameLoopProiePredateur();
	else if (spawnC)
		gameLoopPredateur();
	else if (spawnH)
		gameLoopProie();
	mettreAJourHerbe();
	compterPopulations();
}

void CGrille::compterPopulations()
{
	nbProies = 0;
	nbPredateurs = 0;
	for (const auto& ligne : grille)
	{
		for (const auto& cellule : ligne)
		{
			nbProies += static_cast<unsigned int>(cellule.proies.size());
			nbPredateurs += static_cast<unsigned int>(cellule.predateurs.size());
		}
	}
}

// déplace toutes les entités puis les range dans leur nouvelle cellule
void CGrille::deplacement()
{
	std::vector<CProie*> proies;
	std::vector<CPredateur*> predateurs;
	proies.reserve(nbProies);
	predateurs.reserve(nbPredateurs);

	for (auto& ligne : grille)
	{
		for (auto& cellule : ligne)
		{
			proies.insert(proies.end(), cellule.proies.begin(), cellule.proies.end());
			predateurs.insert(predateurs.end(), cellule.predateurs.begin(), cellule.predateurs.end());
			cellule.proies.clear();
			cellule.predateurs.clear();
		}
	}

	auto cellule = [this](const CEntite* e) -> CCellule& {
		return grille[static_cast<int>(e->getPosition().y / cellSize)][static_cast<int>(e->getPosition().x / cellSize)];
	};
	for (auto proie : proies)
	{
		proie->seDeplacer();
		// mort pendant seDeplacer (faim ou vieillesse) : supprimé tout de suite
		if (!proie->estVivant())
		{
			ajouterAnimation(proie->getCauseMort() == CauseMort::Faim ? MortDeFaimProie : MortNaturelleProie, proie->getPosition());
			delete proie;
			continue;
		}
		auto& celluleproie = cellule(proie);
		celluleproie.proies.push_back(proie);
		if (celluleproie.quantiteHerbe > 0 && proie->getSatiete() <= tempsMortDeFaimH / 2)
		{
			celluleproie.quantiteHerbe--;
			proie->setSatiete(tempsMortDeFaimH);
			// l'herbe commence à repousser
			if (celluleproie.tempsAvantReapparitionHerbe == 0)
				celluleproie.tempsAvantReapparitionHerbe = tempsAvantReapparitionHerbe;
		}
	}
	for (auto predateur : predateurs)
	{
		predateur->seDeplacer();
		if (!predateur->estVivant())
		{
			ajouterAnimation(predateur->getCauseMort() == CauseMort::Faim ? MortDeFaimPredateur : MortNaturellePredateur, predateur->getPosition());
			delete predateur;
			continue;
		}
		cellule(predateur).predateurs.push_back(predateur);
	}
}

// dans chaque cellule, chaque mâle apte à se reproduire est associé à une femelle apte
void CGrille::reproductionProies(CCellule& cellule, int x, int y)
{
	if (cellule.proies.size() < 2)
		return;

	static std::vector<CProie*> males;
	static std::vector<CProie*> femelles;

	for (auto proie : cellule.proies)
		if (proie->peutSeReproduire())
			(proie->getSexe() == Sexe::Male ? males : femelles).push_back(proie);

	size_t nbCouples = std::min(males.size(), femelles.size());
	for (size_t i = 0; i < nbCouples; ++i) 
	{
		if (randomReel() >= tauxReproductionH)
			continue;
		if (estCeQueTempsAvantReproductionH)
		{
			males[i]->setTempsAvantReproduction(tempsAvantReproductionH);
			femelles[i]->setTempsAvantReproduction(tempsAvantReproductionH);
		}
		if (tempsGestationH == 0)
			naissanceProie(cellule, x, y);
		else
			femelles[i]->setTempsGestation(tempsGestationH);
	}	
	males.clear();
	femelles.clear();
}

// ajoute une portée de faons dans la cellule
void CGrille::naissanceProie(CCellule& cellule, int x, int y)
{
	ajouterAnimation(NaissanceProie, cellule.proies[0]->getPosition());

	unsigned int nbBebes = randomizer(naissanceMinH, naissanceMaxH);
	for (size_t i = 0; i < nbBebes; ++i)
	{
		cellule.proies.push_back(new CProie(x, y));
	}
}

void CGrille::gameLoopProie()
{
	deplacement(); // les morts sont supprimés pendant le déplacement
	for (int y = 0; y < grille.size(); ++y)
	{
		for (int x = 0; x < grille[y].size(); ++x)
		{
			reproductionProies(grille[y][x], x, y);
			naissanceParGestationProie(grille[y][x], x, y);
		}
	}
}

// prédateurs seuls
void CGrille::gameLoopPredateur()
{
	deplacement();
	for (int y = 0; y < grille.size(); ++y)
	{
		for (int x = 0; x < grille[y].size(); ++x)
		{
			combatPredateurs(grille[y][x]);
			naissanceParGestationPredateur(grille[y][x], x, y);
		}
	}
}

// les mâles de la cellule sont pris deux par deux : chaque duo a une probabilité probaCombat de s'affronter.
// s'ils s'affrontent, l'un des deux meurt et le gagnant ne peut pas se reproduire ce tour-ci
void CGrille::combatPredateurs(CCellule& cellule)
{
	if (!seBatteC)
		return;

	static std::vector<CPredateur*> males;
	for (auto predateur : cellule.predateurs)
		if (predateur->getSexe() == Sexe::Male && predateur->getAge() >= ageMinReproductionC)
			males.push_back(predateur);

	for (size_t i = 0; i + 1 < males.size(); i += 2)
	{
		if (randomReel() >= probaCombat)
			continue; // pas d'affrontement : les deux peuvent se reproduire normalement

		// une chance sur deux de gagner
		CPredateur* gagnant = males[i];
		CPredateur* perdant = males[i + 1];
		if (randomizer(0, 1) == 0)
			std::swap(gagnant, perdant);

		ajouterAnimation(CombatPredateur, perdant->getPosition());
		perdant->mourir(CauseMort::Combat);

		// s'il n'est pas apte, il ne peut déjà pas se reproduire : on garde son délai actuel
		if (gagnant->peutSeReproduire())
			gagnant->setTempsAvantReproduction(1);
	}

	// on garde les vivants et on supprime les morts
	std::vector<CPredateur*> vivants;
	for (auto predateur : cellule.predateurs)
	{
		if (predateur->estVivant())
			vivants.push_back(predateur);
		else
			delete predateur;
	}
	cellule.predateurs = vivants;
	males.clear();
}

// des duels de mâles ont lieu (si seBatteC), puis chaque mâle encore apte à se reproduire
// est associé à une femelle apte et le couple peut se reproduire
void CGrille::combatEtReproductionPredateurs(CCellule& cellule, int x, int y)
{
	if (cellule.predateurs.size() < 2)
		return;
	combatPredateurs(cellule);

	static std::vector<CPredateur*> males;
	static std::vector<CPredateur*> femelles;
	for (auto predateur : cellule.predateurs)
		if (predateur->peutSeReproduire())
			(predateur->getSexe() == Sexe::Male ? males : femelles).push_back(predateur);

	size_t nbCouples = std::min(males.size(), femelles.size());
	for (size_t i = 0; i < nbCouples; ++i)
	{
		if (randomReel() >= tauxReproductionC)
			continue;
		if (estCeQueTempsAvantReproductionC)
		{
			males[i]->setTempsAvantReproduction(tempsAvantReproductionC);
			femelles[i]->setTempsAvantReproduction(tempsAvantReproductionC);
		}
		if (tempsGestationC == 0)
			naissancePredateur(cellule, x, y);
		else 
			femelles[i]->setTempsGestation(tempsGestationC);	
	}
	males.clear();
	femelles.clear();
}

// ajoute une portée de louveteaux dans la cellule
void CGrille::naissancePredateur(CCellule& cellule, int x, int y)
{
	ajouterAnimation(NaissancePredateur, cellule.predateurs[0]->getPosition());
	unsigned int nbBebes = randomizer(naissanceMinC, naissanceMaxC);
	for (size_t i = 0; i < nbBebes; ++i)
		cellule.predateurs.push_back(new CPredateur(x, y));
}

// chaque prédateur affamé mange une proie de sa cellule
void CGrille::predation(CCellule& cellule)
{
	for (auto predateur : cellule.predateurs)
	{
		if (cellule.proies.empty())
			return;

		if (predateur->getSatiete() < tempsMortDeFaimC / 2 && randomReel() < probaChasseReussite)
		{
			int index = randomizer(0, static_cast<int>(cellule.proies.size()) - 1);
			ajouterAnimation(ProieMangee, cellule.proies[index]->getPosition());
			delete cellule.proies[index];
			cellule.proies.erase(cellule.proies.begin() + index);
			predateur->setSatiete(tempsMortDeFaimC);
		}
	}
}

void CGrille::gameLoopProiePredateur()
{
	deplacement();
	for (int y = 0; y < grille.size(); ++y)
	{
		for (int x = 0; x < grille[y].size(); ++x)
		{
			auto& cellule = grille[y][x];
			combatEtReproductionPredateurs(cellule, x, y);
			naissanceParGestationPredateur(cellule, x, y);
			naissanceParGestationProie(cellule, x, y);
			predation(cellule);
			reproductionProies(cellule, x, y);
		}
	}
}

void CGrille::mettreAJourHerbe()
{
	for (auto& ligne : grille)
	{
		for (auto& cellule : ligne)
		{
			if (cellule.quantiteHerbe < quantiteMaxHerbe && cellule.tempsAvantReapparitionHerbe > 0)
			{
				cellule.tempsAvantReapparitionHerbe--;
				if (cellule.tempsAvantReapparitionHerbe == 0)
				{
					cellule.quantiteHerbe++;
					if (cellule.quantiteHerbe < quantiteMaxHerbe)
						cellule.tempsAvantReapparitionHerbe = tempsAvantReapparitionHerbe;
				}	
			}
		}
	}
}

void CGrille::naissanceParGestationPredateur(CCellule& cellule, int x, int y)
{
	const size_t nb = cellule.predateurs.size();
	for (size_t i = 0; i < nb; ++i)
	{
		auto predateur = cellule.predateurs[i];
		if (predateur->getTempsGestation() == 0)
		{
			naissancePredateur(cellule, x, y);
			predateur->setTempsGestation(-1);
		}
	}
}
 
void CGrille::naissanceParGestationProie(CCellule& cellule, int x, int y)
{
	const size_t nb = cellule.proies.size();
	for (size_t i = 0; i < nb; ++i)
	{
		auto proie = cellule.proies[i];
		if (proie->getTempsGestation() == 0)
		{
			naissanceProie(cellule, x, y);
			proie->setTempsGestation(-1);
		}
	}
}