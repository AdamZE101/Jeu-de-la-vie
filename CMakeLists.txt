cmake_minimum_required(VERSION 3.16)
project(JeuDeLaVie CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(noyau
    src/EtatVivant.cpp
    src/EtatMort.cpp
    src/EtatObstacle.cpp
    src/Cellule.cpp
    src/RegleConway.cpp
    src/Grille.cpp
    src/Jeu.cpp
    src/LecteurFichier.cpp
    src/EcrivainFichier.cpp
    src/ModeConsole.cpp
)
target_include_directories(noyau PUBLIC include)

add_executable(tests tests/tests.cpp)
target_link_libraries(tests PRIVATE noyau)

find_package(SFML 3 COMPONENTS Graphics Window System)
if(SFML_FOUND)
    add_executable(jeu src/main.cpp src/AfficheurGraphique.cpp)
    target_link_libraries(jeu PRIVATE noyau SFML::Graphics)
else()
    message(WARNING "SFML 3 introuvable : seul l'executable tests sera compile")
endif()