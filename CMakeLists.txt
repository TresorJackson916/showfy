cmake_minimum_required(VERSION 4.3)
project(menuProjet C)

set(CMAKE_C_STANDARD 11)

add_executable(menuProjet main.c  produit.c commande.c client.c initialisation.c statistique.c utils.c
        type.h )
target_link_libraries(menuProjet m)