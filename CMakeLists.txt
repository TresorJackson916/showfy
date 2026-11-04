cmake_minimum_required(VERSION 4.3)
project(menuProjet C)

set(CMAKE_C_STANDARD 11)

add_executable(menuProjet main.c produit.c commande.c client.c boutique.c
        type.h )
