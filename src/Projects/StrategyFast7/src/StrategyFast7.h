#pragma once

#include "../../../Commun/IStrategyLib.h"

class StrategyFast7
{
public:
	StrategyFast7(unsigned int id, unsigned int nbPlayer, const SMap* map);
	StrategyFast7(const StrategyFast7 &obj) =delete;
	StrategyFast7(StrategyFast7 &&obj) =delete;
	virtual ~StrategyFast7();
	StrategyFast7& operator=(const StrategyFast7 &obj) =delete;
	StrategyFast7& operator=(StrategyFast7 &&obj) =delete;

public:
	bool PlayTurn(unsigned int gameTurn, const SGameState *state, STurn *turn);

protected:
	const unsigned int Id;
	const unsigned int NbPlayer;
	SMap Map;
};
