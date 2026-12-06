
cmake_minimum_required(VERSION 3.16)
project(JeuDeLaVie LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --------------------------------------------------
# DETECTION AUTOMATIQUE DE SFML 3 OU SFML 2
# --------------------------------------------------

find_package(SFML 3 COMPONENTS Graphics Window System QUIET)

if(SFML_FOUND)

    message(STATUS "SFML 3 trouvee")

    set(SFML_LIBS
        SFML::Graphics
        SFML::Window
        SFML::System
    )

    set(SFML_VERSION_MAJOR 3)

else()

    find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

    message(STATUS "SFML 2 trouvee")

    set(SFML_LIBS
        sfml-graphics
        sfml-window
        sfml-system
    )

endif()

# --------------------------------------------------
# BIBLIOTHEQUE METIER
# --------------------------------------------------

add_library(jeu_coeur

    src/composants/regles/RegleConway.cpp

    src/composants/etats/Vivante.cpp
    src/composants/etats/Morte.cpp

    src/composants/Cellule.cpp
    src/composants/Grille.cpp
    src/composants/Jeu.cpp
    src/composants/Motif.cpp

    src/services/LecteurGrille.cpp
    src/services/EcrivainGrille.cpp
)

target_include_directories(jeu_coeur PUBLIC src)

# --------------------------------------------------
# INTERFACE GRAPHIQUE ET MODE CONSOLE
# --------------------------------------------------

add_executable(jeu_de_la_vie

    src/main.cpp
    src/ihm/ModeConsole.cpp
    src/ihm/InterfaceSFML.cpp
)

target_link_libraries(jeu_de_la_vie
    PRIVATE
    jeu_coeur
    ${SFML_LIBS}
)

# --------------------------------------------------
# TESTS UNITAIRES
# --------------------------------------------------

add_executable(tests_unitaires
    tests/TestUnitaire.cpp
)

target_link_libraries(tests_unitaires
    PRIVATE
    jeu_coeur
)

enable_testing()

add_test(
    NAME tests_unitaires
    COMMAND tests_unitaires
)
