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

    // Avantage en dés (critère principal)
    score += (nbDesFrom - nbDesTo) * 3;

    // Bonus cible faible
    if (nbDesTo <= 2)
        score += 4;

    // Solidité du territoire conquis
    unsigned int diceAfterWin = (nbDesFrom > 0) ? nbDesFrom - 1 : 0;
    if (diceAfterWin >= 4)
        score += 4;
    else if (diceAfterWin == 3)
        score += 2;
    else
        score -= 6; // trop fragile

    // Exposition du territoire conquis (ajusté selon le nombre de joueurs)
    std::vector<unsigned int> enemyNeighbors = getCellsEnnemisAdjacentes(Map, state, cellTo);
    unsigned int enemyAround = static_cast<unsigned int>(enemyNeighbors.size());
    
    // En 1v1 : moins de pénalité (un seul ennemi possible)
    // En multijoueur : pénalité forte (chaînes de revanches)
    unsigned int exposurePenalty = 2;
    if (NbPlayer > 2) {
        exposurePenalty = 4;
        // Pénalité supplémentaire basée sur la force des ennemis adjacents
        for (unsigned int neighborId : enemyNeighbors) {
            unsigned int neighborDice = getNbDes(state, neighborId);
            if (neighborDice > diceAfterWin) {
                score -= 3; // Ennemi plus fort = dangereux
            }
        }
    }
    score -= enemyAround * exposurePenalty;

    return static_cast<float>(score);
}

bool StrategyOpportunist::isEnemyTerritorySurrounded(unsigned int cellId, const SGameState& state)
{
    pSCell cell = &Map.cells[cellId];
    if (cell->infos.owner == Id || cell->nbNeighbors == 0) {
        return false; // Pas un territoire ennemi ou pas de voisins
    }
    
    // Vérifier que tous les voisins sont nos territoires
    for (unsigned int i = 0; i < cell->nbNeighbors; ++i) {
        if (cell->neighbors[i]->infos.owner != Id) {
            return false; // Au moins un voisin n'est pas à nous
        }
    }
    
    return true; // Tous les voisins sont nos territoires
}

bool StrategyOpportunist::PlayTurn(unsigned int gameTurn, const SGameState* state, STurn* turn)
{
    try {
        float bestScore = -std::numeric_limits<float>::infinity();
        std::pair<unsigned int, unsigned int> bestAttack = {0, 0};
        std::pair<unsigned int, unsigned int> fallbackAttack = {0, 0};
        bool hasFallback = false;
        
        // Adapter l'agressivité selon le nombre de joueurs
        bool isMultiplayer = (NbPlayer > 2);
        
        // Chercher d'abord un territoire ennemi encerclé
        std::pair<unsigned int, unsigned int> surroundedAttack = {0, 0};
        float surroundedScore = -std::numeric_limits<float>::infinity();
        bool hasSurroundedTarget = false;
        
        std::vector<unsigned int> mesCells = getCellsJoueur(Map, *state, Id);
        for (unsigned int cellFrom : mesCells) {
            unsigned int nbDesFrom = getNbDes(*state, cellFrom);
            
            // Seuils de dés minimum selon le mode
            unsigned int minDes = isMultiplayer ? 4 : 3;
            if (nbDesFrom < minDes) continue;
            
            std::vector<unsigned int> ennemies = getCellsEnnemisAdjacentes(Map, *state, cellFrom);
            for (unsigned int cellTo : ennemies) {
                unsigned int nbDesTo = getNbDes(*state, cellTo);
                bool isSurrounded = isEnemyTerritorySurrounded(cellTo, *state);
                
                // Règle agressif spéciale : cible solitaire (1 dé)
                // En 1v1 : attaquer si nous avons > 2
                // En multijoueur : seulement si nous avons > 3 (plus sûr)
                unsigned int minDiceForLoneTarget = isMultiplayer ? 4 : 3;
                if (nbDesTo == 1 && nbDesFrom > minDiceForLoneTarget) {
                    turn->cellFrom = cellFrom;
                    turn->cellTo = cellTo;
                    return true;
                }
                
                // Seuils d'avantage selon le mode
                unsigned int diceAdvantageNeeded = isMultiplayer ? 3 : 2;
                
                // Pour les territoires encerclés : attaquer avec n'importe quel avantage
                if (isSurrounded && nbDesFrom > nbDesTo) {
                    float score = eval(cellFrom, cellTo, *state);
                    if (score > surroundedScore) {
                        surroundedScore = score;
                        surroundedAttack = {cellFrom, cellTo};
                        hasSurroundedTarget = true;
                    }
                    continue;
                }
                
                if (nbDesFrom < nbDesTo + diceAdvantageNeeded) {
                    // Fallback : si dés égaux ou proches, sauvegarder comme option de secours
                    if (nbDesFrom >= nbDesTo && nbDesFrom <= nbDesTo + 1) {
                        fallbackAttack = {cellFrom, cellTo};
                        hasFallback = true;
                    }
                    continue;
                }
                
                // Vérifier que nous gardons assez de dés après victoire
                unsigned int diceAfterWin = (nbDesFrom > 0) ? nbDesFrom - 1 : 0;
                unsigned int minDiceAfterWin = isMultiplayer ? 3 : 2;
                if (diceAfterWin < minDiceAfterWin) continue;
                
                float score = eval(cellFrom, cellTo, *state);
                if (score > bestScore) {
                    bestScore = score;
                    bestAttack = {cellFrom, cellTo};
                }
            }
        }
        
        // Priorité 1 : Territoire encerclé (peu importe le score)
        if (hasSurroundedTarget) {
            turn->cellFrom = surroundedAttack.first;
            turn->cellTo = surroundedAttack.second;
            return true;
        }
        
        // Priorité 2 : Attaque optimale
        float minScore = isMultiplayer ? 2.0f : 0.0f;
        if (bestScore > minScore) {
            turn->cellFrom = bestAttack.first;
            turn->cellTo = bestAttack.second;
            return true;

        } else if (hasFallback) {
            // Priorité 3 : Option à dés égaux
            turn->cellFrom = fallbackAttack.first;
            turn->cellTo = fallbackAttack.second;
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