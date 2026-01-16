#pragma once

#include "../../../Commun/IStrategyLib.h"

class StrategyOpportunist
{
public:
	StrategyOpportunist(unsigned int id, unsigned int nbPlayer, const SMap* map);
	StrategyOpportunist(const StrategyOpportunist &obj) =delete;
	StrategyOpportunist(StrategyOpportunist &&obj) =delete;
	virtual ~StrategyOpportunist();
	StrategyOpportunist& operator=(const StrategyOpportunist &obj) =delete;
	StrategyOpportunist& operator=(StrategyOpportunist &&obj) =delete;

public:
	bool PlayTurn(unsigned int gameTurn, const SGameState *state, STurn *turn);

protected:
	float eval(unsigned int cellFrom, unsigned int cellTo, const SGameState& state);
	bool isEnemyTerritorySurrounded(unsigned int cellId, const SGameState& state);

protected:
	const unsigned int Id;
	const unsigned int NbPlayer;
	SMap Map;
};
