cmake_minimum_required (VERSION 3.8)

set(LIB_NAME "strategyutils")

project(${LIB_NAME} VERSION 1.0.0 LANGUAGES C CXX)

# Créer une librairie statique avec les utilitaires de stratégie
add_library(${LIB_NAME} STATIC
    "strategyutils.cpp"
    "strategyutils.hpp"
)

# Ajouter les include directories pour que les dépendants trouvent le header
target_include_directories(${LIB_NAME} PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)
