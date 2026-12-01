add_executable(Examen2023 main.cpp
    objet.h objet.cpp
    affichage.h affichage.cpp
    position.h position.cpp
    jeu.h jeu.cpp)

target_compile_options(Examen2023 PRIVATE -Wall -Wextra -pedantic)

include(GNUInstallDirs)
install(TARGETS Examen2023
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)