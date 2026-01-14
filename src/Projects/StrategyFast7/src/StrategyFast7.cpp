#include "StrategyFast7.h"
#include "../../StrategyUtils/strategyutils.hpp" 
#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>

StrategyFast7::StrategyFast7(unsigned int id, unsigned int nbPlayer, const SMap* map) :
	Id(id),
	NbPlayer(nbPlayer)
{
	if (map != nullptr) {
		Map.nbCells = map->nbCells;
		Map.cells = new SCell[map->nbCells];
		// Copie des cellules
		for (unsigned int i = 0; i < map->nbCells; ++i) {
			Map.cells[i].infos = map->cells[i].infos;
			Map.cells[i].nbNeighbors = map->cells[i].nbNeighbors;
			if (map->cells[i].nbNeighbors > 0) {
				Map.cells[i].neighbors = new pSCell[map->cells[i].nbNeighbors];
				for (unsigned int j = 0; j < map->cells[i].nbNeighbors; ++j) {
					Map.cells[i].neighbors[j] = &Map.cells[map->cells[i].neighbors[j]->infos.id];
				}
			} else {
				Map.cells[i].neighbors = nullptr;
			}
		}
	} else {
		Map.cells = nullptr;
		Map.nbCells = 0;
	}
}

StrategyFast7::~StrategyFast7()
{
	if (Map.cells != nullptr) {
		for (unsigned int i = 0; i < Map.nbCells; ++i) {
			if (Map.cells[i].neighbors != nullptr) {
				delete[] Map.cells[i].neighbors;
			}
		}
		delete[] Map.cells;
	}
}

bool StrategyFast7::PlayTurn(unsigned int gameTurn, const SGameState* state, STurn* turn)
{
	try {
		// Structure pour stocker un mouvement possible avec son score
		struct PossibleMove {
			unsigned int cellFrom;
			unsigned int cellTo;
			float score;
		};
		
		std::vector<PossibleMove> possibleMoves;
		
		// Récupérer toutes les cellules du joueur
		std::vector<unsigned int> mesCells = getCellsJoueur(Map, *state, Id);

		//Nombre de territoires possédés & nombre total de dés
		unsigned int nbTerritoires = mesCells.size();
		unsigned int nbDesTotal = 0;
		for (unsigned int CellFrom : mesCells) {
			nbDesTotal += getNbDes(*state, CellFrom);
		}

		//Si le nombre de dés manquants est inférieur au nombre de territoires possédés multipliés par 7, on attaque pas
		if (nbDesTotal < nbTerritoires * 7) {
			return false;
		}

		// Analyser chaque cellule du joueur
		for (unsigned int cellFrom : mesCells) {
			unsigned int nbDesFrom = getNbDes(*state, cellFrom);
			
			// Stratégie prudente : ne pas vider les cellules (garder au moins 1 dé)
			// Attaquer seulement si on a au moins 7 dés (laisser 6 pour défendre)
			if (nbDesFrom < 7) continue;
			
			// Récupérer les cellules ennemies adjacentes
			std::vector<unsigned int> ennemies = getCellsEnnemisAdjacentes(Map, *state, cellFrom);
			
			for (unsigned int cellTo : ennemies) {
				unsigned int nbDesTo = getNbDes(*state, cellTo);
				
				// Stratégie prudente : attaquer seulement avec une marge de sécurité de +2 dés
				if (nbDesFrom <= nbDesTo + 2) continue;
				
				// Calculer un score pour ce mouvement
				// Score = différence de dés - pénalité pour les cellules ennemies adjacentes à la cible
				std::vector<unsigned int> threatList = getCellsEnnemisAdjacentes(Map, *state, cellTo);
				int threatCount = static_cast<int>(threatList.size()) - 1;
				if (threatCount < 0) threatCount = 0; // Éviter l'underflow
				
				float score = static_cast<float>(nbDesFrom - nbDesTo) - 0.5f * threatCount;
				
				possibleMoves.push_back({cellFrom, cellTo, score});
			}
		}
		
		// Si aucun mouvement disponible, retourner false
		if (possibleMoves.empty()) {
			return false;
		}
		
		// Trier par score décroissant et prendre le meilleur
		std::sort(possibleMoves.begin(), possibleMoves.end(),
			[](const PossibleMove& a, const PossibleMove& b) { return a.score > b.score; });
		
		// Sélectionner le meilleur mouvement
		turn->cellFrom = possibleMoves[0].cellFrom;
		turn->cellTo = possibleMoves[0].cellTo;
		
		return true;
	} catch (const std::exception& e) {
		std::cerr << "Exception in PlayTurn (Player " << Id << "): " << e.what() << std::endl;
		return false;
	} catch (...) {
		std::cerr << "Unknown exception in PlayTurn (Player " << Id << ")" << std::endl;
		return false;
	}
}
