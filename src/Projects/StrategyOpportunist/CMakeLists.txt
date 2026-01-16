cmake_minimum_required (VERSION 3.8)

set(LIB_NAME "strategyopportunist")

enable_hot_reload()

project(${LIB_NAME} VERSION 1.0.0 LANGUAGES C CXX)

add_library(${LIB_NAME} MODULE
 "src/Strategy.cpp"
 "src/Strategy.h"
 "src/StrategyOpportunist.cpp"
 "src/StrategyOpportunist.h"
 "src/interface_lib.h"
)

setup_opt(${LIB_NAME})

# Link with utility functions used by this strategy
target_link_libraries(${LIB_NAME} PRIVATE strategyutils)

clean_files(${LIB_NAME})
