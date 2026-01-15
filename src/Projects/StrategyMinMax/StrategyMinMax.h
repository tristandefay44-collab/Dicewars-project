#pragma once

#include "../../../Commun/IStrategyLib.h"
#include "../../StrategyCautious/StrategyCautious.h" 

class StrategyMinMax : public  StrategyCautious
{
    //constructeur par défaut
    public:
	StrategyCautious(unsigned int id, unsigned int nbPlayer, const SMap* map);
	StrategyCautious(const StrategyCautious &obj) =delete;
	StrategyCautious(StrategyCautious &&obj) =delete;
	virtual ~StrategyCautious();
	StrategyCautious& operator=(const StrategyCautious &obj) =delete;
	StrategyCautious& operator=(StrategyCautious &&obj) =delete;
};