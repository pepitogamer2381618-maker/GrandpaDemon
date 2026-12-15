
cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(GrandpaDemon VERSION 1.0.0)

file(GLOB SOURCES
    src/main.cpp
    src/ListManager.h
    src/LevelInfoLayer.cpp
    src/LevelCell.cpp
    src/EffectsManager.h
    src/LevelSearchLayer.cpp
    src/DemonFilterSelectLayer.cpp
    src/LevelBrowserLayer.cpp
    src/CreatorLayer.cpp
    src/ParticleManager.h
)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR
        "Unable to find Geode SDK!"
    )
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory(
    $ENV{GEODE_SDK}
    ${CMAKE_CURRENT_BINARY_DIR}/geode
)

setup_geode_mod(${PROJECT_NAME})
