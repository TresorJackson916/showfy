

#ifndef CLIENT_H
#define CLIENT_H

#include "type.h"


/* ============================================
   FONCTIONS DE VERIFICATION
   ============================================ */

void verifierClient(CLIENT c, char message[]);

void emailExiste(CLIENT tab[], int n,
                char email[], char message[]);


/* ============================================
   FONCTIONS DE GESTION DES CLIENTS
   ============================================ */

void ajouterClient(CLIENT tab[], int *n, int tph,
                  CLIENT c, char message[]);

void modifierClient(CLIENT tab[], int n,
                   int idClient, CLIENT nouveauClient,
                   char message[]);

void supprimerClient(CLIENT tab[], int n,
                   int idClient, char message[]);

void detruireClient(CLIENT *c, char message[]);
/* ============================================
   FONCTIONS DE RECHERCHE
   ============================================ */

void rechercherClient(CLIENT tab[], int n,
                     char recherche[], char message[]);


/* ============================================
   FONCTIONS D'AFFICHAGE
   ============================================ */

void afficherClient(CLIENT c);

void afficherTousClients(CLIENT tab[], int n);


#endif








