#include "RandomMap.h"
#include <vector>
#include <iostream>
#include <algorithm>
#include <iterator>
#include <set>
#include <queue>
#include <ctime>
#include <random>
#include <chrono>
using namespace std;

//fonction qui renvoit les voisins d'une cellule en (x,y)
vector<pair<unsigned int, unsigned int>> voisins_hex(unsigned int x, unsigned int y)
{
    vector<pair<unsigned int, unsigned int>> voisins;

    if (x % 2 == 0) {
        // Ligne paire (x est pair)
        if (x > 0 && y > 0) voisins.push_back({ x - 1, y - 1 });
        if (x > 0) voisins.push_back({ x - 1, y });
        if (y > 0) voisins.push_back({ x, y - 1 });
        voisins.push_back({ x, y + 1 });
        if (y > 0) voisins.push_back({ x + 1, y - 1 });
        voisins.push_back({ x + 1, y });
    }
    else {
        // Ligne impaire (x est impair)
        if (x > 0) voisins.push_back({ x - 1, y });
        if (x > 0) voisins.push_back({ x - 1, y + 1 });
        if (y > 0) voisins.push_back({ x, y - 1 });
        voisins.push_back({ x, y + 1 });
        voisins.push_back({ x + 1, y });
        voisins.push_back({ x + 1, y + 1 });
    }

    return voisins;
}

//fonction qui vérifie si les coordonnées x et y sont dans une grille de colonnes x lignes
bool dans_grille(unsigned int x, unsigned int y, unsigned int colonnes, unsigned int lignes) {
    return x < colonnes && y < lignes;  //x et y sont des unsigned int donc pas besoin de vérifier si ils sont positifs
}

//fonction qui permet de vérifier si la grille est connexe
bool est_connexe(const set<pair<unsigned int, unsigned int>>& toutes_les_cellules)
{
    set<pair<unsigned int, unsigned int>> visitees;
    queue<pair<unsigned int, unsigned int>> a_visiter;

    a_visiter.push(*toutes_les_cellules.begin());
    visitees.insert(*toutes_les_cellules.begin());
    //Ce while permet de vérifier toutes le cellules atteignable depuis toutes_les_cellules.begin()
    while (!a_visiter.empty()) {
        auto cellule = a_visiter.front();
        a_visiter.pop();

        for (const auto& voisin : voisins_hex(cellule.first, cellule.second)) {
            if (toutes_les_cellules.count(voisin) && !visitees.count(voisin)) {
                visitees.insert(voisin);
                a_visiter.push(voisin);
            }
        }
    }

    //Si le nombres de cellules visitables est égal au nombre de cellules totales, c'est connexe
    return visitees.size() == toutes_les_cellules.size();
}

//Cette fonction permet de découper une grille connexe en régions connexe
Regions decouper_regions(const set<pair<unsigned int, unsigned int>>& toutes_les_cellules)
{
    const unsigned int MIN_SIZE = 20;
    const unsigned int MAX_SIZE = 30;
    
    if (toutes_les_cellules.empty()) return Regions();
    
    Regions regions;
    set<pair<unsigned int, unsigned int>> non_visitees(toutes_les_cellules);
    // Du temps que toutes les cellules ne sont pas assignées
    while (!non_visitees.empty()) {
        vector<pair<unsigned int, unsigned int>> region;
        queue<pair<unsigned int, unsigned int>> a_visiter;
        
        pair<unsigned int, unsigned int> start;
        
        if (regions.empty()) {
            // A la première itération, on prends une cellule au hasar
            start = *non_visitees.begin();
        } else {
            // Pour les autres itérations, on prends une cellule qui touche une région existante
            bool found = false;
            for (const auto& reg : regions) {
                for (const auto& cell : reg) {
                    vector<pair<unsigned int, unsigned int>> voisins = voisins_hex(cell.first, cell.second);
                    for (const auto& voisin : voisins) {
                        if (non_visitees.count(voisin)) {
                            start = voisin;
                            found = true;
                            break;
                        }
                    }
                    if (found) break;
                }
                if (found) break;
            }
            
            // Si on a plus de cellules non assignées voisines d'une régions, on en prends une aléatoirement
            if (!found) {
                start = *non_visitees.begin();
            }
        }
        
        // On ajoute la cellule de départ à la région en court de création
        region.push_back(start);
        non_visitees.erase(start);
        
        // On définie une taille  aléatoire de région 
        unsigned int taille_cible = MIN_SIZE + rand() % (MAX_SIZE - MIN_SIZE + 1);
        
        // On utilise le BFS pour prendre autant de voisins qu'il le faut
        while (region.size() < taille_cible && !non_visitees.empty()) {
            // Chercher des voisins de la région actuelle
            bool added = false;
            
            for (const auto& cell : region) {
                if (region.size() >= taille_cible) break;
                
                vector<pair<unsigned int, unsigned int>> voisins = voisins_hex(cell.first, cell.second);
                for (const auto& voisin : voisins) {
                    if (non_visitees.count(voisin)) {
                        region.push_back(voisin);
                        non_visitees.erase(voisin);
                        added = true;
                        
                        if (region.size() >= taille_cible) break;
                    }
                }
                
                if (region.size() >= taille_cible) break;
            }
            
            // Si aucun voisin n'est trouvé, on arrête car c'est une région isolée du reste
            if (!added) break;
        }
        
        regions.push_back(region);
    }
    
    // On fusionne ensuite les régions trop petites avec une de leurs voisines
    bool modifications = true;
    while (modifications) {
        modifications = false;
        
        for (size_t i = 0; i < regions.size(); ++i) {
            if (regions[i].size() >= MIN_SIZE || regions[i].empty()) continue;
            
            // Trouver une région voisine pour fusionner
            for (size_t j = 0; j < regions.size(); ++j) {
                if (i == j || regions[j].empty()) continue;
                
                bool sont_voisines = false;
                for (const auto& cell_i : regions[i]) {
                    vector<pair<unsigned int, unsigned int>> voisins = voisins_hex(cell_i.first, cell_i.second);
                    for (const auto& cell_j : regions[j]) {
                        if (find(voisins.begin(), voisins.end(), cell_j) != voisins.end()) {
                            sont_voisines = true;
                            break;
                        }
                    }
                    if (sont_voisines) break;
                }
                
                if (sont_voisines) {
                    regions[j].insert(regions[j].end(), regions[i].begin(), regions[i].end());
                    regions[i].clear();
                    modifications = true;
                    break;
                }
            }
            
            if (modifications) break;
        }
    }
    
    // On supprime les régions vides après les fusions éventuelles
    regions.erase(
        remove_if(regions.begin(), regions.end(),
                 [](const vector<pair<unsigned int, unsigned int>>& r) { 
                     return r.empty(); 
                 }),
        regions.end()
    );
    
    return regions;
}

