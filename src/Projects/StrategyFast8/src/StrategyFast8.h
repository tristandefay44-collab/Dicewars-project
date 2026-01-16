#pragma once

#include "../../../Commun/IStrategyLib.h"

class StrategyFast8
{
public:
	StrategyFast8(unsigned int id, unsigned int nbPlayer, const SMap* map);
	StrategyFast8(const StrategyFast8 &obj) =delete;
	StrategyFast8(StrategyFast8 &&obj) =delete;
	virtual ~StrategyFast8();
	StrategyFast8& operator=(const StrategyFast8 &obj) =delete;
	StrategyFast8& operator=(StrategyFast8 &&obj) =delete;

public:
	bool PlayTurn(unsigned int gameTurn, const SGameState *state, STurn *turn);

protected:
	const unsigned int Id;
	const unsigned int NbPlayer;
	SMap Map;
};
