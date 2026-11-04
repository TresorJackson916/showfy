
#ifndef BOUTIQUE_H
#define BOUTIQUE_H

#include "type.h"
#include "produit.h"
#include "client.h"
#include "commande.h"


/* ============================================================
   INITIALISATION ET DESTRUCTION DE LA BOUTIQUE
   ============================================================ */

void initialiserBoutique(BOUTIQUE *b, char nom[]);

void detruireBoutique(BOUTIQUE *b, char message[]);


/* ============================================================
   GESTION DES PRODUITS
   ============================================================ */

void boutiqueAjouterProduit(BOUTIQUE *b, PRODUIT p, char message[]);

void boutiqueModifierProduit(BOUTIQUE *b, char reference[],
                            PRODUIT nouveauProduit, char message[]);

void boutiqueSupprimerProduit(BOUTIQUE *b, char reference[],
                             char message[]);


/* ============================================================
   GESTION DES CLIENTS
   ============================================================ */

void boutiqueAjouterClient(BOUTIQUE *b, CLIENT c, char message[]);

void boutiqueModifierClient(BOUTIQUE *b, int idClient,
                           CLIENT nouveauClient, char message[]);

void boutiqueSupprimerClient(BOUTIQUE *b, int idClient,
                            char message[]);


/* ============================================================
   GESTION DES COMMANDES
   ============================================================ */

void boutiqueAjouterCommande(BOUTIQUE *b, int idClient,
                           DATE dateCommande, float tauxRemise,
                           float fraisPort, ADRESSE adresseLivraison,
                           char message[]);

void boutiqueAjouterLigneCommande(BOUTIQUE *b, int idClient,
                                 int numero, char reference[],
                                 int quantite, char message[]);

void boutiqueSupprimerLigneCommande(BOUTIQUE *b, int idClient,
                                   int numero, char reference[],
                                   char message[]);

void boutiqueModifierStatutCommande(BOUTIQUE *b, int idClient,
                                   int numero, char nouveauStatut[],
                                   char message[]);

void boutiqueAnnulerCommande(BOUTIQUE *b, int idClient,
                            int numero, char message[]);


#endif
