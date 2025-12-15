#pragma once
#include <vector>
#include <cstddef>
#include "../../Commun/IStrategyLib.h"
#include "../../Commun/IMapLib.h"

// Un territoire est une région (indice dans SRegions.region)
using Territoire = unsigned int;

// Retourne la liste des indices de territoires (régions) présents dans la carte
std::vector<Territoire> getListeTerritoires(const SRegions& regions);

// Retourne la liste des indices de territoires adjacents à un territoire donné (via la carte)
std::vector<Territoire> getTerritoiresAdjacents(const SRegions& regions, const SMap& map, Territoire territoireId);

// Retourne l'id du joueur propriétaire d'un territoire (majorité des cellules de la région)
unsigned int getProprietaire(const SRegions& regions, const SGameState& state, Territoire territoireId);

// Retourne la plus longue chaîne de territoires appartenant à un joueur (composante connexe de régions)
int getPlusLongueChaine(const SRegions& regions, const SMap& map, const SGameState& state, unsigned int joueurId);

// Retourne le nombre total de dés d'un territoire (somme sur les cellules de la région)
unsigned int getNbDes(const SRegions& regions, const SGameState& state, Territoire territoireId);
