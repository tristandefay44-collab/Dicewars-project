cmake_minimum_required (VERSION 3.8)

set(LIB_NAME "genmap")

enable_hot_reload()

project(${LIB_NAME} VERSION 1.0.0 LANGUAGES C CXX)

add_library(${LIB_NAME} MODULE
 "src/StaticMapGenerator.cpp"
 "src/MapLoader.cpp"
 "src/MapLoader.h"
 "src/DefaultMap.cpp"
 "src/DefaultMap.h"
 "src/interface_lib.h"
 "src/RandomMap.h"
 "src/RandomMap.cpp"
)

setup_opt(${LIB_NAME})
clean_files(${LIB_NAME})