void LoadRandomMap(Regions& regions, unsigned int lignes, unsigned int colonnes)
{
    bool connexe = false;
    //On assigne une nouvelle graine d'aléatoire pour être sûr d'avoir tout le temps des cartes différentes 
    static bool firstTime = true;
    if (firstTime) {
        unsigned seed = (unsigned)std::chrono::high_resolution_clock::now()
            .time_since_epoch()
            .count();
        srand(seed);
        firstTime = false;
        std::cout << "Seed = " << seed << std::endl;
    }

    // Cette boucle est là pour créer toute la carte et va se répétée jusqu'à ce qu'elle soit connexe
    set<pair<unsigned int, unsigned int>> Liste_hexa_set;
    while (!connexe) {
        std::cout << "Tour"<< std::endl;
        regions.clear();

        // On réinitialise tout à chaque itérations
        Liste_hexa_set.clear();        
        for (unsigned int x = 0; x < colonnes; x++) {
            for (unsigned int y = 0; y < lignes; y++) {
                Liste_hexa_set.insert({ x, y });
            }
        }

        // On créé des cellules malades avec un set pour éviter les doublons à cause de la propagation
        set<pair<unsigned int, unsigned int>> Liste_hexa_malades_set;

        for (unsigned int x = 0; x < colonnes; x++) {
            if (rand() % 8 == 1) Liste_hexa_malades_set.insert({ x, 0 });
            if (rand() % 8 == 2) Liste_hexa_malades_set.insert({ x, lignes - 1 });
        }

        for (unsigned int y = 0; y < lignes; y++) {
            if (rand() % 8 == 1) Liste_hexa_malades_set.insert({ 0, y });
            if (rand() % 8 == 2) Liste_hexa_malades_set.insert({ colonnes - 1, y });
        }

        unsigned int nombre_trou = lignes * colonnes / 8;
        for (unsigned int i = 0; i < nombre_trou; i++) {
            Liste_hexa_malades_set.insert({
                static_cast<unsigned int>(rand() % colonnes),
                static_cast<unsigned int>(rand() % lignes)
                });
        }

         
        set<pair<unsigned int, unsigned int>> Liste_hexa_malades_final;
        queue<pair<unsigned int, unsigned int>> file_propagation;
        // On gère la propagation
        for (const auto& cell : Liste_hexa_malades_set) {
            Liste_hexa_malades_final.insert(cell);
            file_propagation.push(cell);
        }
        // tant qu'il reste des cellules malades 
        while (!file_propagation.empty()) {
            auto cell = file_propagation.front();
            file_propagation.pop();

            int propagation = rand() % 100;
            unsigned int x = cell.first;
            unsigned int y = cell.second;

            auto try_add = [&](unsigned int nx, unsigned int ny) {
                if (nx < colonnes && ny < lignes) {
                    pair<unsigned int, unsigned int> nouvelle_cell = { nx, ny };
                    if (Liste_hexa_malades_final.insert(nouvelle_cell).second) {
                        file_propagation.push(nouvelle_cell);
                    }
                }
                };

            if (propagation > 90) {
                if (x + 1 < colonnes) try_add(x + 1, y);
                if (x > 0) try_add(x - 1, y);
                if (y + 1 < lignes) try_add(x, y + 1);
                if (y > 0) try_add(x, y - 1);
            }
            else if (propagation > 80) {
                if (x + 1 < colonnes) try_add(x + 1, y);
            }
            else if (propagation > 70) {
                if (x > 0) try_add(x - 1, y);
            }
            else if (propagation > 60) {
                if (y + 1 < lignes) try_add(x, y + 1);
            }
            else if (propagation > 50) {
                if (y > 0) try_add(x, y - 1);
            }
        }

        // On supprime les cellules mortes sans voisines mortes
        for (const auto& cellule : Liste_hexa_malades_final) {
            bool a_voisin_malades = false;
            vector<pair<unsigned int, unsigned int>> voisins = voisins_hex(cellule.first, cellule.second);

            for (const auto& voisin : voisins) {
                if (dans_grille(voisin.first, voisin.second, colonnes, lignes) &&
                    Liste_hexa_malades_final.count(voisin)) {
                    a_voisin_malades = true;
                    break;
                }
            }

            if (a_voisin_malades) {
                Liste_hexa_set.erase(cellule);
            }
        }
        //on vérifie la connexité de la carte générée
        connexe = est_connexe(Liste_hexa_set);
    }

    regions = decouper_regions(Liste_hexa_set);
}