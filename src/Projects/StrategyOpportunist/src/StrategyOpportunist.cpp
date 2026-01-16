#include "StrategyOpportunist.h"
#include "../../StrategyUtils/strategyutils.hpp" 
#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <limits>

StrategyOpportunist::StrategyOpportunist(unsigned int id, unsigned int nbPlayer, const SMap* map) :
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

StrategyOpportunist::~StrategyOpportunist()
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

float StrategyOpportunist::eval(unsigned int cellFrom, unsigned int cellTo, const SGameState& state)
{
    int score = 0;

    unsigned int nbDesFrom = getNbDes(state, cellFrom);
    unsigned int nbDesTo = getNbDes(state, cellTo);

    // 1. Avantage en dés (critère principal)
    score += (nbDesFrom - nbDesTo) * 3;

    // 2. Bonus cible faible
    if (nbDesTo <= 2)
        score += 4;

    // 3. Solidité du territoire conquis
    int diceAfterWin = nbDesFrom - 1;
    if (diceAfterWin >= 4)
        score += 4;
    else if (diceAfterWin == 3)
        score += 2;
    else
        score -= 6; // trop fragile

    // 4. Exposition du territoire conquis
    std::vector<unsigned int> enemyNeighbors = getCellsEnnemisAdjacentes(Map, state, cellTo);
    int enemyAround = enemyNeighbors.size();
    score -= enemyAround * 2;

    return static_cast<float>(score);
}

bool StrategyOpportunist::PlayTurn(unsigned int gameTurn, const SGameState* state, STurn* turn)
{
    try {
        float bestScore = -std::numeric_limits<float>::infinity();
        std::pair<unsigned int, unsigned int> bestAttack = {0, 0};
        // Early game = plus agressif
        bool early = (gameTurn < 5);
        std::vector<unsigned int> mesCells = getCellsJoueur(Map, *state, Id);
        for (unsigned int cellFrom : mesCells) {
            unsigned int nbDesFrom = getNbDes(*state, cellFrom);
            unsigned int minDes = early ? 3 : 4;
            if (nbDesFrom < minDes) continue;
            std::vector<unsigned int> ennemies = getCellsEnnemisAdjacentes(Map, *state, cellFrom);
            for (unsigned int cellTo : ennemies) {
                unsigned int nbDesTo = getNbDes(*state, cellTo);
                // Nouvelle règle : si ennemi a 1 dé et nous > 2, on attaque
                if (nbDesTo == 1 && nbDesFrom > 2) {
                    turn->cellFrom = cellFrom;
                    turn->cellTo = cellTo;
                    return true;
                }
                if (early) {
                    // Early : attaque même si l'écart est faible
                    if (nbDesFrom < nbDesTo + 1) continue;
                } else {
                    if (nbDesFrom < nbDesTo + 2) continue;
                    if (nbDesFrom - 1 < 3) continue;
                }
                float score = eval(cellFrom, cellTo, *state);
                if (early) score += 5; // Bonus early
                if (score > bestScore) {
                    bestScore = score;
                    bestAttack = {cellFrom, cellTo};
                }
            }
        }
        if (bestScore > 0) {
            turn->cellFrom = bestAttack.first;
            turn->cellTo = bestAttack.second;
            return true;
        } else {
            return false;
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception in PlayTurn (Player " << Id << "): " << e.what() << std::endl;
        return false;
    } catch (...) {
        std::cerr << "Unknown exception in PlayTurn (Player " << Id << ")" << std::endl;
        return false;
    }
}


