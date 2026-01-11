cmake_minimum_required (VERSION 3.8)

set(LIB_NAME "strategycautious")

enable_hot_reload()

project(${LIB_NAME} VERSION 1.0.0 LANGUAGES C CXX)

add_library(${LIB_NAME} MODULE
 "src/Strategy.cpp"
 "src/Strategy.h"
 "src/StrategyCautious.cpp"
 "src/StrategyCautious.h"
 "src/interface_lib.h"
)

# Lier avec la librairie strategyutils
target_link_libraries(${LIB_NAME} PRIVATE strategyutils)

# Ajouter les include directories
target_include_directories(${LIB_NAME} PRIVATE
    "../../Projects/StrategyUtils"
)

setup_opt(${LIB_NAME})
clean_files(${LIB_NAME})
