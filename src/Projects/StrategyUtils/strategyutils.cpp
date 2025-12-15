#include "strategyutils.hpp"
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <map>

// Construit un mapping idCellule -> idRégion
static std::vector<unsigned int> buildCellToRegionMap(const SRegions& regions, const SMap& map) {
    std::vector<unsigned int> cellToRegion(map.nbCells, (unsigned int)-1);
    for (unsigned int r = 0; r < regions.nbRegions; ++r) {
        const SRegion& region = regions.region[r];
        for (size_t i = 0; i < region.nbCells; ++i) {
            // On suppose que chaque cellule de la région correspond à un SCell dans map.cells
            unsigned int cellId = region.cells[i].y * map.nbCells + region.cells[i].x;
            if (cellId < map.nbCells)
                cellToRegion[cellId] = r;
        }
    }
    return cellToRegion;
}

// Retourne la liste des indices de territoires (régions)
std::vector<Territoire> getListeTerritoires(const SRegions& regions) {
    std::vector<Territoire> territoires;
    for (unsigned int i = 0; i < regions.nbRegions; ++i) {
        territoires.push_back(i);
    }
    return territoires;
}

// Vérifie si deux cellules sont voisines (adjacentes sur la carte)
bool sontVoisines(const SCell& a, const SCell& b) {
    for (unsigned int i = 0; i < a.nbNeighbors; ++i) {
        if (a.neighbors[i] == &b) return true;
    }
    return false;
}

// Retourne la liste des indices de territoires adjacents à un territoire donné
std::vector<Territoire> getTerritoiresAdjacents(const SRegions& regions, const SMap& map, Territoire territoireId) {
    std::unordered_set<Territoire> voisins;
    if (territoireId >= regions.nbRegions) return {};
    const SRegion& region = regions.region[territoireId];
    auto cellToRegion = buildCellToRegionMap(regions, map);
    for (size_t i = 0; i < region.nbCells; ++i) {
        unsigned int cellId = region.cells[i].y * map.nbCells + region.cells[i].x;
        if (cellId >= map.nbCells) continue;
        const SCell& cell = map.cells[cellId];
        for (unsigned int n = 0; n < cell.nbNeighbors; ++n) {
            if (!cell.neighbors[n]) continue;
            unsigned int neighborId = cell.neighbors[n]->infos.id;
            if (neighborId >= cellToRegion.size()) continue;
            unsigned int regionVoisine = cellToRegion[neighborId];
            if (regionVoisine != (unsigned int)-1 && regionVoisine != territoireId) {
                voisins.insert(regionVoisine);
            }
        }
    }
    return std::vector<Territoire>(voisins.begin(), voisins.end());
}

// Retourne l'id du joueur propriétaire d'un territoire
unsigned int getProprietaire(const SRegions& regions, const SGameState& state, Territoire territoireId) {
    if (territoireId >= regions.nbRegions) return (unsigned int)-1;
    const SRegion& region = regions.region[territoireId];
    if (region.nbCells == 0) return (unsigned int)-1;
    unsigned int cellIdx = region.cells[0].y * state.nbCells + region.cells[0].x;
    return state.cells[cellIdx].owner;
}

// Retourne le nombre total de dés d'un territoire (somme sur les cellules de la région)
unsigned int getNbDes(const SRegions& regions, const SGameState& state, Territoire territoireId) {
    if (territoireId >= regions.nbRegions) return 0;
    const SRegion& region = regions.region[territoireId];
    unsigned int total = 0;
    for (size_t i = 0; i < region.nbCells; ++i) {
        unsigned int cellIdx = region.cells[i].y * state.nbCells + region.cells[i].x;
        total += state.cells[cellIdx].nbDices;
    }
    return total;
}

// BFS pour la plus longue chaîne de territoires appartenant à un joueur
template<typename VisitedSet>
int bfs_longest_chain(const SRegions& regions, const SMap& map, const SGameState& state, unsigned int joueurId, Territoire start, VisitedSet& visited) {
    std::queue<Territoire> q;
    q.push(start);
    visited.insert(start);
    int count = 1;
    while (!q.empty()) {
        Territoire curr = q.front(); q.pop();
        for (Territoire adj : getTerritoiresAdjacents(regions, map, curr)) {
            if (visited.find(adj) == visited.end() && getProprietaire(regions, state, adj) == joueurId) {
                visited.insert(adj);
                q.push(adj);
                ++count;
            }
        }
    }
    return count;
}

int getPlusLongueChaine(const SRegions& regions, const SMap& map, const SGameState& state, unsigned int joueurId) {
    int maxLen = 0;
    std::unordered_set<Territoire> visited;
    for (unsigned int i = 0; i < regions.nbRegions; ++i) {
        if (getProprietaire(regions, state, i) == joueurId && visited.find(i) == visited.end()) {
            int len = bfs_longest_chain(regions, map, state, joueurId, i, visited);
            if (len > maxLen) maxLen = len;
        }
    }
    return maxLen;
}
