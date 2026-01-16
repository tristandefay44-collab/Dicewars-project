cmake_minimum_required (VERSION 3.14)

include(cmake_modules/tools.cmake)

project("project" VERSION 1.0.0)

set(OUTPUT_DIR "${CMAKE_HOME_DIRECTORY}/bin/${CMAKE_SYSTEM_NAME}")

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${OUTPUT_DIR}/$<CONFIG>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${OUTPUT_DIR}/$<CONFIG>")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${OUTPUT_DIR}/$<CONFIG>")

add_subdirectory(src/Projects/StrategyUtils)
add_subdirectory(src/Projects/LibInfo)
add_subdirectory(src/Projects/GenMap)
add_subdirectory(src/Projects/StrategyDummy)
add_subdirectory(src/Projects/StrategyCautious)
add_subdirectory(src/Projects/StrategyOpportunist)
add_subdirectory(src/Projects/StrategyFast8)
