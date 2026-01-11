#pragma once
#include <vector>
#include <cstddef>
#include "../../Commun/IStrategyLib.h"

// Retourne la liste des cellules d'un joueur (composante connexe)
std::vector<unsigned int> getCellsJoueur(const SMap& map, const SGameState& state, unsigned int joueurId);

// Retourne les cellules voisines d'une cellule qui appartiennent à un propriétaire différent
std::vector<unsigned int> getCellsEnnemisAdjacentes(const SMap& map, const SGameState& state, unsigned int cellId);

// Retourne le nombre de dés d'une cellule
unsigned int getNbDes(const SGameState& state, unsigned int cellId);

// Retourne le propriétaire d'une cellule
unsigned int getProprietaire(const SGameState& state, unsigned int cellId);

// Retourne la plus longue chaîne de cellules adjacentes appartenant à un joueur
int getPlusLongueChaine(const SMap& map, const SGameState& state, unsigned int joueurId);
