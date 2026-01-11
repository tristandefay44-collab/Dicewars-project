#include "strategyutils.hpp"
#include <vector>
#include <unordered_set>
#include <queue>

// Retourne le nombre de dés d'une cellule
unsigned int getNbDes(const SGameState& state, unsigned int cellId) {
    if (cellId >= state.nbCells) return 0;
    return state.cells[cellId].nbDices;
}

// Retourne le propriétaire d'une cellule
unsigned int getProprietaire(const SGameState& state, unsigned int cellId) {
    if (cellId >= state.nbCells) return (unsigned int)-1;
    return state.cells[cellId].owner;
}

// Retourne les cellules voisines d'une cellule qui appartiennent à un propriétaire différent
std::vector<unsigned int> getCellsEnnemisAdjacentes(const SMap& map, const SGameState& state, unsigned int cellId) {
    std::vector<unsigned int> ennemis;
    if (cellId >= map.nbCells) return ennemis;
    
    unsigned int proprietaire = getProprietaire(state, cellId);
    if (proprietaire == (unsigned int)-1) return ennemis;
    
    const SCell& cell = map.cells[cellId];
    for (unsigned int n = 0; n < cell.nbNeighbors; ++n) {
        if (!cell.neighbors[n]) continue;
        unsigned int neighborId = cell.neighbors[n]->infos.id;
        unsigned int neighborOwner = getProprietaire(state, neighborId);
        
        // Ajouter si l'ennemi appartient à quelqu'un d'autre (pas ennemi si propriétaire == -1)
        if (neighborOwner != (unsigned int)-1 && neighborOwner != proprietaire) {
            ennemis.push_back(neighborId);
        }
    }
    return ennemis;
}

// Retourne la liste des cellules d'un joueur (composante connexe - juste les cellules)
std::vector<unsigned int> getCellsJoueur(const SMap& map, const SGameState& state, unsigned int joueurId) {
    std::vector<unsigned int> cells;
    for (unsigned int i = 0; i < state.nbCells; ++i) {
        if (getProprietaire(state, i) == joueurId) {
            cells.push_back(i);
        }
    }
    return cells;
}

// BFS pour calculer la plus longue chaîne de cellules adjacentes d'un joueur
template<typename VisitedSet>
int bfs_longest_chain(const SMap& map, const SGameState& state, unsigned int joueurId, unsigned int start, VisitedSet& visited) {
    std::queue<unsigned int> q;
    q.push(start);
    visited.insert(start);
    int count = 1;
    
    while (!q.empty()) {
        unsigned int curr = q.front();
        q.pop();
        
        if (curr >= map.nbCells) continue;
        const SCell& cell = map.cells[curr];
        
        for (unsigned int n = 0; n < cell.nbNeighbors; ++n) {
            if (!cell.neighbors[n]) continue;
            unsigned int neighborId = cell.neighbors[n]->infos.id;
            
            if (visited.find(neighborId) == visited.end() && 
                getProprietaire(state, neighborId) == joueurId) {
                visited.insert(neighborId);
                q.push(neighborId);
                ++count;
            }
        }
    }
    return count;
}

// Retourne la plus longue chaîne de cellules adjacentes appartenant à un joueur
int getPlusLongueChaine(const SMap& map, const SGameState& state, unsigned int joueurId) {
    int maxLen = 0;
    std::unordered_set<unsigned int> visited;
    
    for (unsigned int i = 0; i < state.nbCells; ++i) {
        if (getProprietaire(state, i) == joueurId && visited.find(i) == visited.end()) {
            int len = bfs_longest_chain(map, state, joueurId, i, visited);
            if (len > maxLen) maxLen = len;
        }
    }
    return maxLen;
}
