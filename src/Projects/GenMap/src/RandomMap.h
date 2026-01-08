#include "MapLoader.h"
#include <vector>
#include <set>
#include <utility>

void LoadRandomMap(Regions& regions, unsigned int lignes, unsigned int colonnes);
std::vector<std::pair<unsigned int, unsigned int>> voisins_hex(unsigned int x, unsigned int y);
bool dans_grille(unsigned int x, unsigned int y, unsigned int colonnes, unsigned int lignes);
bool est_connexe_hex(const std::set<std::pair<unsigned int, unsigned int>>& toutes_les_cellules);
Regions decouper_regions_hex(const std::set<std::pair<unsigned int, unsigned int>>& toutes_les_cellules);