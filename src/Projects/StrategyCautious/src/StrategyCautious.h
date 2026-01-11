#pragma once

#include "../../../Commun/IStrategyLib.h"

class StrategyCautious
{
public:
	StrategyCautious(unsigned int id, unsigned int nbPlayer, const SMap* map);
	StrategyCautious(const StrategyCautious &obj) =delete;
	StrategyCautious(StrategyCautious &&obj) =delete;
	virtual ~StrategyCautious();
	StrategyCautious& operator=(const StrategyCautious &obj) =delete;
	StrategyCautious& operator=(StrategyCautious &&obj) =delete;

public:
	bool PlayTurn(unsigned int gameTurn, const SGameState *state, STurn *turn);

protected:
	const unsigned int Id;
	const unsigned int NbPlayer;
	SMap Map;
};
