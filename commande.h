

#ifndef COMMANDE_H
#define COMMANDE_H

#include "type.h"
#include "client.h"
#include "produit.h"

/* Validation */
void verifierCommande(COMMANDE c, char message[]);

/* Recherche */
int numeroCommandeExiste(CLIENT clients[], int nbClients,
                        int numero, char message[]);

/* Calcul des montants */
void calculerMontantsCommande(COMMANDE *c, char message[]);

/* Gestion des commandes */
void ajouterCommande(CLIENT clients[], int nbClients,
                    int idClient, int numero,
                    DATE dateCommande, float tauxRemise,
                    float fraisPort, ADRESSE adresseLivraison,
                    char message[]);

void ajouterLigneCommande(CLIENT clients[], int nbClients,
                         int idClient, int numero,
                         char reference[], int quantite,
                         PRODUIT produits[], int nbProduits,
                         char message[]);

void supprimerLigneCommande(CLIENT clients[], int nbClients,
                          int idClient, int numero,
                          char reference[],
                          PRODUIT produits[], int nbProduits,
                          char message[]);

/* Modification du statut et annulation */
void modifierStatutCommande(CLIENT clients[], int nbClients,
                           int idClient, int numero,
                           char nouveauStatut[], char message[]);

void annulerCommande(CLIENT clients[], int nbClients,
                    int idClient, int numero,
                    PRODUIT produits[], int nbProduits,
                    char message[]);

/* Affichage et recherche */
void rechercherCommande(CLIENT clients[], int nbClients,
                      int numero, char message[]);

void afficherCommande(COMMANDE c);
void afficherToutesCommandes(CLIENT clients[], int nbClients);

/* Destruction */
void detruireCommande(COMMANDE *c, char message[]);

#endif
