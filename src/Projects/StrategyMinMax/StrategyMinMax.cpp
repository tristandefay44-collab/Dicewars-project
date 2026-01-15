#include "StrategyMinMax.h"
#include "../../StrategyUtils/strategyutils.hpp" 
#include <iostream>
#include <vector>
#include <algorithm>
#include <stdexcept>

//appel au constructeur de la classe hérité
StrategyCautious::StrategyCautious(unsigned int id, unsigned int nbPlayer, const SMap* map) :
	Id(id),
	NbPlayer(nbPlayer)
{

}

//appel au destructeur de la classe hérité
StrategyCautious::~StrategyCautious()
{

}

//modification de la strat
bool StrategyCautious::PlayTurn(unsigned int gameTurn, const SGameState* state, STurn* turn)
{

}