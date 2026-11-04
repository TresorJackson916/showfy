
#ifndef FONCTIONS_H
#define FONCTIONS_H

#include "type.h"


/* ============================================
   FONCTIONS DE VERIFICATION
   ============================================ */

void verifierProduit(PRODUIT p,char message[]);

void referenceExiste(PRODUIT tab[], int n, char reference[],char message[]);


/* ============================================
   FONCTIONS DE GESTION DU CATALOGUE
   ============================================ */

void ajouterProduit(PRODUIT tab[], int *n, int tph,
                    PRODUIT p, char message[]);

void modifierProduit(PRODUIT tab[], int n,
                    char reference[], PRODUIT nouveauProduit,
                    char message[]);

void supprimerProduit(PRODUIT tab[], int n,
                     char reference[], char message[]);


/* ============================================
   FONCTION DE RECHERCHE
   ============================================ */

void rechercherProduit(PRODUIT tab[], int n,
                      char recherche[], char message[]);


/* ============================================
   FONCTIONS D'AFFICHAGE
   ============================================ */

void afficherProduit(PRODUIT p);

void afficherTousProduits(PRODUIT tab[], int n);


/* ============================================
   FONCTION DE VERIFICATION DU STOCK
   ============================================ */

void verifierStock(PRODUIT tab[], int n);


#endif
