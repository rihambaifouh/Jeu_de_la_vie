cmake_minimum_required(VERSION 3.16)
project(JeuDeLaVie LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SFML 3 si elle est installee, sinon SFML 2
find_package(SFML 3 COMPONENTS Graphics Window System QUIET)
if(SFML_FOUND)
    set(SFML_LIBS SFML::Graphics SFML::Window SFML::System)
    message(STATUS "SFML 3 trouvee")
else()
    find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
    set(SFML_LIBS sfml-graphics sfml-window sfml-system)
    message(STATUS "SFML 2 trouvee")
endif()

# Logique du jeu + services (sans affichage)
add_library(jeu_coeur
    src/composants/regles/RegleConway.cpp
    src/composants/etats/Vivante.cpp
    src/composants/etats/Morte.cpp
    src/composants/Cellule.cpp
    src/composants/Grille.cpp
    src/composants/Jeu.cpp
    src/composants/Motif.cpp
    src/composants/Motif.cpp
    src/services/LecteurGrille.cpp
    src/services/EcrivainGrille.cpp
)
target_include_directories(jeu_coeur PUBLIC src)

# Programme principal (console + SFML)
add_executable(jeu_de_la_vie
    src/main.cpp
    src/ihm/ModeConsole.cpp
    src/ihm/InterfaceSFML.cpp
)
target_link_libraries(jeu_de_la_vie PRIVATE jeu_coeur ${SFML_LIBS})

# Tests unitaires
add_executable(tests_unitaires tests/TestUnitaire.cpp)
target_link_libraries(tests_unitaires PRIVATE jeu_coeur)

enable_testing()
add_test(NAME tests_unitaires COMMAND tests_unitaires)